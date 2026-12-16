#include "Life.h"
#include "TwoBoneIK.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstanceProxy.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimationPoseData.h"

struct FLifeProxy : FAnimInstanceProxy {
 using FAnimInstanceProxy::FAnimInstanceProxy;
 UAnimSequence *Current=nullptr,*Previous=nullptr;
 float Time=0,OldTime=0,Alpha=1;
 float Landing=0,Lean=0,AirTime=0;
 bool NoIK=false;
 float Ground[2]={},Weight=0,Clock=0,Swing=0,Velocity=0,LastYaw=0,LastSpeed=0,BlendTime=.25f;
 FVector Normal[2]={FVector::UpVector,FVector::UpVector};
 void Sample(ALifePlayer* P,float Dt){
  auto M=P->GetMesh();
  Clock+=Dt;
  if(P->GetCharacterMovement()->IsFalling())AirTime+=Dt;
  else{
   if(AirTime>.12f)Landing=FMath::Clamp(AirTime*7.f,1.f,7.f);
   AirTime=0;
  }
  Landing=FMath::FInterpTo(Landing,0.f,Dt,8);
  const bool Active=P->GetCharacterMovement()->IsMovingOnGround()&&(P->Pose==EPosture::Standing||P->Pose==EPosture::Low);
  Weight=FMath::FInterpTo(Weight,Active?1.f:0.f,Dt,14);
  NoIK=P->Benchmark==2;
  if(NoIK)Weight=0;
  for(int i=0;i<2&&!NoIK;i++){
   FVector Foot=M->GetSocketLocation(i?"RightFoot":"LeftFoot");
   Foot.Z=M->GetComponentLocation().Z;
   FHitResult Hit;
   bool Found=Active&&P->GetWorld()->LineTraceSingleByChannel(Hit,Foot+FVector(0,0,44),Foot-FVector(0,0,50),ECC_Visibility,FCollisionQueryParams(NAME_None,false,P));
   Ground[i]=FMath::FInterpTo(Ground[i],Found?FMath::Clamp(float(Hit.ImpactPoint.Z-Foot.Z),-26.f,27.f):0.f,Dt,20);
   auto Up=Found?M->GetComponentTransform().InverseTransformVectorNoScale(Hit.ImpactNormal):FVector::UpVector;
   Normal[i]=FMath::VInterpTo(Normal[i],Up.Z>.7?Up:FVector::UpVector,Dt,12).GetSafeNormal();
  }
  float Speed=P->GetVelocity().Size2D(),Yaw=P->GetActorRotation().Yaw;
  float Turn=FMath::FindDeltaAngleDegrees(LastYaw,Yaw);
  float Target=Speed*.012f+FMath::Sin(Clock*11)*Speed*.009f;
  Velocity+=FMath::Clamp((Speed-LastSpeed)*.09f+Turn*.52f,-16.f,16.f);
  for(float T=FMath::Min(.1f,Dt);T>0;T-=.01f){
   float Step=FMath::Min(T,.01f);
   Velocity+=((Target-Swing)*110-13*Velocity)*Step;
   Swing=FMath::Clamp(Swing+Velocity*Step,-13.f,13.f);
  }
  Lean=FMath::FInterpTo(Lean,FMath::Clamp((Speed-LastSpeed)/FMath::Max(.001f,Dt)*.004f,-4.f,5.f),Dt,9);
  LastYaw=Yaw;LastSpeed=Speed;
  if(FParse::Param(FCommandLine::Get(),TEXT("LifeTest"))&&int(Clock*4)!=int((Clock-Dt)*4))
   UE_LOG(LogTemp,Display,TEXT("SUPPORT left=%.2f right=%.2f slope=%.3f hair=%.2f"),Ground[0],Ground[1],Normal[0].Z,Swing);
 }
 void Adjust(FCompactPose& Pose){
  const auto& Bones=Pose.GetBoneContainer();
  auto Id=[&](FName N){return Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(Bones.GetPoseBoneIndexForBoneName(N)));};
  auto Hip=Id("Hips"),Hair=Id("Pony"),Spine=Id("Spine2"),Neck=Id("Neck");
  auto Lid=Id("Lids");
  if(Lid.IsValid()){
   float T=FMath::Fmod(Clock,8.4f);
   float Phase=FMath::Min(FMath::Abs(T-2.6f),FMath::Abs(T-6.95f));
   float Amount=FMath::SmoothStep(0.f,1.f,1-FMath::Clamp(Phase/.105f,0.f,1.f));
   Pose[Lid].ConcatenateRotation(FQuat(FVector::ForwardVector,FMath::DegreesToRadians(29.f*Amount)));
  }
  if(Hair.IsValid())Pose[Hair].ConcatenateRotation(FRotator(-Swing,0,Swing*.4f).Quaternion());
  if(Spine.IsValid())Pose[Spine].ConcatenateRotation(FRotator(0,0,.85f*FMath::Sin(Clock*1.55f)+Lean+Landing*.55f).Quaternion());
  if(Neck.IsValid()&&LastSpeed<5)Pose[Neck].ConcatenateRotation(FRotator(0,2*FMath::Sin(Clock*.71f),0).Quaternion());
  if(!Hip.IsValid()||Weight<.01f)return;
  float Drop=(FMath::Clamp(FMath::Min(Ground[0],Ground[1]),-18.f,5.f)-Landing)*Weight;
  Pose[Hip].AddToTranslation(FVector(0,0,Drop));
  auto Component=[&](FCompactPoseBoneIndex I){
   FTransform T=Pose[I];
   for(auto Parent=Pose.GetParentBoneIndex(I);Parent.IsValid();Parent=Pose.GetParentBoneIndex(Parent))T*=Pose[Parent];
   return T;
  };
  for(int i=0;i<2;i++){
   auto A=Id(i?"RightUpLeg":"LeftUpLeg"),B=Id(i?"RightLeg":"LeftLeg"),C=Id(i?"RightFoot":"LeftFoot");
   if(!A.IsValid()||!B.IsValid()||!C.IsValid())continue;
   FTransform Base=Component(Hip),Thigh=Component(A),Knee=Component(B),Ankle=Component(C);
   FVector Target=Ankle.GetLocation();
   double Lift=FMath::Max(0.,Target.Z-Drop-10.);
   double Contact=FMath::Clamp(1.-Lift/18.,0.,1.)*Weight;
   Target.Z+=Weight*(Ground[i]-Drop)+Contact*FMath::Clamp(9.-(Target.Z-Drop),0.,5.);
   FVector Pole=Knee.GetLocation()+FVector(0,75,0);
   AnimationCore::SolveTwoBoneIK(Thigh,Knee,Ankle,Pole,Target,false,1.,1.);
   Ankle.SetRotation(FQuat::Slerp(FQuat::Identity,FQuat::FindBetweenNormals(FVector::UpVector,Normal[i]),Contact)*Ankle.GetRotation());
   Pose[A]=Thigh.GetRelativeTransform(Base);Pose[B]=Knee.GetRelativeTransform(Thigh);Pose[C]=Ankle.GetRelativeTransform(Knee);
  }
 }
 void PreUpdate(UAnimInstance* Instance,float Dt) override {
  FAnimInstanceProxy::PreUpdate(Instance,Dt);
  auto* P=Cast<ALifePlayer>(Instance->TryGetPawnOwner());
  if(!P)return;
  Sample(P,Dt);
  UAnimSequence* Next=P->Clips.FindRef(P->Clip);
  if(Next!=Current){
   BlendTime=(P->Pose==EPosture::Seat||P->Pose==EPosture::Prone||P->SeatBlend>.1f)?.44f:.23f;
   Previous=Current; OldTime=Time; Current=Next; Time=0; Alpha=0;
  }
  Alpha=FMath::Min(1.f,Alpha+Dt/BlendTime);
  if(Current)Time=FMath::Fmod(Time+Dt*P->Rate,FMath::Max(.01f,Current->GetPlayLength()));
 }
 bool Evaluate(FPoseContext& Output) override {
  Output.ResetToRefPose();
  if(!Current)return true;
  FAnimationPoseData Data(Output);
  Current->GetAnimationPose(Data,FAnimExtractContext(double(Time)));
  if(Previous&&Alpha<1){
   FPoseContext Old(Output); Old.ResetToRefPose();
   FAnimationPoseData Other(Old);
   Previous->GetAnimationPose(Other,FAnimExtractContext(double(OldTime)));
   for(auto Index:Output.Pose.ForEachBoneIndex())
    Output.Pose[Index].BlendWith(Old.Pose[Index],1-Alpha);
  }
  Adjust(Output.Pose);
  return true;
 }
};
FAnimInstanceProxy* ULifeAnim::CreateAnimInstanceProxy(){return new FLifeProxy(this);}

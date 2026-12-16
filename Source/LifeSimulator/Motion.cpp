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
 bool NoIK=false,Grounded=false;
 float Side=0,SideRate=0,Curl=0,Tip=0,TipRate=0,End=0,EndRate=0,Support=0;
 FVector Palm,Plant[2];
 bool Fixed[2]={false,false};
 FTransform MeshFrame;
 FName State;
 FName Fingers[2][5][3];
 void Initialize(UAnimInstance* Instance) override {
  FAnimInstanceProxy::Initialize(Instance);
  for(int SideIndex=0;SideIndex<2;SideIndex++)
   for(int F=0;F<5;F++)for(int J=0;J<3;J++)
    Fingers[SideIndex][F][J]=FName(*FString::Printf(TEXT("%sDigit%d%d"),SideIndex?TEXT("Right"):TEXT("Left"),F+1,J+1));
 }
 static void Spring(float& X,float& V,float Goal,float Step,float K,float D){
  V+=((Goal-X)*K-D*V)*Step;
  X=FMath::Clamp(X+V*Step,-15.f,15.f);
 }
 float Ground[2]={},Weight=0,Clock=0,Swing=0,Velocity=0,LastYaw=0,LastSpeed=0,BlendTime=.25f;
 FVector Normal[2]={FVector::UpVector,FVector::UpVector};
 void Sample(ALifePlayer* P,float Dt){
  auto M=P->GetMesh();
  Clock+=Dt;
  State=P->Clip;
  MeshFrame=M->GetComponentTransform();
  Grounded=P->GetCharacterMovement()->IsMovingOnGround()&&P->Pose==EPosture::Standing;
  const float Age=.92f-P->VaultTime;
  Palm=MeshFrame.InverseTransformPosition(P->Ledge);
  Support=State=="Vault"?FMath::SmoothStep(0.f,.12f,Age)*(1-FMath::SmoothStep(.19f,.43f,Age)):0;
  Curl=FMath::FInterpTo(Curl,State=="Run"||State=="Jog"?1.f:State=="Vault"||State=="Crawl"||State=="Prone"?0.f:.33f,Dt,10.f);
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
  float Lateral=FMath::Clamp(Turn/FMath::Max(Dt,.001f)*.026f,-12.f,12.f);
  // Limit the backward swing when the head and shoulders are close to the floor.
  if(State=="Prone"||State=="Crawl"){
   Swing=FMath::Clamp(Swing,-3.f,3.f);Side*=.6f;Tip*=.6f;End*=.6f;
  }
  float Target=Speed*.012f+FMath::Sin(Clock*11)*Speed*.009f;
  Velocity+=FMath::Clamp((Speed-LastSpeed)*.09f+Turn*.52f,-16.f,16.f);
  for(float T=FMath::Min(.1f,Dt);T>0;T-=.01f){
   float Step=FMath::Min(T,.01f);
   Spring(Side,SideRate,Lateral,Step,85,14);
   Spring(Tip,TipRate,Swing*.72f+Velocity*.03f,Step,79,12);
   Spring(End,EndRate,Tip*.78f+TipRate*.04f,Step,55,10);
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
  // Rotation about mesh X bends a lock behind the head. Mesh Y adds lateral inertia.
  if(Hair.IsValid())Pose[Hair].ConcatenateRotation(FRotator(Side*.45f,0,-Swing*.66f).Quaternion());
  auto Lock=Id("Locks"),Tail=Id("Ends");
  if(Lock.IsValid())Pose[Lock].ConcatenateRotation(FRotator(Side*.55f,0,-Tip*.75f).Quaternion());
  if(Tail.IsValid())Pose[Tail].ConcatenateRotation(FRotator(Side*.28f,0,-End*.7f).Quaternion());
  const float Glance=3.f*FMath::Sin(Clock*.77f)+1.5f*FMath::Sin(Clock*2.3f);
  for(int i=0;i<2;i++){
   auto Eye=Id(i?"RightEye":"LeftEye");
   if(Eye.IsValid())Pose[Eye].ConcatenateRotation(FRotator(0,Glance,.95f*FMath::Sin(Clock*1.42f)).Quaternion());
   for(int Finger=1;Finger<=5;Finger++)for(int Joint=1;Joint<=3;Joint++){
    auto Digit=Id(Fingers[i][Finger-1][Joint-1]);
    if(!Digit.IsValid())continue;
    float Bend=(Finger==1?9.f:Joint==2?37.f:21.f)*Curl*(.76f+.05f*Finger)*(i?1:-1);
    Pose[Digit].ConcatenateRotation(FQuat(FVector::UpVector,FMath::DegreesToRadians(Bend)));
   }
  }
  if(Spine.IsValid())Pose[Spine].ConcatenateRotation(FRotator(0,0,.85f*FMath::Sin(Clock*1.55f)+Lean+Landing*.55f).Quaternion());
  if(Neck.IsValid()&&LastSpeed<5)Pose[Neck].ConcatenateRotation(FRotator(0,2*FMath::Sin(Clock*.71f),0).Quaternion());
  if(!Hip.IsValid())return;
  float Drop=(FMath::Clamp(FMath::Min(Ground[0],Ground[1]),-18.f,5.f)-Landing)*Weight;
  Pose[Hip].AddToTranslation(FVector(0,0,Drop));
  auto Component=[&](FCompactPoseBoneIndex I){
   FTransform T=Pose[I];
   for(auto Parent=Pose.GetParentBoneIndex(I);Parent.IsValid();Parent=Pose.GetParentBoneIndex(Parent))T*=Pose[Parent];
   return T;
  };
  if(Support>0){
   for(int i=0;i<2;i++){
    auto A=Id(i?"RightArm":"LeftArm"),B=Id(i?"RightForeArm":"LeftForeArm"),C=Id(i?"RightHand":"LeftHand");
    if(!A.IsValid()||!B.IsValid()||!C.IsValid())continue;
    auto Base=Component(Pose.GetParentBoneIndex(A)),Arm=Component(A),Elbow=Component(B),Hand=Component(C);
    FVector Target=Palm+FVector(i?-22:22,0,5);
    AnimationCore::SolveTwoBoneIK(Arm,Elbow,Hand,Elbow.GetLocation()+FVector(i?-32:32,-42,12),FMath::Lerp(Hand.GetLocation(),Target,Support),false,1.,1.);
    Pose[A]=Arm.GetRelativeTransform(Base);Pose[B]=Elbow.GetRelativeTransform(Arm);Pose[C]=Hand.GetRelativeTransform(Elbow);
   }
  }
  if(!Grounded)Fixed[0]=Fixed[1]=false;
  if(Weight<.01f)return;
  for(int i=0;i<2;i++){
   auto A=Id(i?"RightUpLeg":"LeftUpLeg"),B=Id(i?"RightLeg":"LeftLeg"),C=Id(i?"RightFoot":"LeftFoot");
   if(!A.IsValid()||!B.IsValid()||!C.IsValid())continue;
   if(!A.IsValid()||!B.IsValid()||!C.IsValid())continue;
   FTransform Base=Component(Hip),Thigh=Component(A),Knee=Component(B),Ankle=Component(C);
   FVector Target=Ankle.GetLocation();
   double Lift=FMath::Max(0.,Target.Z-Drop-10.);
   double Contact=FMath::Clamp(1.-Lift/18.,0.,1.)*Weight;
   Target.Z+=Weight*(Ground[i]-Drop)+Contact*FMath::Clamp(9.-(Target.Z-Drop),0.,5.);
   // Short stance lock, released before the next swing or an abrupt relocation.
   if(Grounded&&LastSpeed>12&&LastSpeed<400&&Lift<5){
    if(!Fixed[i])Plant[i]=MeshFrame.TransformPosition(Target);
    Fixed[i]=true;
    FVector Diff=MeshFrame.InverseTransformPosition(Plant[i])-Target;
    Diff.Z=0;
    if(Diff.Size2D()>14)Fixed[i]=false;
    else Target+=Diff*FMath::SmoothStep(0.,1.,1.-Lift/5.);
   }else Fixed[i]=false;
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
   if(State=="Perch"||State=="Land"||State=="Kneel"||State=="Vault"||State=="Leap")BlendTime=.15f;
   if(State=="Crawl"||State=="Prone")BlendTime=.38f;
   Previous=Current; OldTime=Time; Current=Next;
   Time=LastSpeed>12&&Previous&&Current?OldTime*Current->GetPlayLength()/FMath::Max(.01f,Previous->GetPlayLength()):0;
   Alpha=0;
  }
  if(Previous&&Alpha<1)OldTime=FMath::Fmod(OldTime+Dt,FMath::Max(.01f,Previous->GetPlayLength()));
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
    Output.Pose[Index].BlendWith(Old.Pose[Index],1-FMath::SmoothStep(0.f,1.f,Alpha));
  }
  Adjust(Output.Pose);
  return true;
 }
};
FAnimInstanceProxy* ULifeAnim::CreateAnimInstanceProxy(){return new FLifeProxy(this);}

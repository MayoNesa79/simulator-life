#include "Life.h"
#include "TwoBoneIK.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstanceProxy.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimationPoseData.h"

#include "Animation/BlendSpace1D.h"
#include "Animation/AnimMontage.h"

bool ULifeAnim::ConfigureGait(UBlendSpace1D* Space,const TArray<UAnimSequence*>& Sequences){
#if WITH_EDITOR
 if(!Space||Sequences.Num()!=5||Space->GetBlendSamples().Num())return false;
 auto& Axis=const_cast<FBlendParameter&>(Space->GetBlendParameter(0));
 Axis.DisplayName=TEXT("Velocidad cm/s");
 Axis.Min=0;Axis.Max=560;Axis.GridNum=8;Axis.bSnapToGrid=false;
 const double Speed[]={0,75,158,320,560};
 for(int i=0;i<5;i++)if(!Sequences[i]||Space->AddSample(Sequences[i],FVector(Speed[i],0,0))==INDEX_NONE)return false;
 Space->ValidateSampleData();Space->ResampleData();Space->MarkPackageDirty();
 return Space->GetBlendSamples().Num()==5;
#else
 return false;
#endif
}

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
 UBlendSpace1D* Gait=nullptr;
 UAnimMontage* Action=nullptr;
 float ActionTime=0;
 TArray<FBlendSampleData> Samples;
 int32 Triangle=0;
 bool PreviousAction=false;
 bool BlendWalk=false,Hat=false,LongHair=false;
 float Smile=0,Brow=0,Strand=0,StrandRate=0,HeadYaw=0,Phase04=0;
 bool Walking()const{return State=="Walk"||State=="Run"||State=="Jog"||State=="Slow"||State=="Idle";}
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
  const bool WasWalking=Walking();
  State=P->Clip;
  Gait=P->Gait;
  BlendWalk=Gait&&Walking()&&Gait->GetBlendSamples().Num()==5;
  Hat=P->Profile&&P->Profile->Hat;
  LongHair=P->Profile&&P->Profile->Hair==3;
  float Look=FMath::Clamp(FMath::FindDeltaAngleDegrees(P->GetActorRotation().Yaw,P->GetControlRotation().Yaw),-48.f,48.f);
  const float PrevHead=HeadYaw;
  HeadYaw=FMath::FInterpTo(HeadYaw,P->Dressing||P->First?0.f:Look*.29f,Dt,6);
  Smile=FMath::FInterpTo(Smile,P->Dressing?.72f+.22f*FMath::Sin(Clock*1.7f):State=="Seat"?.48f:State=="Idle"?.20f:0.f,Dt,3);
  Brow=FMath::FInterpTo(Brow,State=="Leap"||State=="Vault"?.9f:State=="Run"?-.32f:.22f*FMath::Sin(Clock*1.9f),Dt,5);
  if(!WasWalking&&BlendWalk)Phase04=0;
  MeshFrame=M->GetComponentTransform();
  Grounded=P->GetCharacterMovement()->IsMovingOnGround()&&P->Pose==EPosture::Standing;
  const float Age=.92f-P->VaultTime;
  Palm=MeshFrame.InverseTransformPosition(P->Ledge);
  Support=State=="Vault"?FMath::SmoothStep(0.f,.095f,Age)*(1-FMath::SmoothStep(.145f,.35f,Age)):0;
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
   // Only average the forefoot and heel when they land on the same tread.
   if(Found){
    FVector Toe=Foot+P->GetActorForwardVector()*13;
    FHitResult Front;
    if(P->GetWorld()->LineTraceSingleByChannel(Front,Toe+FVector(0,0,44),Toe-FVector(0,0,50),ECC_Visibility,FCollisionQueryParams(NAME_None,false,P))){
     double Rise=Front.ImpactPoint.Z-Hit.ImpactPoint.Z;
     if(FMath::Abs(Rise)<6)Hit.ImpactPoint.Z+=Rise*.35;
     else if(Rise>6&&Rise<22&&P->GetVelocity().Size2D()>25)Hit.ImpactPoint.Z+=Rise*.42;
    }
   }
   Ground[i]=FMath::FInterpTo(Ground[i],Found?FMath::Clamp(float(Hit.ImpactPoint.Z-Foot.Z),-26.f,27.f):0.f,Dt,Found&&Hit.ImpactPoint.Z-Foot.Z>Ground[i]?32:21);
   auto Up=Found?M->GetComponentTransform().InverseTransformVectorNoScale(Hit.ImpactNormal):FVector::UpVector;
   Normal[i]=FMath::VInterpTo(Normal[i],Up.Z>.7?Up:FVector::UpVector,Dt,12).GetSafeNormal();
  }
  float Speed=P->GetVelocity().Size2D(),Yaw=P->GetActorRotation().Yaw;
  float Turn=FMath::Clamp(FMath::FindDeltaAngleDegrees(LastYaw,Yaw)+HeadYaw-PrevHead,-18.f,18.f);
  float Lateral=FMath::Clamp(Turn/FMath::Max(Dt,.001f)*.026f,-12.f,12.f);
  // Limit the backward swing when the head and shoulders are close to the floor.
  if(State=="Prone"||State=="Crawl"){
   Swing=FMath::Clamp(Swing,-3.f,3.f);Side*=.6f;Tip*=.6f;End*=.6f;
  }
  const bool FloorPose=State=="Prone"||State=="Crawl";
  const float Clearance=FloorPose?0.f:State=="Seat"?3.f:1.6f;
  float Target=Clearance+Speed*.013f+FMath::Sin(Phase04*4*PI)*Speed*.009f;
  Target+=FMath::Clamp(float(P->GetVelocity().Z)*.012f,-4.f,5.f);
  Velocity+=FMath::Clamp((Speed-LastSpeed)*.09f+Turn*.52f,-16.f,16.f);
  for(float T=FMath::Min(.1f,Dt);T>0;T-=.01f){
   float Step=FMath::Min(T,.01f);
   Spring(Strand,StrandRate,-Lateral*.76f+(Speed-LastSpeed)*.12f,Step,108,12);
   Spring(Side,SideRate,Lateral,Step,85,14);
   Spring(Tip,TipRate,Swing*.72f+Velocity*.03f,Step,79,12);
   Spring(End,EndRate,Tip*.78f+TipRate*.04f,Step,55,10);
   Velocity+=((Target-Swing)*110-13*Velocity)*Step;
   // Project the chain onto angular limits around neck, shoulder line and hat.
   const float Limit=FloorPose?3.f:Hat?9.f:15.f;
   Swing=FMath::Clamp(Swing+Velocity*Step,FloorPose?-2.f:-1.f,Limit);
   Side=FMath::Clamp(Side,-Limit*.72f,Limit*.72f);
   Tip=FMath::Clamp(Tip,-Swing*.65f,Limit*.7f);
   End=FMath::Clamp(End,-Tip*.7f,Limit*.68f);
   Strand=FMath::Clamp(Strand,-Limit*.56f,Limit*.56f);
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
  if(Hair.IsValid())Pose[Hair].ConcatenateRotation(FRotator(Side*.45f,0,Swing*.57f).Quaternion());
  auto Lock=Id("Locks"),Tail=Id("Ends");
  if(Lock.IsValid())Pose[Lock].ConcatenateRotation(FRotator(Side*.55f,0,Tip*.5f).Quaternion());
  if(Tail.IsValid())Pose[Tail].ConcatenateRotation(FRotator(Side*.28f,0,End*.42f).Quaternion());
  const float Glance=3.f*FMath::Sin(Clock*.77f)+1.5f*FMath::Sin(Clock*2.3f);
  for(int i=0;i<2;i++){
   const float Sign=i?-1.f:1.f;
   auto Corner=Id(i?"RightSmile":"LeftSmile"),Arch=Id(i?"RightBrow":"LeftBrow"),Wisp=Id(i?"RightWisp":"LeftWisp");
   if(Corner.IsValid())Pose[Corner].AddToTranslation(FVector(Sign*.165f,.018f,.235f)*Smile);
   if(Arch.IsValid())Pose[Arch].AddToTranslation(FVector(0,0,.24f*Brow));
   if(Wisp.IsValid())Pose[Wisp].ConcatenateRotation(FRotator(Strand*.65f,0,-Tip*.25f).Quaternion());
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
  if(Neck.IsValid())Pose[Neck].ConcatenateRotation(FRotator(0,HeadYaw,0).Quaternion());
  if(Neck.IsValid()&&LastSpeed<5)Pose[Neck].ConcatenateRotation(FRotator(0,2*FMath::Sin(Clock*.71f),0).Quaternion());
  if(!Hip.IsValid())return;
  float Drop=(FMath::Clamp(FMath::Min(Ground[0],Ground[1]),-21.f,7.f)-Landing)*Weight;
  auto Waist=Id("Spine");
  if(Waist.IsValid()&&Support>0)Pose[Waist].ConcatenateRotation(FRotator(0,0,37.f*Support).Quaternion());
  Pose[Hip].AddToTranslation(FVector(0,-6*Support,Drop-33.f*Support));
  auto Component=[&](FCompactPoseBoneIndex I){
   FTransform T=Pose[I];
   for(auto Parent=Pose.GetParentBoneIndex(I);Parent.IsValid();Parent=Pose.GetParentBoneIndex(Parent))T*=Pose[Parent];
   return T;
  };
  if(LongHair&&Hair.IsValid()&&Lock.IsValid()&&Tail.IsValid()&&Spine.IsValid()&&Neck.IsValid()){
   // Test three guide points against the back plane in upper torso space.
   // Rotate each free joint away from the shoulders before solving its child.
   const FTransform Torso=Component(Spine);
   const FVector Rear=Torso.TransformVectorNoScale(FVector(0,-1,0));
   const FVector Reference=Component(Neck).GetLocation();
   auto Separate=[&](FCompactPoseBoneIndex Joint,FVector Guide,double Clearance){
    FTransform T=Component(Joint);
    FVector Ray=T.TransformVectorNoScale(Guide);
    double Depth=FVector::DotProduct(T.GetLocation()+Ray-Reference,Rear);
    double Push=FMath::Clamp(Clearance-Depth,0.,Guide.Size()*.43);
    if(Push>.001){
     T.SetRotation(FQuat::FindBetweenVectors(Ray,Ray+Rear*Push)*T.GetRotation());
     Pose[Joint]=T.GetRelativeTransform(Component(Pose.GetParentBoneIndex(Joint)));
    }
   };
   Separate(Hair,FVector(0,-4,-12),10.5);
   Separate(Lock,FVector(0,-6,-10),13.5);
   Separate(Tail,FVector(0,-5,-18),14.);
  }
  if(BlendWalk&&LastSpeed>15){
   for(int i=0;i<2;i++){
    auto A=Id(i?"RightArm":"LeftArm"),C=Id(i?"RightHand":"LeftHand");
    if(!A.IsValid()||!C.IsValid())continue;
    auto Arm=Component(A);
    FVector Delta=Component(C).GetLocation()-Arm.GetLocation();
    double S=i?-1.:1.;
    double Out=FMath::Clamp(23.-Component(C).GetLocation().X*S,0.,8.);
    Arm.SetRotation(FQuat::FindBetweenVectors(Delta,Delta+FVector(S*Out,0,0))*Arm.GetRotation());
    Pose[A]=Arm.GetRelativeTransform(Component(Pose.GetParentBoneIndex(A)));
   }
  }
  if(Support>0){
   for(int i=0;i<2;i++){
    auto A=Id(i?"RightArm":"LeftArm"),B=Id(i?"RightForeArm":"LeftForeArm"),C=Id(i?"RightHand":"LeftHand");
    if(!A.IsValid()||!B.IsValid()||!C.IsValid())continue;
    auto Base=Component(Pose.GetParentBoneIndex(A)),Arm=Component(A),Elbow=Component(B),Hand=Component(C);
    FVector Target=Palm+FVector(i?-23:23,7,8);
    AnimationCore::SolveTwoBoneIK(Arm,Elbow,Hand,Elbow.GetLocation()+FVector(i?-32:32,-42,12),FMath::Lerp(Hand.GetLocation(),Target,Support),false,1.,1.);
    Pose[A]=Arm.GetRelativeTransform(Base);Pose[B]=Elbow.GetRelativeTransform(Arm);Pose[C]=Hand.GetRelativeTransform(Elbow);
   }
  }
  // Keep the leading shoe clear of the top during the supported part of the vault.
  if(Support>.1f){
   auto A=Id("LeftUpLeg"),B=Id("LeftLeg"),C=Id("LeftFoot");
   if(A.IsValid()&&B.IsValid()&&C.IsValid()){
    auto Base=Component(Hip),Thigh=Component(A),Knee=Component(B),Foot=Component(C);
    FVector Target=Foot.GetLocation();
    if(Target.Y>Palm.Y-16&&Target.Z<Palm.Z+10){
     Target.Z=FMath::Lerp(Target.Z,Palm.Z+10.,double(Support));
     AnimationCore::SolveTwoBoneIK(Thigh,Knee,Foot,Knee.GetLocation()+FVector(6,60,0),Target,false,1.,1.);
     Pose[A]=Thigh.GetRelativeTransform(Base);Pose[B]=Knee.GetRelativeTransform(Thigh);Pose[C]=Foot.GetRelativeTransform(Knee);
    }
   }
  }
  if(!Grounded)Fixed[0]=Fixed[1]=false;
  if(Weight<.01f)return;
  for(int i=0;i<2;i++){
   auto A=Id(i?"RightUpLeg":"LeftUpLeg"),B=Id(i?"RightLeg":"LeftLeg"),C=Id(i?"RightFoot":"LeftFoot");
   if(!A.IsValid()||!B.IsValid()||!C.IsValid())continue;
   FTransform Base=Component(Hip),Thigh=Component(A),Knee=Component(B),Ankle=Component(C);
   FVector Target=Ankle.GetLocation();
   double Lift=FMath::Max(0.,Target.Z-Drop-10.);
   double Contact=FMath::Clamp(1.-Lift/18.,0.,1.)*Weight;
   Target.Z+=Weight*(Ground[i]-Drop)+Contact*FMath::Clamp(9.-(Target.Z-Drop),0.,5.);
   // Short stance lock, released before the next swing or an abrupt relocation.
   if(Grounded&&LastSpeed>12&&LastSpeed<570&&Lift<5){
    if(!Fixed[i])Plant[i]=MeshFrame.TransformPosition(Target);
    Fixed[i]=true;
    FVector Diff=MeshFrame.InverseTransformPosition(Plant[i])-Target;
    Diff.Z=0;
    if(Diff.Size2D()>FMath::Clamp(LastSpeed*.095f,12.f,22.f))Fixed[i]=false;
    else Target+=Diff*FMath::SmoothStep(0.,1.,1.-Lift/5.);
   }else Fixed[i]=false;
   FVector Pole=Knee.GetLocation()+FVector(i?-5:5,75,0);
   AnimationCore::SolveTwoBoneIK(Thigh,Knee,Ankle,Pole,Target,false,1.,1.);
   Ankle.SetRotation(FQuat::Slerp(FQuat::Identity,FQuat::FindBetweenNormals(FVector::UpVector,Normal[i]),Contact)*Ankle.GetRotation());
   Pose[A]=Thigh.GetRelativeTransform(Base);Pose[B]=Knee.GetRelativeTransform(Thigh);Pose[C]=Ankle.GetRelativeTransform(Knee);
  }
 }
 void PreUpdate(UAnimInstance* Instance,float Dt) override {
  FAnimInstanceProxy::PreUpdate(Instance,Dt);
  auto* P=Cast<ALifePlayer>(Instance->TryGetPawnOwner());
  if(!P)return;
  const bool WasBlending=BlendWalk;
  const bool WasAction=Action!=nullptr;
  auto* Montage=P->Interactions.FindRef(P->Clip).Get();
  if(Montage!=Action){
   Action=Montage;ActionTime=0;
   if(Action&&FParse::Param(FCommandLine::Get(),TEXT("LifeTest")))UE_LOG(LogTemp,Display,TEXT("ACTION %s"),*Action->GetName());
  }
  if(Action){
   const float Duration=P->Clip=="Vault"?.72f:P->Clip=="Land"?.19f:P->Clip=="Perch"?.32f:.36f;
   ActionTime=FMath::Min(ActionTime+Dt*(Action->GetPlayLength()/Duration),FMath::Max(0.f,Action->GetPlayLength()-.001f));
  }
  Sample(P,Dt);
  UAnimSequence* Next=P->Clips.FindRef(P->Clip);
  if(BlendWalk){
   Samples.Reset();
   BlendWalk=Gait->GetSamplesFromBlendInput(FVector(LastSpeed,0,0),Samples,Triangle,true)&&Samples.Num()>0;
   if(BlendWalk){
    float Hz=0;
    for(auto& S:Samples)if(S.Animation){
     float Reference=S.SampleDataIndex==1?104:S.SampleDataIndex==2?154:S.SampleDataIndex==3?345:430;
     Hz+=S.TotalWeight*(S.SampleDataIndex==0?1.f:FMath::Clamp(LastSpeed/Reference,.35f,1.55f))/FMath::Max(.01f,S.Animation->GetPlayLength());
    }
    Phase04=FMath::Frac(Phase04+Dt*Hz);
    for(auto& S:Samples)if(S.Animation)S.Time=Phase04*S.Animation->GetPlayLength();
   }
  }
  if(Next!=Current&&BlendWalk&&WasBlending){Current=Next;Time=Current?Phase04*Current->GetPlayLength():0;}
  if(Next!=Current){
   BlendTime=(P->Pose==EPosture::Seat||P->Pose==EPosture::Prone||P->SeatBlend>.1f)?.44f:.23f;
   if(State=="Perch"||State=="Land"||State=="Kneel"||State=="Vault"||State=="Leap")BlendTime=.15f;
   if(State=="Crawl"||State=="Prone")BlendTime=.38f;
   if(State=="Vault")BlendTime=.11f;
   PreviousAction=WasAction;
   Previous=Current; OldTime=Time; Current=Next;
   Time=LastSpeed>12&&Previous&&Current?OldTime*Current->GetPlayLength()/FMath::Max(.01f,Previous->GetPlayLength()):0;
   Alpha=0;
  }
  if(Action)Time=ActionTime;
  // On leaving a one-shot, keep its final pose through the fade instead of wrapping.
  if(Previous&&PreviousAction)OldTime=FMath::Min(OldTime,Previous->GetPlayLength()-.001f);
  else if(Previous&&Alpha<1)OldTime=FMath::Fmod(OldTime+Dt,FMath::Max(.01f,Previous->GetPlayLength()));
  Alpha=FMath::Min(1.f,Alpha+Dt/BlendTime);
  if(BlendWalk&&Current)Time=Phase04*Current->GetPlayLength();
  else if(Current&&!Action)Time=FMath::Fmod(Time+Dt*P->Rate,FMath::Max(.01f,Current->GetPlayLength()));
 }
 bool Evaluate(FPoseContext& Output) override {
  Output.ResetToRefPose();
  if(!Current)return true;
  FAnimationPoseData Data(Output);
  if(BlendWalk)Gait->GetAnimationPose(Samples,FAnimExtractContext(double(Time)),Data);
  else if(Action&&!Action->SlotAnimTracks.IsEmpty()){
   Action->SlotAnimTracks[0].AnimTrack.GetAnimationPose(Data,FAnimExtractContext(double(ActionTime)));
  }
  else Current->GetAnimationPose(Data,FAnimExtractContext(double(Time)));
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

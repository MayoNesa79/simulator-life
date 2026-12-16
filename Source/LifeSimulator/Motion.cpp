#include "Life.h"
#include "Animation/AnimInstanceProxy.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimationPoseData.h"

struct FLifeProxy : FAnimInstanceProxy {
 using FAnimInstanceProxy::FAnimInstanceProxy;
 UAnimSequence *Current=nullptr,*Previous=nullptr;
 float Time=0,OldTime=0,Alpha=1;
 void PreUpdate(UAnimInstance* Instance,float Dt) override {
  FAnimInstanceProxy::PreUpdate(Instance,Dt);
  auto* P=Cast<ALifePlayer>(Instance->TryGetPawnOwner());
  if(!P)return;
  UAnimSequence* Next=P->Clips.FindRef(P->Clip);
  if(Next!=Current){
   Previous=Current; OldTime=Time; Current=Next; Time=0; Alpha=0;
  }
  Alpha=FMath::Min(1.f,Alpha+Dt*4);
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
  return true;
 }
};
FAnimInstanceProxy* ULifeAnim::CreateAnimInstanceProxy(){return new FLifeProxy(this);}

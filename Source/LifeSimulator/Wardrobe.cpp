#include "Life.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/GameViewportClient.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Layout/SBox.h"
#include "Framework/Application/SlateApplication.h"

void ALifePlayer::ApplyLook(){
 auto Body=GetMesh();
 const auto Slots=Body->GetMaterialSlotNames();
 for(int32 i=0;i<Slots.Num();++i){
  FString S=Slots[i].ToString();
  bool Show=true;
  if(S.StartsWith("Skin")||S=="Eyes"){
   const TCHAR* Path=S=="Eyes"?TEXT("/Game/Eva05/M_Iris.M_Iris"):TEXT("/Game/Eva05/M_Piel.M_Piel");
   if(auto Material=LoadObject<UMaterialInterface>(nullptr,Path)){
    Body->SetMaterial(i,Material);
    if(S=="Skin0"&&Profile->Makeup){
     const FString Palette=FString::Printf(TEXT("/Game/Eva05/SkinPalette%d.SkinPalette%d"),Profile->Makeup,Profile->Makeup);
     if(auto Map=LoadObject<UTexture2D>(nullptr,*Palette))
      if(auto D=Body->CreateDynamicMaterialInstance(i,Material)){
       D->SetTextureParameterValue("Piel",Map);
       if(FParse::Param(FCommandLine::Get(),TEXT("LifeTest"))){
        UTexture* Bound=nullptr;
        D->GetTextureParameterValue(FMaterialParameterInfo(TEXT("Piel")),Bound);
        UE_LOG(LogTemp,Display,TEXT("PALETTE index=%d bound=%d"),Profile->Makeup,Bound==Map);
       }
      }
    }
   }
  }
  if(S=="Brows"||S=="Lashes"){
   if(auto Mat=LoadObject<UMaterialInterface>(nullptr,*FString::Printf(TEXT("/Game/Eva05/M_%s.M_%s"),*S,*S)))Body->SetMaterial(i,Mat);
  }
  if(S.StartsWith("Jacket"))Show=Profile->Jacket;
  if(S.StartsWith("Top"))Show=!Profile->Jacket&&S==FString::Printf(TEXT("Top%d"),Profile->Top);
  if(S.StartsWith("Legs"))Show=S==FString::Printf(TEXT("Legs%d"),Profile->Bottom);
  if(S.StartsWith("Shoe"))Show=S==FString::Printf(TEXT("Shoe%d"),Profile->Shoes);
  if(S.StartsWith("Hair"))Show=S==FString::Printf(TEXT("Hair%d"),Profile->Hair);
  const bool Locks=S=="Fringe"||S=="Cascade";
  if(S=="Fringe")Show=Profile->Hair!=1&&!Profile->Hat;
  if(S=="Cascade")Show=Profile->Hair==3;
  if((S.StartsWith("Hair")||Locks)&&Show){
   auto Master=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Eva05/M_Pelo.M_Pelo"));
   if(Master){
    auto Dyn=Body->CreateDynamicMaterialInstance(i,Master);
    if(Dyn){
     const FLinearColor Colors[]={FLinearColor::White,FLinearColor(.18f,.16f,.16f),FLinearColor(1.7f,.58f,.37f),FLinearColor(2.7f,2.1f,1.3f)};
     Dyn->SetVectorParameterValue("Tono",Colors[FMath::Clamp(Profile->Tone,0,3)]);
     Dyn->SetTextureParameterValue("Mapa",LoadObject<UTexture2D>(nullptr,*FString::Printf(TEXT("/Game/Eva05/Eva/Textures/%sMap.%sMap"),*(Locks?FString("Fringe"):S),*(Locks?FString("Fringe"):S))));
    }
   }
  }
  if(S.StartsWith("Hat"))Show=Profile->Hat;
  if(S.StartsWith("Skin")){
   int32 Mask=FCString::Atoi(*S.Mid(4));
   Show=!(Mask & (1<<(Mask>=16?Profile->Bottom:(Profile->Jacket?3:Profile->Top))));
  }
  for(int32 L=0;L<Body->GetNumLODs();++L)Body->ShowMaterialSection(i,i,Show,L);
  UE_LOG(LogTemp,Verbose,TEXT("Look %s %d"),*S,Show);
 }
 UE_LOG(LogTemp,Display,TEXT("WARDROBE slots=%d first=%s"),Slots.Num(),Slots.IsEmpty()?TEXT("-"):*Slots[0].ToString());
}
void ALifePlayer::Dress(){
 if(!Profile||Pose!=EPosture::Standing||VaultTime>0||Transition>0)return;
 if(!Dressing){
  Aligning=false;OldView=GetControlRotation();RestoreView=First;
  if(First)Switch();
  Dressing=true;Row=0;
  Controller->SetControlRotation(FRotator(-5,GetActorRotation().Yaw+180,0));
  Arm->TargetArmLength=328;Arm->SocketOffset.Y=-65;
 }else{
  Dressing=false;Controller->SetControlRotation(OldView);
  Arm->TargetArmLength=ZoomDistance;Arm->SocketOffset.Y=42;
  if(RestoreView)Switch();
  Save();
 }
}
void ALifePlayer::Select(int32 D){
 if(!Dressing)return;
 if(FMath::Abs(D)==10){Row=(Row+D/10+9)%9;return;}
 auto Next=[D](int32 N,int32 Count){return (N+D+Count)%Count;};
 switch(Row){
 case 0:Profile->Jacket=false;Profile->Top=Profile->Bottom=Profile->Shoes=Next(Profile->Top,Styles.Num());break;
 case 1:Profile->Top=Next(Profile->Top,Styles.Num());break;
 case 2:Profile->Bottom=Next(Profile->Bottom,Styles.Num());break;
 case 3:Profile->Shoes=Next(Profile->Shoes,Styles.Num());break;
 case 4:Profile->Hair=Next(Profile->Hair,Haircuts.Num());break;
 case 6:Profile->Jacket=!Profile->Jacket;break;
 case 8:Profile->Makeup=Next(Profile->Makeup,3);break;
 case 7:Profile->Tone=Next(Profile->Tone,4);break;
 case 5:Profile->Hat=!Profile->Hat;break;
 }
 ApplyLook();Save();
}
void ALifePlayer::EditName(){
 if(!Dressing)return;
 auto PC=CastChecked<APlayerController>(GetController());
 auto Viewport=GetWorld()->GetGameViewport();
 if(!Viewport)return;
 TSharedPtr<SEditableTextBox> Field;
 auto Panel=SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Center);
 TWeakPtr<SBox> WeakPanel=Panel;
 Panel->SetContent(SNew(SBox).WidthOverride(320)[SAssignNew(Field,SEditableTextBox).Text(FText::FromString(Profile->Name)).SelectAllTextWhenFocused(true).OnTextCommitted(FOnTextCommitted::CreateWeakLambda(this,[this,WeakPanel,PC,Viewport](const FText& Text,ETextCommit::Type Type){
  if(auto Valid=WeakPanel.Pin()){
   if(Type==ETextCommit::OnEnter)Nombre(Text.ToString());
   Viewport->RemoveViewportWidgetContent(Valid.ToSharedRef());
   PC->SetInputMode(FInputModeGameOnly());
  }
 }))]);
 Viewport->AddViewportWidgetContent(Panel,99);
 PC->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Field));
}

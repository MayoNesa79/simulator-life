#include "Life.h"
#include "UnrealClient.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Animation/AnimSequence.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameUserSettings.h"

ALifePlayer::ALifePlayer(){
 PrimaryActorTick.bCanEverTick=true;
 GetCapsuleComponent()->InitCapsuleSize(33,94);
 bUseControllerRotationYaw=false;
 auto M=GetCharacterMovement();
 M->bOrientRotationToMovement=true;
 M->RotationRate=FRotator(0,500,0); M->MaxStepHeight=41;
 M->JumpZVelocity=445; M->AirControl=.38f; M->BrakingDecelerationWalking=1000;
 M->MaxAcceleration=1100;
 GetMesh()->SetRelativeLocation(FVector(0,0,-94));
 GetMesh()->SetRelativeRotation(FRotator(0,-90,0));
 GetMesh()->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
 GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 Arm=CreateDefaultSubobject<USpringArmComponent>("Brazo");
 Arm->SetupAttachment(RootComponent); Arm->TargetArmLength=340;
 Arm->SetRelativeLocation(FVector(0,0,59)); Arm->SocketOffset.Y=42;
 Arm->bUsePawnControlRotation=true; Arm->bEnableCameraLag=true;
 Arm->CameraLagSpeed=13; Arm->ProbeSize=14;
 View=CreateDefaultSubobject<UCameraComponent>("Exterior");
 View->SetupAttachment(Arm,USpringArmComponent::SocketName); View->FieldOfView=78;
 Eyes=CreateDefaultSubobject<UCameraComponent>("Ojos");
 Eyes->SetupAttachment(RootComponent); Eyes->SetRelativeLocation(FVector(10,0,72));
 Eyes->bUsePawnControlRotation=true; Eyes->bAutoActivate=false;
}
void ALifePlayer::BeginPlay(){
 Super::BeginPlay();
 if(UGameplayStatics::DoesSaveGameExist("Perfil",0))Profile=Cast<ULifeProfile>(UGameplayStatics::LoadGameFromSlot("Perfil",0));
 if(!Profile)Profile=NewObject<ULifeProfile>(this);
 Calidad(Profile->Quality);
 FString Base=TEXT("/Game/Ana/Ana/SkeletalMeshes/Ana");
 GetMesh()->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr,*(Base+TEXT(".Ana"))));
 for(FString N: TArray<FString>{"Idle","Walk","Run","Low","Duck","Seat","Leap","Prone","Crawl"})
  Clips.Add(FName(*N),LoadObject<UAnimSequence>(nullptr,*(Base+N+TEXT(".Ana")+N)));
 GetMesh()->SetAnimInstanceClass(ULifeAnim::StaticClass());
 UE_LOG(LogTemp,Display,TEXT("LAB mesh=%s bounds=%s clips=%d"),*GetNameSafe(GetMesh()->GetSkeletalMeshAsset()),*GetMesh()->Bounds.BoxExtent.ToString(),Clips.Num());
}
void ALifePlayer::Save(){UGameplayStatics::SaveGameToSlot(Profile,"Perfil",0);}
void ALifePlayer::Nombre(const FString& Nuevo){
 if(!Nuevo.TrimStartAndEnd().IsEmpty()){Profile->Name=Nuevo.TrimStartAndEnd().Left(20); Save();}
}
void ALifePlayer::Calidad(int32 Nivel){
 Profile->Quality=FMath::Clamp(Nivel,0,3);
 if(auto S=UGameUserSettings::GetGameUserSettings()){
  S->SetOverallScalabilityLevel(Profile->Quality); S->SetFrameRateLimit(60); S->ApplyNonResolutionSettings();
 }
 Save();
}
void ALifePlayer::SetupPlayerInputComponent(UInputComponent* Input){
 auto C=CastChecked<UEnhancedInputComponent>(Input);
 Keys=NewObject<UInputMappingContext>(this);
 auto Key=[this](FKey K,bool Axis=false){
  auto A=NewObject<UInputAction>(Keys);
  A->ValueType=Axis?EInputActionValueType::Axis1D:EInputActionValueType::Boolean;
  A->bTriggerWhenPaused=K==EKeys::Escape||K==EKeys::F10;
  Keys->MapKey(A,K);return A;
 };
 using T=ETriggerEvent;
 for(auto Pair:TMap<FKey,float>{{EKeys::W,0},{EKeys::S,180},{EKeys::A,-90},{EKeys::D,90}})
  C->BindAction(Key(Pair.Key),T::Triggered,this,&ALifePlayer::Move,Pair.Value);
 C->BindAction(Key(EKeys::MouseX,true),T::Triggered,this,&ALifePlayer::LookX);
 C->BindAction(Key(EKeys::MouseY,true),T::Triggered,this,&ALifePlayer::LookY);
 C->BindAction(Key(EKeys::V),T::Started,this,&ALifePlayer::Switch);
 C->BindAction(Key(EKeys::SpaceBar),T::Started,this,&ALifePlayer::Leap);
 C->BindAction(Key(EKeys::E),T::Started,this,&ALifePlayer::Use);
 C->BindAction(Key(EKeys::LeftControl),T::Started,this,&ALifePlayer::Change,EPosture::Low);
 C->BindAction(Key(EKeys::Z),T::Started,this,&ALifePlayer::Change,EPosture::Prone);
 C->BindAction(Key(EKeys::Escape),T::Started,this,&ALifePlayer::PauseGame);
 C->BindActionValueLambda(Key(EKeys::F10),T::Started,[this](const FInputActionValue&){if(UGameplayStatics::IsGamePaused(this))UKismetSystemLibrary::QuitGame(this,nullptr,EQuitPreference::Quit,false);});
 C->BindActionValueLambda(Key(EKeys::T),T::Started,[this](const FInputActionValue&){Jog=!Jog;});
 auto Shift=Key(EKeys::LeftShift),Alt=Key(EKeys::LeftAlt);
 for(auto Event:{T::Started,T::Completed,T::Canceled}){
  C->BindActionValueLambda(Shift,Event,[this](const FInputActionValue& V){Fast=V.Get<bool>();});
  C->BindActionValueLambda(Alt,Event,[this](const FInputActionValue& V){Slow=V.Get<bool>();});
 }
 auto PC=CastChecked<APlayerController>(GetController());
 if(auto Sub=ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))Sub->AddMappingContext(Keys,0);
 PC->SetInputMode(FInputModeGameOnly());
 PC->SetControlRotation(FRotator(-12,0,0));
}
void ALifePlayer::Move(float Angle){
 if(Pose!=EPosture::Seat)AddMovementInput(FRotator(0,GetControlRotation().Yaw+Angle,0).Vector());
}
void ALifePlayer::LookX(const FInputActionValue& V){AddControllerYawInput(V.Get<float>()*.65);}
void ALifePlayer::LookY(const FInputActionValue& V){AddControllerPitchInput(-V.Get<float>()*.65);}
void ALifePlayer::Switch(){
 First=!First; View->SetActive(!First); Eyes->SetActive(First);
 bUseControllerRotationYaw=First&&Pose!=EPosture::Seat;
 GetCharacterMovement()->bOrientRotationToMovement=!First;
 if(First)GetMesh()->HideBoneByName("Head",PBO_None);else GetMesh()->UnHideBoneByName("Head");
}
void ALifePlayer::PauseGame(){UGameplayStatics::SetGamePaused(this,!UGameplayStatics::IsGamePaused(this));}
void ALifePlayer::Change(EPosture Next){
 if(GetCharacterMovement()->IsFalling())return;
 if(Pose==Next)Next=EPosture::Standing;
 if(Pose==EPosture::Seat&&Next!=EPosture::Standing)return;
 auto C=GetCapsuleComponent();
 float H=Next==EPosture::Low?74:Next==EPosture::Prone?34:94;
 FVector Pos=GetActorLocation()+FVector(0,0,H-C->GetUnscaledCapsuleHalfHeight());
 if(GetWorld()->OverlapBlockingTestByChannel(Pos,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeCapsule(32,H-1),FCollisionQueryParams(NAME_None,false,this)))return;
 C->SetCapsuleHalfHeight(H,false); SetActorLocation(Pos);
 GetMesh()->SetRelativeLocation(FVector(Next==EPosture::Seat?-55:0,0,-H+(Next==EPosture::Seat?10:0)));
 Pose=Next; bUseControllerRotationYaw=First&&Pose!=EPosture::Seat;
}
void ALifePlayer::Use(){
 auto Lab=GetWorld()->GetAuthGameMode<ALabMode>();if(!Lab)return;
 if(Pose==EPosture::Seat){Change(EPosture::Standing);return;}
 if(Pose!=EPosture::Standing)return;
 if(FVector::Dist2D(GetActorLocation(),Lab->Seat)<175){
  if(TeleportTo(Lab->Seat+FVector(65,0,96),FRotator::ZeroRotator)){
   GetCharacterMovement()->StopMovementImmediately();Change(EPosture::Seat);
  }
 }else if(FVector::Dist2D(GetActorLocation(),Lab->Door->GetActorLocation())<175){
  auto D=Lab->Door;
  if(!D->IsHidden()||FMath::Abs(GetActorLocation().X-D->GetActorLocation().X)>45){
   D->SetActorHiddenInGame(!D->IsHidden());D->SetActorEnableCollision(!D->IsHidden());
  }
 }
}
void ALifePlayer::Leap(){
 if(Pose!=EPosture::Standing){Change(EPosture::Standing);return;}
 if(!CanJump())return;
 FHitResult Hit;
 FVector Start=GetActorLocation()-FVector(0,0,40),Dir=GetActorForwardVector();
 if(GetWorld()->LineTraceSingleByChannel(Hit,Start,Start+Dir*95,ECC_Visibility,FCollisionQueryParams(NAME_None,false,this)))
  LaunchCharacter(Dir*255+FVector(0,0,470),true,true);
 else LaunchCharacter(FVector(0,0,445),false,true);
}
void ALifePlayer::Tick(float Dt){
 Super::Tick(Dt);
 auto M=GetCharacterMovement();
 float Speed=GetVelocity().Size2D();
 bool Sprint=Fast&&!Slow&&!Tired&&Pose==EPosture::Standing;
 M->MaxWalkSpeed=Pose==EPosture::Prone?55:Pose==EPosture::Low?106:Slow?75:Sprint?560:Jog?320:158;
 Energy=FMath::Clamp(Energy+Dt*(Sprint&&Speed>200?-14:Speed<5?12:5),0.f,100.f);
 if(Energy<=0)Tired=true;else if(Energy>30)Tired=false;
 bool Moving=Speed>5;
 Clip=Pose==EPosture::Seat?"Seat":Pose==EPosture::Prone?(Moving?"Crawl":"Prone"):Pose==EPosture::Low?(Moving?"Duck":"Low"):M->IsFalling()?"Leap":Speed>235?"Run":Moving?"Walk":"Idle";
 Rate=Clip=="Run"?Speed/410:Clip=="Walk"?Speed/158:Clip=="Crawl"?.55:Clip=="Duck"?.72:1;
 float Height=Pose==EPosture::Prone?31:Pose==EPosture::Seat?108:Pose==EPosture::Low?114:146;
 float Z=Height-GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
 Eyes->SetRelativeLocation(FMath::VInterpTo(Eyes->GetRelativeLocation(),FVector(Pose==EPosture::Seat?-34:Pose==EPosture::Prone?30:21,0,Z),Dt,14));
 Arm->SetRelativeLocation(FMath::VInterpTo(Arm->GetRelativeLocation(),FVector(0,0,Z-14),Dt,10));
 auto Lab=GetWorld()->GetAuthGameMode<ALabMode>();
 if(Lab)Prompt=Pose==EPosture::Seat?TEXT("E   Levantarse"):FVector::Dist2D(GetActorLocation(),Lab->Seat)<175?TEXT("E   Sentarse"):FVector::Dist2D(GetActorLocation(),Lab->Door->GetActorLocation())<175?TEXT("E   Abrir / cerrar"):TEXT("");
 if(FParse::Param(FCommandLine::Get(),TEXT("LifeTest")))Test(Dt);
}
void ALifePlayer::Test(float Dt){
 static float Elapsed=0;
 static bool JumpSeen=false;
 if(!JumpSeen&&Elapsed>8&&Elapsed<9&&Clip=="Leap"){
  JumpSeen=true;UE_LOG(LogTemp,Display,TEXT("LAB salto confirmado"));
 }
 int Step=int(Elapsed);Elapsed+=Dt;
 
 auto PC=CastChecked<APlayerController>(GetController());
 auto Sub=ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
 auto Press=[&](FKey K){
  for(const auto& Mapping:Keys->GetMappings())if(Mapping.Key==K)
   Sub->InjectInputForAction(Mapping.Action,FInputActionValue(true),{},{});
 };
 if(Step<8||Step==10||Step==11)Press(EKeys::W);
 if(Step==10)Press(EKeys::LeftShift);
 if(Step==8&&Elapsed>8.25&&Elapsed<8.35)Press(EKeys::SpaceBar);
 if(Step==1&&Controller)Controller->SetControlRotation(FRotator(-85,0,0));
 if(Step==2&&Controller)Controller->SetControlRotation(FRotator(-12,0,0));
 if(int(Elapsed)==Step)return;
 UE_LOG(LogTemp,Display,TEXT("LAB %d %s %s energy=%.1f first=%d head=%s foot=%s"),Step,*Clip.ToString(),*GetActorLocation().ToString(),Energy,First,*GetMesh()->GetSocketLocation("Head").ToString(),*GetMesh()->GetSocketLocation("LeftFoot").ToString());
 
 if(Step==0||Step==1)Press(EKeys::V);
 if(Step==5)Press(EKeys::LeftControl);
 if(Step==6||Step==7)Press(EKeys::Z);
 if(Step==11)Press(EKeys::E);
 if(Step==12){
  TeleportTo(FVector(128,305,100),FRotator::ZeroRotator);
  Controller->SetControlRotation(FRotator(-10,140,0));
 }
 if(Step==13||Step==15)Press(EKeys::E);
 if(!IsRunningCommandlet() && FParse::Param(FCommandLine::Get(),TEXT("LifeShots"))) FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Lab%d.png"),Step),true,false);
 if(Step==17)UKismetSystemLibrary::QuitGame(this,nullptr,EQuitPreference::Quit,false);
}




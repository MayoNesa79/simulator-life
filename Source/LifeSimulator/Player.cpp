#include "Life.h"
#include "Misc/App.h"
#include "HAL/PlatformMemory.h"
#include "Animation/BlendSpace1D.h"
#include "Animation/AnimMontage.h"
#include "Components/PointLightComponent.h"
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
 Arm->SetupAttachment(RootComponent); Arm->TargetArmLength=310;
 Arm->SetRelativeLocation(FVector(0,0,59)); Arm->SocketOffset.Y=42;
 Arm->bUsePawnControlRotation=true; Arm->bEnableCameraLag=true;
 Arm->CameraLagSpeed=11; Arm->CameraLagMaxDistance=28; Arm->bUseCameraLagSubstepping=true; Arm->ProbeSize=14;
 View=CreateDefaultSubobject<UCameraComponent>("Exterior");
 Fill=CreateDefaultSubobject<UPointLightComponent>("LuzSuave");
 Fill->SetupAttachment(RootComponent); Fill->SetRelativeLocation(FVector(126,-35,66));
 Fill->SetIntensity(345.f);Fill->SetSourceRadius(19.f);Fill->SetAttenuationRadius(220);Fill->SetCastShadows(false);
 Fill->SetLightColor(FLinearColor(1,.87f,.76f));
 View->SetupAttachment(Arm,USpringArmComponent::SocketName); View->FieldOfView=78;
 Eyes=CreateDefaultSubobject<UCameraComponent>("Ojos");
 Eyes->SetupAttachment(RootComponent); Eyes->SetRelativeLocation(FVector(10,0,72));
 Eyes->bUsePawnControlRotation=true; Eyes->bAutoActivate=false;
}
void ALifePlayer::BeginPlay(){
 Super::BeginPlay();
 if(FParse::Param(FCommandLine::Get(),TEXT("LifePerf")))Benchmark=0;
 if(Benchmark>=0||FParse::Param(FCommandLine::Get(),TEXT("LifeTest")))SaveSlot=TEXT("Prueba05");
 GConfig->GetArray(TEXT("Vestuario"),TEXT("Conjunto"),Styles,GGameIni);
 GConfig->GetArray(TEXT("Vestuario"),TEXT("Peinado"),Haircuts,GGameIni);
 if(Styles.Num()<4)Styles={TEXT("Diario"),TEXT("Deporte"),TEXT("Casa"),TEXT("Trabajo")};
 if(Haircuts.Num()<3)Haircuts={TEXT("Coleta"),TEXT("Corto"),TEXT("Trenza")};
 if(UGameplayStatics::DoesSaveGameExist(SaveSlot,0))Profile=Cast<ULifeProfile>(UGameplayStatics::LoadGameFromSlot(SaveSlot,0));
 if(FParse::Param(FCommandLine::Get(),TEXT("LifeTest"))){
  if(Profile){
   UE_LOG(LogTemp,Display,TEXT("RELOAD default=%d name=%d quality=%d"),Profile->Hair==0&&!Profile->Hat&&!Profile->Jacket&&Profile->Top==0,Profile->Name==TEXT("Ana"),Profile->Quality);
  }
  // Deterministic appearance even if the previous circuit was interrupted.
  Profile=NewObject<ULifeProfile>(this);
  if(FParse::Param(FCommandLine::Get(),TEXT("LifeFilm"))){
   FApp::SetFixedDeltaTime(1./24.);
   FApp::SetUseFixedTimeStep(true);
  }
 }
 if(!Profile)Profile=NewObject<ULifeProfile>(this);
 Profile->Top=FMath::Clamp(Profile->Top,0,Styles.Num()-1);
 Profile->Bottom=FMath::Clamp(Profile->Bottom,0,Styles.Num()-1);
 Profile->Shoes=FMath::Clamp(Profile->Shoes,0,Styles.Num()-1);
 Profile->Hair=FMath::Clamp(Profile->Hair,0,Haircuts.Num()-1);
 Profile->Tone=FMath::Clamp(Profile->Tone,0,3);
 Profile->Makeup=FMath::Clamp(Profile->Makeup,0,2);
 Calidad(Profile->Quality);
 FString Base=TEXT("/Game/Eva05/Eva/SkeletalMeshes/Eva");
 GetMesh()->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr,*(Base+TEXT(".Eva"))));
 for(FString N: TArray<FString>{"Idle","Walk","Run","Low","Duck","Seat","Leap","Prone","Crawl","Fall","Land","Vault","Kneel","Perch","Jog","Slow","Back","SideL","SideR","PivotL","PivotR"})
  Clips.Add(FName(*N),LoadObject<UAnimSequence>(nullptr,*(Base+N+TEXT(".Eva")+N)));
 Gait=LoadObject<UBlendSpace1D>(nullptr,TEXT("/Game/Eva05/BS_Paso.BS_Paso"));
 for(FString Action:TArray<FString>{"Kneel","Perch","Land","Vault"}){
  auto Path=FString::Printf(TEXT("/Game/Eva05/AM_%s.AM_%s"),*Action,*Action);
  if(auto Montage=LoadObject<UAnimMontage>(nullptr,*Path))Interactions.Add(FName(*Action),Montage);
 }
 UE_LOG(LogTemp,Display,TEXT("INTERACTIONS montages=%d"),Interactions.Num());
 int Loaded=0;
 for(const auto& Pair:Clips)if(Pair.Value)++Loaded;
 UE_LOG(LogTemp,Display,TEXT("MOTION loaded=%d samples=%d quality=%d"),Loaded,Gait?Gait->GetBlendSamples().Num():0,Profile->Quality);
 ApplyLook();
 auto AnimClass=LoadClass<ULifeAnim>(nullptr,TEXT("/Game/Eva05/ABP_Eva.ABP_Eva_C"));
 GetMesh()->SetAnimInstanceClass(AnimClass?AnimClass:ULifeAnim::StaticClass());
 UE_LOG(LogTemp,Display,TEXT("RIG class=%s bones=%d lod=%d"),*GetNameSafe(AnimClass),GetMesh()->GetNumBones(),GetMesh()->GetNumLODs());
 UE_LOG(LogTemp,Display,TEXT("LAB mesh=%s bounds=%s clips=%d"),*GetNameSafe(GetMesh()->GetSkeletalMeshAsset()),*GetMesh()->Bounds.BoxExtent.ToString(),Clips.Num());
}
void ALifePlayer::Save(){UGameplayStatics::SaveGameToSlot(Profile,SaveSlot,0);}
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
 C->BindAction(Key(EKeys::Tab),T::Started,this,&ALifePlayer::Dress);
 C->BindAction(Key(EKeys::F2),T::Started,this,&ALifePlayer::EditName);
 C->BindAction(Key(EKeys::Left),T::Started,this,&ALifePlayer::Select,-1);
 C->BindAction(Key(EKeys::Right),T::Started,this,&ALifePlayer::Select,1);
 C->BindAction(Key(EKeys::Down),T::Started,this,&ALifePlayer::Select,10);
 C->BindAction(Key(EKeys::Up),T::Started,this,&ALifePlayer::Select,-10);
 for(auto Pair:TMap<FKey,float>{{EKeys::W,0},{EKeys::S,180},{EKeys::A,-90},{EKeys::D,90}})
  C->BindAction(Key(Pair.Key),T::Triggered,this,&ALifePlayer::Move,Pair.Value);
 C->BindAction(Key(EKeys::MouseX,true),T::Triggered,this,&ALifePlayer::LookX);
 C->BindAction(Key(EKeys::MouseY,true),T::Triggered,this,&ALifePlayer::LookY);
 C->BindAction(Key(EKeys::V),T::Started,this,&ALifePlayer::Switch);
 C->BindAction(Key(EKeys::SpaceBar),T::Started,this,&ALifePlayer::Leap);
 C->BindAction(Key(EKeys::E),T::Started,this,&ALifePlayer::Use);
 C->BindAction(Key(EKeys::MouseScrollUp),T::Started,this,&ALifePlayer::Zoom,-32.f);
 C->BindAction(Key(EKeys::MouseScrollDown),T::Started,this,&ALifePlayer::Zoom,32.f);
 C->BindAction(Key(EKeys::C),T::Started,this,&ALifePlayer::Change,EPosture::Low);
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
void ALifePlayer::Zoom(float Delta){
 if(First)return;
 if(Dressing){
  Arm->TargetArmLength=FMath::Clamp(Arm->TargetArmLength+Delta,74.f,435.f);
  Arm->SocketOffset.Y=-65.f*FMath::SmoothStep(115.f,290.f,Arm->TargetArmLength);
 }else ZoomDistance=FMath::Clamp(ZoomDistance+Delta,115.f,495.f);
}
void ALifePlayer::Move(float Angle){
 if(Dressing)return;
 Aligning=false;
 FVector Dir=FRotator(0,GetControlRotation().Yaw+Angle,0).Vector();
 if(Pose==EPosture::Prone){
  const auto Turn=First?GetActorQuat():Dir.Rotation().Quaternion();
  if(GetWorld()->OverlapBlockingTestByChannel(GetActorLocation()+Dir*8,Turn,ECC_Pawn,FCollisionShape::MakeBox(FVector(88,22,14)),FCollisionQueryParams(NAME_None,false,this)))return;
 }
 if(Pose!=EPosture::Seat)AddMovementInput(Dir);
}
void ALifePlayer::LookX(const FInputActionValue& V){AddControllerYawInput(V.Get<float>()*.65);}
void ALifePlayer::LookY(const FInputActionValue& V){AddControllerPitchInput(-V.Get<float>()*.65);}
void ALifePlayer::Switch(){
 if(Dressing)return;
 First=!First; View->SetActive(!First); Eyes->SetActive(First);
 bUseControllerRotationYaw=First&&Pose!=EPosture::Seat;
 GetCharacterMovement()->bOrientRotationToMovement=!First;
 if(First)GetMesh()->HideBoneByName("Head",PBO_None);else GetMesh()->UnHideBoneByName("Head");
}
void ALifePlayer::PauseGame(){if(Dressing){Dress();return;}UGameplayStatics::SetGamePaused(this,!UGameplayStatics::IsGamePaused(this));}
void ALifePlayer::Change(EPosture Next){
 if(Dressing||GetCharacterMovement()->IsFalling())return;
 Aligning=false;
 if(Pose==Next)Next=EPosture::Standing;
 if(Pose==EPosture::Seat&&Next!=EPosture::Standing)return;
 if(Next==EPosture::Seat&&Pose!=EPosture::Standing)return;
 auto C=GetCapsuleComponent();
 float H=Next==EPosture::Low?74:Next==EPosture::Prone?34:94;
 FVector Pos=GetActorLocation()+FVector(0,0,H-C->GetUnscaledCapsuleHalfHeight());
 if(Next==EPosture::Prone){
  // The feet and head extend beyond the movement capsule when lying down.
  FCollisionQueryParams Query(NAME_None,false,this);
  if(GetWorld()->OverlapBlockingTestByChannel(Pos+FVector(0,0,1),GetActorQuat(),ECC_Pawn,FCollisionShape::MakeBox(FVector(89,23,16)),Query))return;
 }
 if(GetWorld()->OverlapBlockingTestByChannel(Pos,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeCapsule(32,H-1),FCollisionQueryParams(NAME_None,false,this)))return;
 float OldZ=GetActorLocation().Z;
 C->SetCapsuleHalfHeight(H,false); SetActorLocation(Pos);
 // Keep both camera anchors in world space when the collision height changes.
 float DeltaZ=OldZ-Pos.Z;
 Eyes->AddLocalOffset(FVector(0,0,DeltaZ));
 Arm->AddLocalOffset(FVector(0,0,DeltaZ));
 if(Pose==EPosture::Seat||Next==EPosture::Seat)Transition=.32f;
 else if(Pose==EPosture::Prone||Next==EPosture::Prone)Transition=.36f;
 Pose=Next; bUseControllerRotationYaw=First&&Pose!=EPosture::Seat;
}
void ALifePlayer::Use(){
 if(Dressing)return;
 if(Aligning){Aligning=false;return;}
 auto Lab=GetWorld()->GetAuthGameMode<ALabMode>();if(!Lab)return;
 if(Pose==EPosture::Seat){Change(EPosture::Standing);return;}
 if(Pose!=EPosture::Standing)return;
 if(FVector::Dist2D(GetActorLocation(),Lab->Seat)<175){
  if(GetCharacterMovement()->IsMovingOnGround()){
   Approach=Lab->Seat+FVector(65,0,96);Aligning=true;AlignTime=0;
  }
 }else if(FVector::Dist2D(GetActorLocation(),Lab->Door->GetActorLocation())<175){
  auto D=Lab->Door;
  if(!D->IsHidden()||FMath::Abs(GetActorLocation().X-D->GetActorLocation().X)>45){
   D->SetActorHiddenInGame(!D->IsHidden());D->SetActorEnableCollision(!D->IsHidden());
  }
 }
}
void ALifePlayer::Leap(){
 if(Dressing)return;
 Aligning=false;
 if(Pose!=EPosture::Standing){Change(EPosture::Standing);return;}
 if(!CanJump())return;
 FHitResult Hit;
 FVector Start=GetActorLocation()-FVector(0,0,40),Dir=GetActorForwardVector();
 FCollisionQueryParams Params(NAME_None,false,this);
 FHitResult Top;
 if(GetWorld()->LineTraceSingleByChannel(Hit,Start,Start+Dir*95,ECC_Visibility,Params)){
  FVector Edge=Hit.ImpactPoint+Dir*12;
  if(GetWorld()->LineTraceSingleByChannel(Top,Edge+FVector(0,0,55),Edge,ECC_Visibility,Params)&&Top.ImpactNormal.Z>.8&&Top.GetActor()==Hit.GetActor()){
   Ledge=Top.ImpactPoint;
   VaultTime=.92f;
   const float Rise=Top.ImpactPoint.Z-GetActorLocation().Z+GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
   const float Gravity=FMath::Abs(GetCharacterMovement()->GetGravityZ());
   const float Up=FMath::Sqrt(2*Gravity*(Rise+24.f));
   LaunchCharacter(Dir*225+FVector(0,0,Up),true,true);
   return;
  }
 }
 LaunchCharacter(FVector(0,0,445),false,true);
}
void ALifePlayer::Tick(float Dt){
 Super::Tick(Dt);
 if(Benchmark>=0)Measure();
 auto M=GetCharacterMovement();
 if(Aligning){
  FVector Delta=Approach-GetActorLocation();Delta.Z=0;AlignTime+=Dt;
  if(Delta.Size()<5){
   M->StopMovementImmediately();SetActorRotation(FRotator::ZeroRotator);
   if(First)Controller->SetControlRotation(FRotator::ZeroRotator);
   Change(EPosture::Seat);Aligning=false;
  }else if(AlignTime>2||M->IsFalling())Aligning=false;
  else AddMovementInput(Delta.GetSafeNormal(),FMath::Clamp(Delta.Size()/35.,.32,1.));
 }
 SeatBlend=FMath::FInterpConstantTo(SeatBlend,Pose==EPosture::Seat?1.f:0.f,Dt,1.62f);
 GetMesh()->SetRelativeLocation(FVector(-60*SeatBlend,0,-GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()+2*SeatBlend));
 float Speed=GetVelocity().Size2D();
 bool Sprint=Fast&&!Slow&&!Tired&&Pose==EPosture::Standing;
 const FVector Intent=GetActorTransform().InverseTransformVectorNoScale(M->GetCurrentAcceleration()).GetSafeNormal2D();
 const bool Strafe=First&&Intent.X<.5&& !Intent.IsNearlyZero();
 M->MaxWalkSpeed=Pose==EPosture::Prone?55:Pose==EPosture::Low?106:Slow?75:Strafe?150:Sprint?560:Jog?320:158;
 Energy=FMath::Clamp(Energy+Dt*(Sprint&&Speed>200?-14:Speed<5?12:5),0.f,100.f);
 if(Energy<=0)Tired=true;else if(Energy>30)Tired=false;
 bool Moving=Speed>5;
 Transition=FMath::Max(0.f,Transition-Dt);
 VaultTime=FMath::Max(0.f,VaultTime-Dt);
 if(InAir&&M->IsMovingOnGround()){Touchdown=.19f;VaultTime=0;}
 InAir=M->IsFalling();
 Touchdown=FMath::Max(0.f,Touchdown-Dt);
 if(InAir)Clip=VaultTime>.2f?"Vault":GetVelocity().Z>0?"Leap":"Fall";
 else if(Transition>0)Clip=SeatBlend>0||Pose==EPosture::Seat?"Perch":"Kneel";
 else if(Pose==EPosture::Seat)Clip="Seat";
 else if(Pose==EPosture::Prone)Clip=Moving?"Crawl":"Prone";
 else if(Pose==EPosture::Low)Clip=Moving?"Duck":"Low";
 else if(Touchdown>0)Clip="Land";
 else Clip=!Moving?"Idle":Speed>415?"Run":Speed>230?"Jog":Slow?"Slow":"Walk";
 const float Facing=GetActorRotation().Yaw;
 const float Turn=FMath::FindDeltaAngleDegrees(LastFacing,Facing)/FMath::Max(.001f,Dt);
 LastFacing=Facing;
 TurnHold=FMath::Max(0.f,TurnHold-Dt);
 if(First&&Clip=="Idle"){
  if(FMath::Abs(Turn)>48.f){TurnHold=.24f;TurnRight=Turn>0;Clip=TurnRight?"PivotR":"PivotL";}
  else if(TurnHold>0)Clip=TurnRight?"PivotR":"PivotL";
 }else TurnHold=0;
 if(First&&(Clip=="Walk"||Clip=="Slow"||Clip=="Jog"||Clip=="Run")){
  const FVector Local=GetActorTransform().InverseTransformVectorNoScale(GetVelocity());
  if(FMath::Abs(Local.Y)>FMath::Abs(Local.X))Clip=Local.Y>0?"SideR":"SideL";
  else if(Local.X<0)Clip="Back";
 }
 Rate=Clip=="Back"?Speed/115:Clip=="SideR"||Clip=="SideL"?Speed/102:Clip=="Run"?Speed/430:Clip=="Jog"?Speed/345:Clip=="Walk"?Speed/154:Clip=="Slow"?Speed/104:Clip=="Crawl"?Speed/75:Clip=="Duck"?Speed/122:1;
 Rate=FMath::Clamp(Rate,.32f,1.55f);
 if(!Dressing&&!First)Arm->TargetArmLength=FMath::FInterpTo(Arm->TargetArmLength,ZoomDistance,Dt,10);
 float Height=Pose==EPosture::Prone?31:Pose==EPosture::Seat?128:Pose==EPosture::Low?135:166;
 float Z=Height-GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
 Eyes->SetRelativeLocation(FMath::VInterpTo(Eyes->GetRelativeLocation(),FVector(Pose==EPosture::Seat?-34:Pose==EPosture::Prone?62:Pose==EPosture::Low?30:26,0,Z),Dt,14));
 Arm->SetRelativeLocation(FMath::VInterpTo(Arm->GetRelativeLocation(),FVector(0,0,Dressing?(Arm->TargetArmLength<120?68:7):(Pose==EPosture::Prone?42:Z-25)),Dt,10));
 auto Lab=GetWorld()->GetAuthGameMode<ALabMode>();
 if(Lab)Prompt=Pose==EPosture::Seat?TEXT("E   Levantarse"):FVector::Dist2D(GetActorLocation(),Lab->Seat)<175?TEXT("E   Sentarse"):FVector::Dist2D(GetActorLocation(),Lab->Door->GetActorLocation())<175?TEXT("E   Abrir / cerrar"):TEXT("");
 if(FParse::Param(FCommandLine::Get(),TEXT("LifeTest")))Test(Dt);
}
void ALifePlayer::Test(float Dt){
 static float Elapsed=0;
 static const bool Film=FParse::Param(FCommandLine::Get(),TEXT("LifeFilm"));
 static TArray<double> Times;
 static double Prior=0;
 const double Stamp=FPlatformTime::Seconds();
 if(Prior>0)Times.Add((Stamp-Prior)*1000.);
 Prior=Stamp;
 if(Film){
  static int N=0;
  if((Elapsed>=.5f&&Elapsed<1.f)||(Elapsed>=2.25f&&Elapsed<8.f)||(Elapsed>=9.95f&&Elapsed<11.f)||(Elapsed>=13.f&&Elapsed<17.f)||(Elapsed>=45.75f&&Elapsed<47.f)||(Elapsed>=56.f&&Elapsed<61.f)){
   FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Film%04d.png"),N++),true,false);
  }
 }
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
 if(Step<8||Step==10||Step==11||(Step>=31&&Step<43)||Step==43||Step==44||Step==47)Press(EKeys::W);
 if(Step<6||Step==10)Controller->SetControlRotation(FRotator(Step==1?-85:-12,0,0));
 if(Step==52)Press(EKeys::A);
 if(Step==53)Press(EKeys::D);
 if(Step==54)Press(EKeys::S);
 if(Step==55)Controller->SetControlRotation(FRotator(-28,120*(Elapsed-Step),0));
 if(Step>=56&&Step<60){
  Press(EKeys::W);
  if(Step==57||Step==58)Press(EKeys::LeftShift);
  Controller->SetControlRotation(FRotator(-7,Step==58?(Elapsed-58)*-57.f:Step>=59?-57.f:0.f,0));
 }
 if((Step==3||Step==32||Step==36||Step==41)&&!Film){
  static double NextContact=0;
  if(Stamp>=NextContact){
   NextContact=Stamp+.05;
   for(FName Foot:{FName("LeftFoot"),FName("RightFoot")}){
    const FVector Ankle=GetMesh()->GetSocketLocation(Foot);
    FHitResult Surface;
    if(GetWorld()->LineTraceSingleByChannel(Surface,Ankle+FVector(0,0,25),Ankle-FVector(0,0,70),ECC_Visibility,FCollisionQueryParams(NAME_None,false,this))){
     UE_LOG(LogTemp,Display,TEXT("CONTACT %d %s gap=%.2f normalZ=%.3f"),Step,*Foot.ToString(),Ankle.Z-Surface.ImpactPoint.Z-9.,Surface.ImpactNormal.Z);
    }
   }
  }
 }
 if(Step==46&&VaultTime>.56f&&VaultTime<.85f){
  const auto Wrist=GetMesh()->GetSocketLocation("LeftHand");
  const auto Other=GetMesh()->GetSocketLocation("RightHand");
  UE_LOG(LogTemp,Display,TEXT("LEDGE t=%.3f leftZ=%.1f rightZ=%.1f leftX=%.1f rightX=%.1f"),.92f-VaultTime,Wrist.Z-Ledge.Z,Other.Z-Ledge.Z,Wrist.X-Ledge.X,Other.X-Ledge.X);
 }
 if(Step==43)Press(EKeys::LeftAlt);
 if(Step==44&&Elapsed-Step<.1)Press(EKeys::T);
 if(Step==45&&Elapsed-Step<.1)Press(EKeys::T);
 if(Step==10)Press(EKeys::LeftShift);
 if(Step==8&&Elapsed>8.25&&Elapsed<8.35)Press(EKeys::SpaceBar);
 if(Step==1&&Controller)Controller->SetControlRotation(FRotator(-85,0,0));
 if(Step==2&&Controller)Controller->SetControlRotation(FRotator(-12,0,0));
 static int Frames=0; static double Start=FPlatformTime::Seconds();
 ++Frames;
 static int LastShot=-1;
 if(Elapsed-Step>(Step==46?.125f:.78f)&&LastShot!=Step){LastShot=Step;if(!IsRunningCommandlet() && FParse::Param(FCommandLine::Get(),TEXT("LifeShots"))) FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Lab%d.png"),Step),true,false);}
 static FName LastClip;
 if(LastClip!=Clip){
  UE_LOG(LogTemp,Display,TEXT("STATE %s"),*Clip.ToString());
  LastClip=Clip;
 }
 if(int(Elapsed)==Step)return;
 double Now=FPlatformTime::Seconds();
 UE_LOG(LogTemp,Display,TEXT("METRIC %d FPS=%.2f look=%d/%d/%d"),Step,Frames/(Now-Start),Profile->Top,Profile->Bottom,Profile->Shoes);
 const auto Mem=FPlatformMemory::GetStats();
 UE_LOG(LogTemp,Display,TEXT("RAM %d workingMiB=%.1f peakMiB=%.1f"),Step,Mem.UsedPhysical/1048576.,Mem.PeakUsedPhysical/1048576.);
 Start=Now;Frames=0;
 UE_LOG(LogTemp,Display,TEXT("LAB %d %s %s energy=%.1f first=%d head=%s foot=%s"),Step,*Clip.ToString(),*GetActorLocation().ToString(),Energy,First,*GetMesh()->GetSocketLocation("Head").ToString(),*GetMesh()->GetSocketLocation("LeftFoot").ToString());

 if(Step==0||Step==1)Press(EKeys::V);
 if(Step==5)Press(EKeys::C);
 if(Step==6||Step==7)Press(EKeys::Z);
 if(Step==9){TeleportTo(FVector(0,1030,96),FRotator::ZeroRotator);GetCharacterMovement()->StopMovementImmediately();}
 if(Step==10){TeleportTo(FVector(1410,0,96),FRotator::ZeroRotator);GetCharacterMovement()->StopMovementImmediately();}
 if(Step==11)Press(EKeys::E);
 if(Step==12){
  TeleportTo(FVector(128,305,100),FRotator::ZeroRotator);
  Controller->SetControlRotation(FRotator(-10,140,0));
 }
 if(Step==13||Step==15)Press(EKeys::E);

 if(Step==17){
  TeleportTo(FVector(0,0,96),FRotator::ZeroRotator);Dress();
 }
 if(Step>=18&&Step<=20)Select(1);
 if(Step==21){Arm->TargetArmLength=86;Arm->SocketOffset.Y=0;Controller->SetControlRotation(FRotator(-2,180,0));}
 if(Step==22){Arm->TargetArmLength=350;Arm->SocketOffset.Y=-65;Controller->SetControlRotation(FRotator(-4,90,0));}
 if(Step==23){Arm->SocketOffset.Y=-65;Select(1);Row=4;Select(1);Row=6;Select(1);Row=7;Select(1);Controller->SetControlRotation(FRotator(-5,165,0));}
 if(Step==24){Row=4;Select(1);Row=6;Select(1);Row=5;Select(1);}
 if(Step==25){
  auto Copy=Cast<ULifeProfile>(UGameplayStatics::LoadGameFromSlot(SaveSlot,0));
  UE_LOG(LogTemp,Display,TEXT("LAB perfil=%d"),Copy&&Copy->Hat&&Copy->Tone==1&&Copy->Hair==2);
  Row=4;Select(1);Select(1);Row=5;Select(1);Row=7;Select(-1);Dress();
  Controller->SetControlRotation(FRotator(-10,0,0));Switch();
 }
 if(Step==26)Change(EPosture::Low);
 if(Step==27)Change(EPosture::Prone);
 if(Step==28){Change(EPosture::Standing);Switch();}
 if(Step==29){TeleportTo(FVector(128,305,96),FRotator::ZeroRotator);Use();Use();
 UE_LOG(LogTemp,Display,TEXT("LAB cancel=%d"),!Aligning&&Pose==EPosture::Standing);}
 if(Step==30){TeleportTo(FVector(300,-440,90),FRotator::ZeroRotator);Controller->SetControlRotation(FRotator(-14,0,0));}
 if(Step==34){TeleportTo(FVector(840,0,267),FRotator(0,180,0));Controller->SetControlRotation(FRotator(-18,180,0));}
 if(Step==38){TeleportTo(FVector(50,-1040,120),FRotator::ZeroRotator);Controller->SetControlRotation(FRotator(-18,0,0));}
 if(Step==42){TeleportTo(FVector(0,1030,96),FRotator::ZeroRotator);Controller->SetControlRotation(FRotator(-12,0,0));}
 if(Step==44){TeleportTo(FVector(590,435,96),FRotator::ZeroRotator);GetCharacterMovement()->StopMovementImmediately();}
 if(Step==45){Arm->SocketOffset.Y=0;Controller->SetControlRotation(FRotator(-12,90,0));Leap();}
 if(Step==47){TeleportTo(FVector(0,0,96),FRotator::ZeroRotator);GetCharacterMovement()->StopMovementImmediately();Dress();Row=4;Select(-1);}
 if(Step==48){Controller->SetControlRotation(FRotator(-3,151,0));Arm->TargetArmLength=86;Arm->SocketOffset.Y=0;}
 if(Step==49){Controller->SetControlRotation(FRotator(-5,24,0));Arm->TargetArmLength=172;}
 if(Step==50){Select(1);Dress();}
 if(Step==51){TeleportTo(FVector(0,-700,96),FRotator::ZeroRotator);Controller->SetControlRotation(FRotator(-64,0,0));Switch();}
 if(Step==54)GetCharacterMovement()->StopMovementImmediately();
 if(Step==55){
  Switch();TeleportTo(FVector(-580,930,96),FRotator::ZeroRotator);
  Controller->SetControlRotation(FRotator(-7,0,0));
  Profile->Hair=3;ApplyLook();ZoomDistance=Arm->TargetArmLength=215;Arm->SocketOffset.Y=21;
 }
 if(Step==60){
  TeleportTo(FVector(128,305,96),FRotator::ZeroRotator);
  ZoomDistance=Arm->TargetArmLength=310;Arm->SocketOffset.Y=42;Use();
 }
 if(Step==61){Switch();Controller->SetControlRotation(FRotator(-70,0,0));}
 if(Step==62){Switch();Use();Controller->SetControlRotation(FRotator(-8,145,0));}
 if(Step==63){
  Change(EPosture::Prone);
  UE_LOG(LogTemp,Display,TEXT("LAB chairClearance=%d"),Pose==EPosture::Standing);
  TeleportTo(FVector(0,0,96),FRotator::ZeroRotator);Change(EPosture::Prone);
  Arm->SocketOffset.Y=0;ZoomDistance=Arm->TargetArmLength=390;Controller->SetControlRotation(FRotator(-17,88,0));}
 if(Step==64){Change(EPosture::Standing);}
 if(Step==65){TeleportTo(FVector(0,0,96),FRotator::ZeroRotator);Dress();Arm->TargetArmLength=80;Arm->SocketOffset.Y=0;Controller->SetControlRotation(FRotator(-2,218,0));}
 if(Step==66){Controller->SetControlRotation(FRotator(-3,100,0));}
 if(Step==67){Row=8;Select(1);Controller->SetControlRotation(FRotator(-2,180,0));}
 if(Step==68){
  auto Copy=Cast<ULifeProfile>(UGameplayStatics::LoadGameFromSlot(SaveSlot,0));
  UE_LOG(LogTemp,Display,TEXT("COSMETIC saved=%d"),Copy&&Copy->Makeup==1&&Copy->Hair==3);
  Select(1);Select(1);Row=4;Select(1);Arm->TargetArmLength=335;Controller->SetControlRotation(FRotator(-4,0,0));
 }
 if(Step==69){ZoomDistance=310;Dress();Press(EKeys::MouseScrollUp);}
 if(Step==70){
  UE_LOG(LogTemp,Display,TEXT("ZOOM distance=%.0f arm=%.0f"),ZoomDistance,Arm->TargetArmLength);
  Zoom(32);Profile->Hair=0;Save();
  Times.Sort();
  if(Times.Num()){
   double Sum=0;for(double Ms:Times)Sum+=Ms;
   auto Quantile=[&](double Q){return Times[FMath::Clamp(FMath::CeilToInt(Q*Times.Num())-1,0,Times.Num()-1)];};
   UE_LOG(LogTemp,Display,TEXT("FRAMETIME n=%d meanFPS=%.3f minFPS=%.3f p50ms=%.3f p95ms=%.3f p99ms=%.3f maxms=%.3f"),Times.Num(),1000.*Times.Num()/Sum,1000./Times.Last(),Quantile(.5),Quantile(.95),Quantile(.99),Times.Last());
  }
  UKismetSystemLibrary::QuitGame(this,nullptr,EQuitPreference::Quit,false);
 }
}

// Standalone profiling pass. Each mode runs for three seconds after warm-up.
void ALifePlayer::Measure(){
 static int Mode=-1,Frames=0;
 static double ChangeAt=0,Start=0;
 const double Now=FPlatformTime::Seconds();
 if(Mode!=Benchmark){
  Mode=Benchmark;Frames=0;ChangeAt=Now;
  int32 Width=0,Height=0;
  CastChecked<APlayerController>(GetController())->GetViewportSize(Width,Height);
  UE_LOG(LogTemp,Display,TEXT("VIEWPORT %dx%d"),Width,Height);
  if(Mode==0){
   GEngine->SetMaxFPS(0);
   Controller->SetControlRotation(FRotator(-5,180,0));
  }
  if(Mode==8){UKismetSystemLibrary::QuitGame(this,nullptr,EQuitPreference::Quit,false);return;}
  GetMesh()->SetCastShadow(Mode!=3);
  GetMesh()->bPauseAnims=Mode==4;
  GetMesh()->SetVisibility(Mode!=6);
  Profile->Jacket=Mode==5;
  ApplyLook();
  if(Mode==1){
   const auto Slots=GetMesh()->GetMaterialSlotNames();
   for(int32 i=0;i<Slots.Num();i++)if(Slots[i].ToString().StartsWith("Hair"))GetMesh()->ShowMaterialSection(i,i,false,0);
  }
  if(Mode==7){
   auto Plain=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
   for(int32 i=0;i<GetMesh()->GetNumMaterials();i++)GetMesh()->SetMaterial(i,Plain);
  }
 }
 if(Now-ChangeAt<1||Mode>=8)return;
 if(!Frames)Start=Now;
 Frames++;
 if(Now-Start>=3){
  UE_LOG(LogTemp,Display,TEXT("BENCH %d fps=%.2f frames=%d"),Mode,(Frames-1)/(Now-Start),Frames);
  ++Benchmark;
 }
}

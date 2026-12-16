#include "Life.h"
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
 Fill->SetIntensity(520.f);Fill->SetAttenuationRadius(220);Fill->SetCastShadows(false);
 Fill->SetLightColor(FLinearColor(1,.87f,.76f));
 View->SetupAttachment(Arm,USpringArmComponent::SocketName); View->FieldOfView=78;
 Eyes=CreateDefaultSubobject<UCameraComponent>("Ojos");
 Eyes->SetupAttachment(RootComponent); Eyes->SetRelativeLocation(FVector(10,0,72));
 Eyes->bUsePawnControlRotation=true; Eyes->bAutoActivate=false;
}
void ALifePlayer::BeginPlay(){
 Super::BeginPlay();
 if(FParse::Param(FCommandLine::Get(),TEXT("LifePerf")))Benchmark=0;
 if(Benchmark>=0||FParse::Param(FCommandLine::Get(),TEXT("LifeTest")))SaveSlot=TEXT("Prueba03");
 GConfig->GetArray(TEXT("Vestuario"),TEXT("Conjunto"),Styles,GGameIni);
 GConfig->GetArray(TEXT("Vestuario"),TEXT("Peinado"),Haircuts,GGameIni);
 if(Styles.Num()<4)Styles={TEXT("Diario"),TEXT("Deporte"),TEXT("Casa"),TEXT("Trabajo")};
 if(Haircuts.Num()<3)Haircuts={TEXT("Coleta"),TEXT("Corto"),TEXT("Trenza")};
 if(UGameplayStatics::DoesSaveGameExist(SaveSlot,0))Profile=Cast<ULifeProfile>(UGameplayStatics::LoadGameFromSlot(SaveSlot,0));
 if(!Profile)Profile=NewObject<ULifeProfile>(this);
 Profile->Top=FMath::Clamp(Profile->Top,0,Styles.Num()-1);
 Profile->Bottom=FMath::Clamp(Profile->Bottom,0,Styles.Num()-1);
 Profile->Shoes=FMath::Clamp(Profile->Shoes,0,Styles.Num()-1);
 Profile->Hair=FMath::Clamp(Profile->Hair,0,Haircuts.Num()-1);
 Profile->Tone=FMath::Clamp(Profile->Tone,0,3);
 Calidad(Profile->Quality);
 FString Base=TEXT("/Game/Eva03/Eva/SkeletalMeshes/Eva");
 GetMesh()->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr,*(Base+TEXT(".Eva"))));
 for(FString N: TArray<FString>{"Idle","Walk","Run","Low","Duck","Seat","Leap","Prone","Crawl","Fall","Land","Vault","Kneel","Perch","Jog","Slow"})
  Clips.Add(FName(*N),LoadObject<UAnimSequence>(nullptr,*(Base+N+TEXT(".Eva")+N)));
 ApplyLook();
 auto AnimClass=LoadClass<ULifeAnim>(nullptr,TEXT("/Game/Eva03/ABP_Eva.ABP_Eva_C"));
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
 if(Dressing)return;
 Aligning=false;
 if(Pose!=EPosture::Seat)AddMovementInput(FRotator(0,GetControlRotation().Yaw+Angle,0).Vector());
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
 if(GetWorld()->OverlapBlockingTestByChannel(Pos,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeCapsule(32,H-1),FCollisionQueryParams(NAME_None,false,this)))return;
 float OldZ=GetActorLocation().Z;
 C->SetCapsuleHalfHeight(H,false); SetActorLocation(Pos);
 // Keep both camera anchors in world space when the collision height changes.
 float DeltaZ=OldZ-Pos.Z;
 Eyes->AddLocalOffset(FVector(0,0,DeltaZ));
 Arm->AddLocalOffset(FVector(0,0,DeltaZ));
 if(Pose==EPosture::Seat||Next==EPosture::Seat)Transition=.25f;
 else if(Pose==EPosture::Prone||Next==EPosture::Prone)Transition=.28f;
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
   LaunchCharacter(Dir*225+FVector(0,0,455),true,true);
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
 M->MaxWalkSpeed=Pose==EPosture::Prone?55:Pose==EPosture::Low?106:Slow?75:Sprint?560:Jog?320:158;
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
 Rate=Clip=="Run"?Speed/430:Clip=="Jog"?Speed/345:Clip=="Walk"?Speed/154:Clip=="Slow"?Speed/104:Clip=="Crawl"?Speed/75:Clip=="Duck"?Speed/122:1;
 Rate=FMath::Clamp(Rate,.32f,1.55f);
 float Height=Pose==EPosture::Prone?31:Pose==EPosture::Seat?123:Pose==EPosture::Low?129:160;
 float Z=Height-GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
 Eyes->SetRelativeLocation(FMath::VInterpTo(Eyes->GetRelativeLocation(),FVector(Pose==EPosture::Seat?-34:Pose==EPosture::Prone?62:Pose==EPosture::Low?30:26,0,Z),Dt,14));
 Arm->SetRelativeLocation(FMath::VInterpTo(Arm->GetRelativeLocation(),FVector(0,0,Dressing?(Arm->TargetArmLength<120?62:4):(Pose==EPosture::Prone?42:Z-25)),Dt,10));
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
 if(Step<8||Step==10||Step==11||(Step>=31&&Step<43)||Step==43||Step==44||Step==47)Press(EKeys::W);
 if(Step<6||Step==10)Controller->SetControlRotation(FRotator(Step==1?-85:-12,0,0));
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
 if(Elapsed-Step>.78f&&LastShot!=Step){LastShot=Step;if(!IsRunningCommandlet() && FParse::Param(FCommandLine::Get(),TEXT("LifeShots"))) FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Lab%d.png"),Step),true,false);}
 static FName LastClip;
 if(LastClip!=Clip){
  UE_LOG(LogTemp,Display,TEXT("STATE %s"),*Clip.ToString());
  LastClip=Clip;
 }
 if(int(Elapsed)==Step)return;
 double Now=FPlatformTime::Seconds();
 UE_LOG(LogTemp,Display,TEXT("METRIC %d FPS=%.2f look=%d/%d/%d"),Step,Frames/(Now-Start),Profile->Top,Profile->Bottom,Profile->Shoes);
 Start=Now;Frames=0;
 UE_LOG(LogTemp,Display,TEXT("LAB %d %s %s energy=%.1f first=%d head=%s foot=%s"),Step,*Clip.ToString(),*GetActorLocation().ToString(),Energy,First,*GetMesh()->GetSocketLocation("Head").ToString(),*GetMesh()->GetSocketLocation("LeftFoot").ToString());

 if(Step==0||Step==1)Press(EKeys::V);
 if(Step==5)Press(EKeys::LeftControl);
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
 if(Step==45){Controller->SetControlRotation(FRotator(-12,90,0));Leap();}
 if(Step==47){TeleportTo(FVector(0,0,96),FRotator::ZeroRotator);GetCharacterMovement()->StopMovementImmediately();Dress();Row=4;Select(-1);}
 if(Step==48){Controller->SetControlRotation(FRotator(-3,151,0));Arm->TargetArmLength=86;Arm->SocketOffset.Y=0;}
 if(Step==49){Controller->SetControlRotation(FRotator(-5,24,0));Arm->TargetArmLength=172;}
 if(Step==50){Select(1);Dress();}
 if(Step==51)UKismetSystemLibrary::QuitGame(this,nullptr,EQuitPreference::Quit,false);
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

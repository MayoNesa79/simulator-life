#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/SaveGame.h"
#include "Animation/AnimInstance.h"
#include "InputActionValue.h"
#include "Life.generated.h"

UCLASS()
class ULifeProfile : public USaveGame {
 GENERATED_BODY()
public:
 UPROPERTY(SaveGame) FString Name=TEXT("Ana");
 UPROPERTY(SaveGame) int32 Quality=2;
 UPROPERTY(SaveGame) int32 Top=0;
 UPROPERTY(SaveGame) int32 Bottom=0;
 UPROPERTY(SaveGame) int32 Shoes=0;
 UPROPERTY(SaveGame) int32 Hair=0;
 UPROPERTY(SaveGame) bool Hat=false;
 UPROPERTY(SaveGame) bool Jacket=false;
 UPROPERTY(SaveGame) int32 Tone=0;
 UPROPERTY(SaveGame) int32 Makeup=0;
};
UCLASS()
class ULifeAnim : public UAnimInstance {
 GENERATED_BODY()
 FAnimInstanceProxy* CreateAnimInstanceProxy() override;
public:
 UFUNCTION(BlueprintCallable,Category="Life")
 static bool ConfigureGait(class UBlendSpace1D* Space,const TArray<UAnimSequence*>& Sequences);
};
UCLASS()
class ALabMode : public AGameModeBase {
 GENERATED_BODY()
public:
 ALabMode();
 void InitGame(const FString&,const FString&,FString&) override;
 UPROPERTY() TObjectPtr<AActor> Door;
 FVector Seat;
};
UCLASS()
class ALifeHUD : public AHUD {
 GENERATED_BODY()
 void DrawHUD() override;
};
UENUM(BlueprintType)
enum class EPosture:uint8 { Standing, Low, Prone, Seat };
UCLASS()
class ALifePlayer : public ACharacter {
 GENERATED_BODY()
public:
 ALifePlayer();
 void BeginPlay() override;
 void Tick(float) override;
 void SetupPlayerInputComponent(UInputComponent*) override;
 UFUNCTION(Exec) void Nombre(const FString& Nuevo);
 UFUNCTION(Exec) void Calidad(int32 Nivel);
 UPROPERTY(VisibleAnywhere) TObjectPtr<class USpringArmComponent> Arm;
 UPROPERTY(VisibleAnywhere) TObjectPtr<class UCameraComponent> View;
 UPROPERTY(VisibleAnywhere) TObjectPtr<class UCameraComponent> Eyes;
 UPROPERTY() TObjectPtr<class UInputMappingContext> Keys;
 UPROPERTY() TObjectPtr<ULifeProfile> Profile;
 UPROPERTY() TMap<FName,TObjectPtr<UAnimSequence>> Clips;
 UPROPERTY(BlueprintReadOnly) EPosture Pose=EPosture::Standing;
 UPROPERTY(BlueprintReadOnly) float Energy=100;
 UPROPERTY() TObjectPtr<class UBlendSpace1D> Gait;
 UPROPERTY() TMap<FName,TObjectPtr<class UAnimMontage>> Interactions;
 bool TurnRight=false;
 float LastFacing=0,TurnHold=0;
 FName Clip="Idle";
 float Rate=1;
 bool First=false,Fast=false,Slow=false,Tired=false,Jog=false;
 FString Prompt;
 float ZoomDistance=310;
 void Zoom(float Delta);
 void Move(float Angle);
 void LookX(const FInputActionValue&);
 void LookY(const FInputActionValue&);
 void Switch();
 void Change(EPosture);
 void Use();
 void Leap();
 void PauseGame();
 void Save();
 void Test(float);
 int32 Benchmark=-1;
 void Measure();
 bool Dressing=false,RestoreView=false;
 int32 Row=0;
 FRotator OldView;
 void Dress();
 void Select(int32 Delta);
 void ApplyLook();
 void EditName();
 float SeatBlend=0;
 float Transition=0, VaultTime=0, Touchdown=0;
 bool InAir=false;
 FVector Ledge=FVector::ZeroVector;
 UPROPERTY() TObjectPtr<class UPointLightComponent> Fill;
 TArray<FString> Styles,Haircuts;
 FString SaveSlot=TEXT("Perfil");
 FVector Approach=FVector::ZeroVector;
 bool Aligning=false;
 float AlignTime=0;
};

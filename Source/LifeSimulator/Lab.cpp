#include "Life.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"

ALabMode::ALabMode(){
 DefaultPawnClass=ALifePlayer::StaticClass(); HUDClass=ALifeHUD::StaticClass();
}
void ALabMode::InitGame(const FString& Map,const FString& Options,FString& Error){
 Super::InitGame(Map,Options,Error);
 auto W=GetWorld();
 W->SpawnActor<APlayerStart>(FVector(0,0,105),FRotator::ZeroRotator);
 auto Cube=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
 auto Block=[&](double X,double Y,double Z,double L,double B,double H,FLinearColor Color,float Pitch=0.f){
  auto A=W->SpawnActor<AStaticMeshActor>(FVector(X,Y,Z+H/2),FRotator(Pitch,0,0));
  auto C=A->GetStaticMeshComponent();
  C->SetMobility(EComponentMobility::Movable);
  C->SetStaticMesh(Cube); C->SetWorldScale3D(FVector(L,B,H)/100);
  C->SetCollisionProfileName("BlockAll");
  auto M=C->CreateDynamicMaterialInstance(0,LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")));
  if(M)M->SetVectorParameterValue("Color",Color);
  return A;
 };
 FLinearColor Stone(.23f,.26f,.29f),Blue(.04f,.21f,.25f),Clay(.68f,.23f,.09f),Wood(.42f,.22f,.09f);
 Block(600,0,-40,3400,3000,40,Stone);
 for(int S:{-1,1}){
  Block(600,1500*S,0,3400,30,320,Blue);
  Block(600+1700*S,0,0,30,3000,320,Blue);
  Block(850,750*S,.1f,2550,5,.3f,Clay);
 }
 for(int i=0;i<10;i++) Block(430+35*i,0,0,35,270,17*(i+1),i%2?Stone:Blue);
 Block(940,0,0,355,270,170,Stone);
 Block(600,-440,68,700,280,25,Blue,14);
 Block(1090,-440,0,310,280,165,Stone);
 for(int i=0;i<3;i++)Block(360+i*340,435,0,95,245,36+24*i,Clay);
 for(int i=0;i<14;i++)Block(120+i*100,-1040,0,100,350,4+(i*17)%24,Stone);
 for(int S:{-1,1})Block(1520,310*S,0,28,480,300,Stone);
 Block(1520,0,225,28,140,75,Stone);
 Door=Block(1520,0,0,14,138,224,Wood);
 Seat=FVector(20,305,0);
 Block(20,305,41,50,52,5,Wood);
 Block(-5,305,46,6,52,49,Wood);
 for(int X:{0,40})for(int Y:{285,325})Block(X,Y,0,5,5,41,Blue);
 auto Sun=W->SpawnActor<ADirectionalLight>(FVector(0,0,750),FRotator(-46,35,0));
 auto D=CastChecked<UDirectionalLightComponent>(Sun->GetLightComponent());
 D->SetMobility(EComponentMobility::Movable); D->SetForwardShadingPriority(1); D->SetIntensity(3); D->SetAtmosphereSunLight(true);
 W->SpawnActor<ASkyAtmosphere>();
 auto Fill=W->SpawnActor<ADirectionalLight>(FVector(0,0,600),FRotator(-38,-145,0));
 auto F=CastChecked<UDirectionalLightComponent>(Fill->GetLightComponent());
 F->SetMobility(EComponentMobility::Movable); F->SetIntensity(1.1f); F->SetCastShadows(false);
 auto Sky=W->SpawnActor<ASkyLight>()->GetLightComponent();
 Sky->SetMobility(EComponentMobility::Movable); Sky->SetIntensity(1.3f); Sky->RecaptureSky();
}
void ALifeHUD::DrawHUD(){
 Super::DrawHUD();
 auto P=Cast<ALifePlayer>(GetOwningPawn()); if(!P||!P->Profile)return;
 DrawRect(FLinearColor(.01f,.025f,.04f,.86f),28,30,265,85);
 DrawText(P->Profile->Name+TEXT("    /    ")+ (P->First?TEXT("Primera persona"):TEXT("Tercera persona")),FLinearColor::White,44,41,nullptr,1.25f);
 DrawText(TEXT("RESISTENCIA"),FLinearColor::White,44,72);
 DrawRect(FLinearColor(.2f,.25f,.28f),44,94,230,6);
 DrawRect(FLinearColor(.1f,.82f,.66f),44,94,2.3f*P->Energy,6);
 if(P->Dressing){
  auto Data=P->Profile;
  const auto& Names=P->Styles;
  const auto& Hair=P->Haircuts;
  TArray<FString> Colors={TEXT("Castaño"),TEXT("Negro"),TEXT("Cobrizo"),TEXT("Rubio")};
  TArray<FString> Rows={TEXT("Conjunto    ")+(Data->Top==Data->Bottom&&Data->Top==Data->Shoes?Names[Data->Top]:FString(TEXT("Mixto"))),TEXT("Superior    ")+Names[Data->Top],TEXT("Inferior    ")+Names[Data->Bottom],TEXT("Calzado    ")+Names[Data->Shoes],TEXT("Cabello    ")+Hair[Data->Hair],Data->Hat?TEXT("Accesorio    Sombrero"):TEXT("Accesorio    Ninguno"),Data->Jacket?TEXT("Chaqueta    Sí"):TEXT("Chaqueta    No"),TEXT("Tono    ")+Colors[Data->Tone]};
  Rows.Add(FString(TEXT("Maquillaje    "))+(Data->Makeup==1?TEXT("Coral"):Data->Makeup==2?TEXT("Ciruela"):TEXT("Natural")));
  DrawRect(FLinearColor(.01f,.025f,.04f,.92f),28,125,265,395);
  DrawText(TEXT("VESTUARIO"),FLinearColor::White,45,140,nullptr,1.5f);
  for(int32 i=0;i<Rows.Num();++i){
   if(i==P->Row)DrawRect(FLinearColor(.02f,.33f,.32f),34,172+i*31,253,29);
   DrawText(Rows[i],FLinearColor::White,46,176+i*31,nullptr,1.2f);
  }
  DrawText(TEXT("Flechas   Elegir     F2   Nombre"),FLinearColor::White,45,462);
  DrawText(TEXT("Tab   Volver al juego"),FLinearColor::White,45,486);
  return;
 }
 DrawText(P->Prompt,FLinearColor::White,40,130,nullptr,1.5f);
 if(UGameplayStatics::IsGamePaused(this)){
  DrawRect(FLinearColor(0,.02f,.04f,.92f),25,160,490,155);
  DrawText(TEXT("PAUSA"),FLinearColor::White,45,175,nullptr,2);
  DrawText(TEXT("Esc   Continuar       F10   Salir"),FLinearColor::White,45,222,nullptr,1.4f);
  DrawText(TEXT("V   Cámara      T   Trote      E   Interacción"),FLinearColor::White,45,260,nullptr,1.25f);
 }
}

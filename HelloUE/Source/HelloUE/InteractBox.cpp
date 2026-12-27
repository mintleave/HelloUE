#include "InteractBox.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Pawn.h"
#include "HelloGameState.h"
#include "HelloPlayerState.h"
#include "InteractComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "PickupDataAsset.h"
#include "PickupTableRow.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

AInteractBox::AInteractBox()
{
	// 平时不 Tick；只有"缩放着消失"那 0.25 秒才需要
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	// W11 D4：换成带"Color"参数的材质，才能按 TintColor 上色
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (ShapeMaterial.Succeeded())
	{
		Mesh->SetMaterial(0, ShapeMaterial.Object);
	}

	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetCollisionObjectType(ECC_WorldDynamic);

	// 关键一行：只对"交互通道"响应阻断。
	// 别的物体就算挡在中间，这条射线也穿过它们，只看可交互物。
	Mesh->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);

	Mesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));

	// 能力组件：不占位置，只提供"能被交互"这件事
	InteractComp = CreateDefaultSubobject<UInteractComponent>(TEXT("InteractComponent"));
}

void AInteractBox::BeginPlay()
{
	Super::BeginPlay();

	// 数据驱动：PickupData（资产）→ PickupRow（数据表行）→ 手填 Label，逐级回退
	const FString ResolvedName = ResolveDisplayName();

	if (InteractComp)
	{
		InteractComp->Label = ResolvedName;
	}

	// W11 D4：按 TintColor 上色（材质参数 "Color"）
	const FLinearColor Tint = ResolveTintColor();
	if (Mesh)
	{
		Mesh->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Tint.R, Tint.G, Tint.B));
	}

	if (HasPickupSource())
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Pickup] %s 就绪：「%s」分数 %d（来源：%s）"),
			*GetName(), *ResolvedName, ResolveScore(),
			PickupData ? TEXT("DataAsset") : TEXT("DataTable"));
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Pickup] %s 没有指定 PickupData / PickupRow，先用手填的 Label「%s」"),
			*GetName(), *Label);
	}

	// 订阅组件的广播：交互发生 → HandleInteracted → 给玩家加分
	if (InteractComp)
	{
		// 消失这件事由 Actor 自己做（因为要做缩放动画），组件就别管了
		InteractComp->bConsumeOnInteract = false;
		InteractComp->OnInteracted.AddDynamic(this, &AInteractBox::HandleInteracted);
		// 把"比赛结束就不能交互"这条游戏规则**注入**给插件组件。
		// 插件本身不认识 AHelloGameState —— 这就是可复用组件的解耦方式。
		InteractComp->CanInteractFn = [this](const AActor* /*InInstigator*/)
		{
			return AHelloGameState::IsInteractionAllowed(this);
		};
	}
}

bool AInteractBox::HasPickupSource() const
{
	return PickupData != nullptr || !PickupRow.IsNull();
}

FString AInteractBox::ResolveDisplayName() const
{
	if (PickupData)
	{
		return PickupData->DisplayName.ToString();
	}

	if (!PickupRow.IsNull())
	{
		if (const FHelloPickupRow* Row = PickupRow.GetRow<FHelloPickupRow>(TEXT("ResolveDisplayName")))
		{
			return Row->DisplayName.ToString();
		}
	}

	return Label;
}

int32 AInteractBox::ResolveScore() const
{
	if (PickupData)
	{
		return PickupData->Score;
	}

	if (!PickupRow.IsNull())
	{
		if (const FHelloPickupRow* Row = PickupRow.GetRow<FHelloPickupRow>(TEXT("ResolveScore")))
		{
			return Row->Score;
		}
	}

	return 0;
}

FLinearColor AInteractBox::ResolveTintColor() const
{
	if (PickupData)
	{
		return PickupData->TintColor;
	}

	if (!PickupRow.IsNull())
	{
		if (const FHelloPickupRow* Row = PickupRow.GetRow<FHelloPickupRow>(TEXT("ResolveTintColor")))
		{
			return Row->TintColor;
		}
	}

	return FLinearColor::White;
}

void AInteractBox::HandleInteracted(AActor* InInstigator)
{
	if (!HasPickupSource())
	{
		return;
	}

	// 谁按的键，就给谁加分：Instigator → Pawn → PlayerState
	APawn* Pawn = Cast<APawn>(InInstigator);
	AHelloPlayerState* PS = Pawn ? Pawn->GetPlayerState<AHelloPlayerState>() : nullptr;

	if (PS == nullptr)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Pickup] %s 的交互者没有 AHelloPlayerState，加不了分"), *GetName());
		return;
	}

	PS->AddCollectedScore(ResolveScore());

	// 通知全局状态：又收集了一个（达标时它会结束比赛）
	if (AHelloGameState* GS = GetWorld() ? GetWorld()->GetGameState<AHelloGameState>() : nullptr)
	{
		GS->NotifyPickupCollected();
	}

	// 音效（没配就不响）
	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
	}

	// 开始缩小动画
	ShrinkStartScale = GetActorScale3D();
	ShrinkElapsed = 0.f;
	bIsShrinking = true;
	SetActorTickEnabled(true);
}

void AInteractBox::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bIsShrinking)
	{
		return;
	}

	ShrinkElapsed += DeltaSeconds;
	const float Duration = FMath::Max(ShrinkDuration, 0.01f);
	const float Alpha = FMath::Clamp(ShrinkElapsed / Duration, 0.f, 1.f);

	// 用 Alpha 做缓动：开头快、结尾慢，比线性更像"被吸走"
	const float Eased = 1.f - FMath::Pow(1.f - Alpha, 3.f);
	SetActorScale3D(FMath::Lerp(ShrinkStartScale, ShrinkStartScale * 0.01f, Eased));

	if (Alpha >= 1.f)
	{
		bIsShrinking = false;
		SetActorTickEnabled(false);      // 动画结束就关 Tick
		SetActorHiddenInGame(true);
		SetActorEnableCollision(false);

		UE_LOG(LogHelloUE, Warning, TEXT("[Pickup] %s 已消失"), *GetName());
	}
}

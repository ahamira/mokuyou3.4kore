#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MyResultWidget.generated.h"

// 表示用データの構造体
USTRUCT(BlueprintType)
struct FResultDisplayData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString MainMessage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 FinalScore;
};

UCLASS()
class MYGAME_API UMyResultWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // BP側でこのイベントを「配置」して、表示ロジックを書く
    UFUNCTION(BlueprintImplementableEvent, Category = "Result")
    void OnShowResult(const FResultDisplayData& Data);

    // C++からこのウィジェットを表示するための補助関数
    void DisplayResult(FString Message, int32 Score);
};
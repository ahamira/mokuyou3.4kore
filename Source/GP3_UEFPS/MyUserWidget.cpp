// Fill out your copyright notice in the Description page of Project Settings.


#include "MyUserWidget.h"

// ResultOverlayWidget.h

UFUNCTION(BlueprintImplementableEvent, Category = "UI")
void UMyResultWidget::DisplayResult(FString Message, int32 Score)
{
    FResultDisplayData Data;
    Data.MainMessage = Message;
    Data.FinalScore = Score;

    // BP側のイベントをキック（実行）する
    OnShowResult(Data);
}
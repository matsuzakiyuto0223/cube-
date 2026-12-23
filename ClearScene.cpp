#include "ClearScene.h"

ClearScene::ClearScene(GameObject* parent)
    : GameObject(parent, "ClearScene")
{
}

void ClearScene::Initialize()
{
    text_.Initialize();
}

void ClearScene::Update()
{
}

void ClearScene::Draw()
{
    const int SCREEN_WIDTH = 1280;
    const int CHAR_WIDTH = 16;

    const char* title = "GAME CLEAR!!";
    const char* message = "CONGRATULATIONS!";

    int titleWidth = static_cast<int>(strlen(title)) * CHAR_WIDTH;
    int messageWidth = static_cast<int>(strlen(message)) * CHAR_WIDTH;

    int titleX = (SCREEN_WIDTH - titleWidth) / 2;
    int messageX = (SCREEN_WIDTH - messageWidth) / 2;

    text_.Draw(titleX, 260, title);
    text_.Draw(messageX, 320, message);
}

void ClearScene::Release()
{
    text_.Release();
}
#include "SceneManager.h"

#include "../TestScene.h"
#include "../ClearScene.h"

#include "Model.h"
#include "Image.h"
#include "Audio.h"

SceneManager::SceneManager(GameObject* parent)
    : GameObject(parent, "SceneManager")
{
}

void SceneManager::Initialize()
{
    currentSceneID_ = SCENE_ID_TEST;
    nextSceneID_ = currentSceneID_;

    Instantiate<TestScene>(this);
}

void SceneManager::Update()
{
    if (currentSceneID_ != nextSceneID_)
    {
        KillAllChildren();

        Audio::Release();
        Model::AllRelease();
        Image::AllRelease();

        switch (nextSceneID_)
        {
        case SCENE_ID_TEST:
            Instantiate<TestScene>(this);
            break;

        case SCENE_ID_CLEAR:
            Instantiate<ClearScene>(this);
            break;
        }

        Audio::Initialize();
        currentSceneID_ = nextSceneID_;
    }
}

void SceneManager::Draw()
{
}

void SceneManager::Release()
{
}

void SceneManager::ChangeScene(SCENE_ID next)
{
    nextSceneID_ = next;
}
#pragma once

#include "global.h"
#include "GameObject.h"

enum SCENE_ID
{
    SCENE_ID_TEST = 0,
    SCENE_ID_CLEAR
};

class SceneManager : public GameObject
{
public:
    SceneManager(GameObject* parent);

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

    void ChangeScene(SCENE_ID next);

private:
    SCENE_ID currentSceneID_;
    SCENE_ID nextSceneID_;
};
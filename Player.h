
#pragma once

#include "Engine/GameObject.h"

class Player : public GameObject
{
public:
    Player(GameObject* parent);

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

    XMFLOAT3 GetPlayerPosition() const;
    float GetRotationY() const;

    void SetMove(float moveX, float moveZ, bool pushed);

private:
    int idleHandle_ = -1;
    int walkingHandle_ = -1;
    int pushHandle_ = -1;

    int currentHandle_ = -1;

    bool isMoving_ = false;
    bool isPushing_ = false;
};

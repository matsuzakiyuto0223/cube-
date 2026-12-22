
#pragma once

#include "Engine/GameObject.h"

class Player;
class Block;

class TestScene : public GameObject
{
public:
    TestScene(GameObject* parent);

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

private:
    int floorHandle_ = -1;
    int wallHandle_ = -1;
    int switchHandle_ = -1;

    Transform floorTransform_;
    Transform wallTransform_;
    Transform switchTransform_;

    Player* player_ = nullptr;
    Block* block_ = nullptr;

    bool isHoldingBlock_ = false;
    bool eKeyPrev_ = false;
    bool isSwitchOn_ = false;

    float moveSpeed_ = 0.05f;

    void MovePlayer(float moveX, float moveZ);
    void CheckSwitch();
};

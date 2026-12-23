
#pragma once

#include "Engine/GameObject.h"

class Player;
class Block;
class Text;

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
    int stepHandle_ = -1;

    Transform floorTransform_;
    Transform wallTransform_;
    Transform stepTransform_;
    Transform switchTransform1_;
    Transform switchTransform2_;

    Player* player_ = nullptr;

    Block* block1_ = nullptr;
    Block* block2_ = nullptr;
    Block* holdingBlock_ = nullptr;

    Text* clearText_ = nullptr;

    bool isHoldingBlock_ = false;
    bool eKeyPrev_ = false;

    bool isSwitchOn1_ = false;
    bool isSwitchOn2_ = false;
    bool isClear_ = false;

    float moveSpeed_ = 0.05f;

    void MovePlayer(float moveX, float moveZ);
    void CheckSwitch();
    void CheckGoal();

    bool IsOnStep(float x, float z);
    bool IsBlockOnStep(Block* block);
};

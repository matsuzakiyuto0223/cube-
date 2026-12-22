
#pragma once

#include "Engine/GameObject.h"

class Block : public GameObject
{
public:
    Block(GameObject* parent);

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

    void SetHolding(bool holding);

private:
    int modelHandle_ = -1;

    bool isHolding_ = false;
};

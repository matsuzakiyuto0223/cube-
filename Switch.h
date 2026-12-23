#pragma once

#include "Engine/GameObject.h"

class Switch : public GameObject
{
public:
    Switch(GameObject* parent);

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

    void SetOn(bool on);
    bool IsOn() const;

private:
    int modelHandle_ = -1;

    bool isOn_ = false;
};

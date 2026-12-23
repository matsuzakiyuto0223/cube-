
#include "Switch.h"

#include "Engine/Model.h"

Switch::Switch(GameObject* parent)
    : GameObject(parent, "Switch")
{
}

void Switch::Initialize()
{
    modelHandle_ = Model::Load("swich.fbx");

    transform_.position_ = { 3.0f, 1.0f, 3.0f };
    transform_.rotate_ = { 0.0f, 0.0f, 0.0f };
    transform_.scale_ = { 1.0f, 1.0f, 1.0f };

    isOn_ = false;
}

void Switch::Update()
{
}

void Switch::Draw()
{
    if (modelHandle_ < 0)
        return;

    Model::SetTransform(modelHandle_, transform_);
    Model::Draw(modelHandle_);
}

void Switch::SetOn(bool on)
{
    isOn_ = on;

    if (isOn_)
    {
        transform_.position_.y = 0.7f;
    }
    else
    {
        transform_.position_.y = 1.0f;
    }
}

bool Switch::IsOn() const
{
    return isOn_;
}

void Switch::Release()
{
    if (modelHandle_ >= 0)
    {
        Model::Release(modelHandle_);
        modelHandle_ = -1;
    }
}

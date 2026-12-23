
#include "Block.h"

#include "Engine/Model.h"

Block::Block(GameObject* parent)
    : GameObject(parent, "Block")
{
}

void Block::Initialize()
{
    modelHandle_ = Model::Load("PlayerCube.fbx");

    transform_.position_ = { 0.0f, 0.75f, 0.0f };
    transform_.rotate_ = { 0.0f, 0.0f, 0.0f };
    transform_.scale_ = { 1.5f, 1.5f, 1.5f };

    isHolding_ = false;
}

void Block::Update()
{
}

void Block::Draw()
{
    // 非表示なら描画しない
    if (!IsVisibled())
        return;

    if (modelHandle_ < 0)
        return;

    Model::SetTransform(modelHandle_, transform_);
    Model::Draw(modelHandle_);
}

void Block::SetHolding(bool holding)
{
    isHolding_ = holding;
}

void Block::Release()
{
    if (modelHandle_ >= 0)
    {
        Model::Release(modelHandle_);
        modelHandle_ = -1;
    }
}


#include "Player.h"

#include "Engine/Model.h"

#include <cmath>

namespace
{
    const float PI = 3.14159265f;
}

Player::Player(GameObject* parent)
    : GameObject(parent, "Player")
{
}

void Player::Initialize()
{
    idleHandle_ = Model::Load("Idle.fbx");
    walkingHandle_ = Model::Load("Walking.fbx");
    pushHandle_ = Model::Load("Push.fbx");

    if (idleHandle_ >= 0)
        Model::SetAnimFrame(idleHandle_, 0, 60, 1.0f);

    if (walkingHandle_ >= 0)
        Model::SetAnimFrame(walkingHandle_, 0, 60, 1.0f);

    if (pushHandle_ >= 0)
        Model::SetAnimFrame(pushHandle_, 0, 60, 1.0f);

    transform_.position_ = { -4.0f, 0.0f, -4.0f };
    transform_.rotate_ = { 0.0f, 0.0f, 0.0f };
    transform_.scale_ = { 1.0f, 1.0f, 1.0f };

    currentHandle_ = idleHandle_;

    isMoving_ = false;
    isPushing_ = false;
}

void Player::Update()
{
    if (isPushing_)
    {
        currentHandle_ = pushHandle_;
    }
    else if (isMoving_)
    {
        currentHandle_ = walkingHandle_;
    }
    else
    {
        currentHandle_ = idleHandle_;
    }
}

void Player::SetMove(float moveX, float moveZ, bool pushed)
{
    isMoving_ = false;
    isPushing_ = false;

    if (moveX == 0.0f && moveZ == 0.0f)
        return;

    transform_.position_.x += moveX;
    transform_.position_.z += moveZ;

    isMoving_ = true;
    isPushing_ = pushed;

    float angle = std::atan2(moveX, moveZ);

    transform_.rotate_.y = angle * 180.0f / PI;
}

XMFLOAT3 Player::GetPlayerPosition() const
{
    return transform_.position_;
}

float Player::GetRotationY() const
{
    return transform_.rotate_.y;
}

void Player::Draw()
{
    // 非表示なら描画しない
    if (!IsVisibled())
        return;

    if (currentHandle_ < 0)
        return;

    Model::SetTransform(currentHandle_, transform_);
    Model::Draw(currentHandle_);
}

void Player::Release()
{
    if (idleHandle_ >= 0)
    {
        Model::Release(idleHandle_);
        idleHandle_ = -1;
    }

    if (walkingHandle_ >= 0)
    {
        Model::Release(walkingHandle_);
        walkingHandle_ = -1;
    }

    if (pushHandle_ >= 0)
    {
        Model::Release(pushHandle_);
        pushHandle_ = -1;
    }

    currentHandle_ = -1;
}

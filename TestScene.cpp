
#include "TestScene.h"

#include "Player.h"
#include "Block.h"

#include "Engine/Model.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"

#include <cmath>

namespace
{
    const float ROOM_LIMIT = 9.0f;
    const float PLAYER_SIZE = 0.5f;
    const float BLOCK_SIZE = 0.75f;
    const float PI = 3.14159265f;

    // 壁との衝突判定
    bool IsWallCollision(float x, float z, float size)
    {
        return
            x < -ROOM_LIMIT + size ||
            x > ROOM_LIMIT - size ||
            z < -ROOM_LIMIT + size ||
            z > ROOM_LIMIT - size;
    }
}

// コンストラクタ
TestScene::TestScene(GameObject* parent)
    : GameObject(parent, "TestScene")
{
}

// 初期化
void TestScene::Initialize()
{
    // モデル読み込み
    floorHandle_ = Model::Load("floor.fbx");
    wallHandle_ = Model::Load("wall.fbx");
    switchHandle_ = Model::Load("swich.fbx");

    // オブジェクト生成
    player_ = Instantiate<Player>(this);
    block_ = Instantiate<Block>(this);

    // 床
    floorTransform_.position_ = { 0, 0, 0 };
    floorTransform_.scale_ = { 2, 1, 2 };

    // 壁
    wallTransform_.position_ = { 0, 1, 10 };
    wallTransform_.scale_ = { 20, 2, 1 };

    // スイッチ
    switchTransform_.position_ = { 3, 1.0f, 3 };
    switchTransform_.scale_ = { 1, 1, 1 };

    // カメラ
    Camera::SetPosition({ 0, 18, -16 });
    Camera::SetTarget({ 0, 0, 0 });

    // 状態初期化
    isHoldingBlock_ = false;
    eKeyPrev_ = false;
    isSwitchOn_ = false;
}

// プレイヤー移動
void TestScene::MovePlayer(float moveX, float moveZ)
{
    if (player_ == nullptr || block_ == nullptr)
        return;

    XMFLOAT3 oldPos = player_->GetPlayerPosition();
    XMFLOAT3 playerPos = oldPos;

    bool pushed = false;

    // X方向
    if (moveX != 0.0f)
    {
        float nextX = playerPos.x + moveX;

        if (!IsWallCollision(nextX, playerPos.z, PLAYER_SIZE))
        {
            XMFLOAT3 blockPos = block_->GetPosition();

            bool hitBlock =
                !isHoldingBlock_ &&
                std::fabs(nextX - blockPos.x) < PLAYER_SIZE + BLOCK_SIZE &&
                std::fabs(playerPos.z - blockPos.z) < PLAYER_SIZE + BLOCK_SIZE;

            if (hitBlock)
            {
                float blockNextX = blockPos.x + moveX;

                if (!IsWallCollision(blockNextX, blockPos.z, BLOCK_SIZE))
                {
                    block_->SetPosition(
                        blockNextX,
                        blockPos.y,
                        blockPos.z
                    );

                    playerPos.x = nextX;
                    pushed = true;
                }
            }
            else
            {
                playerPos.x = nextX;
            }
        }
    }

    // Z方向
    if (moveZ != 0.0f)
    {
        XMFLOAT3 blockPos = block_->GetPosition();

        float nextZ = playerPos.z + moveZ;

        if (!IsWallCollision(playerPos.x, nextZ, PLAYER_SIZE))
        {
            bool hitBlock =
                !isHoldingBlock_ &&
                std::fabs(playerPos.x - blockPos.x) < PLAYER_SIZE + BLOCK_SIZE &&
                std::fabs(nextZ - blockPos.z) < PLAYER_SIZE + BLOCK_SIZE;

            if (hitBlock)
            {
                float blockNextZ = blockPos.z + moveZ;

                if (!IsWallCollision(blockPos.x, blockNextZ, BLOCK_SIZE))
                {
                    block_->SetPosition(
                        blockPos.x,
                        blockPos.y,
                        blockNextZ
                    );

                    playerPos.z = nextZ;
                    pushed = true;
                }
            }
            else
            {
                playerPos.z = nextZ;
            }
        }
    }

    // プレイヤー移動量を反映
    player_->SetMove(
        playerPos.x - oldPos.x,
        playerPos.z - oldPos.z,
        pushed
    );
}

// スイッチ判定
void TestScene::CheckSwitch()
{
    if (block_ == nullptr)
        return;

    if (isSwitchOn_ || isHoldingBlock_)
        return;

    XMFLOAT3 blockPos = block_->GetPosition();

    float distanceX =
        std::fabs(blockPos.x - switchTransform_.position_.x);

    float distanceZ =
        std::fabs(blockPos.z - switchTransform_.position_.z);

    if (distanceX < 1.0f && distanceZ < 1.0f)
    {
        isSwitchOn_ = true;

        // スイッチを少し下げる
        switchTransform_.position_.y = 0.7f;
    }
}

// 更新
void TestScene::Update()
{
    if (player_ == nullptr || block_ == nullptr)
        return;

    // ブロックを持つ・下ろす
    bool eKey = Input::IsKey(DIK_E);

    if (eKey && !eKeyPrev_)
    {
        XMFLOAT3 playerPos = player_->GetPlayerPosition();
        XMFLOAT3 blockPos = block_->GetPosition();

        if (isHoldingBlock_)
        {
            // ブロックを下ろす
            float angle =
                player_->GetRotationY() * PI / 180.0f;

            float dropX =
                playerPos.x + std::sin(angle) * 1.3f;

            float dropZ =
                playerPos.z + std::cos(angle) * 1.3f;

            if (dropX < -ROOM_LIMIT + BLOCK_SIZE)
                dropX = -ROOM_LIMIT + BLOCK_SIZE;

            if (dropX > ROOM_LIMIT - BLOCK_SIZE)
                dropX = ROOM_LIMIT - BLOCK_SIZE;

            if (dropZ < -ROOM_LIMIT + BLOCK_SIZE)
                dropZ = -ROOM_LIMIT + BLOCK_SIZE;

            if (dropZ > ROOM_LIMIT - BLOCK_SIZE)
                dropZ = ROOM_LIMIT - BLOCK_SIZE;

            block_->SetPosition(dropX, 0.75f, dropZ);

            isHoldingBlock_ = false;
            block_->SetHolding(false);
        }
        else
        {
            // ブロックとの距離を確認
            float distanceX =
                std::fabs(playerPos.x - blockPos.x);

            float distanceZ =
                std::fabs(playerPos.z - blockPos.z);

            if (distanceX < 1.5f && distanceZ < 1.5f)
            {
                isHoldingBlock_ = true;
                block_->SetHolding(true);
            }
        }
    }

    eKeyPrev_ = eKey;

    // プレイヤー移動
    float moveX = 0.0f;
    float moveZ = 0.0f;

    if (Input::IsKey(DIK_W))
        moveZ += moveSpeed_;

    if (Input::IsKey(DIK_S))
        moveZ -= moveSpeed_;

    if (Input::IsKey(DIK_A))
        moveX -= moveSpeed_;

    if (Input::IsKey(DIK_D))
        moveX += moveSpeed_;

    MovePlayer(moveX, moveZ);

    // 持っているブロックの位置更新
    if (isHoldingBlock_)
    {
        XMFLOAT3 playerPos = player_->GetPlayerPosition();

        float angle =
            player_->GetRotationY() * PI / 180.0f;

        float holdX =
            playerPos.x + std::sin(angle) * 1.2f;

        float holdZ =
            playerPos.z + std::cos(angle) * 1.2f;

        block_->SetPosition(
            holdX,
            1.5f,
            holdZ
        );
    }

    // スイッチ判定
    CheckSwitch();
}

// 描画
void TestScene::Draw()
{
    // 床
    if (floorHandle_ >= 0)
    {
        Model::SetTransform(floorHandle_, floorTransform_);
        Model::Draw(floorHandle_);
    }

    // 壁
    if (wallHandle_ >= 0)
    {
        Model::SetTransform(wallHandle_, wallTransform_);
        Model::Draw(wallHandle_);
    }

    // スイッチ
    if (switchHandle_ >= 0)
    {
        Model::SetTransform(switchHandle_, switchTransform_);
        Model::Draw(switchHandle_);
    }
}

// 解放
void TestScene::Release()
{
    if (floorHandle_ >= 0)
    {
        Model::Release(floorHandle_);
        floorHandle_ = -1;
    }

    if (wallHandle_ >= 0)
    {
        Model::Release(wallHandle_);
        wallHandle_ = -1;
    }

    if (switchHandle_ >= 0)
    {
        Model::Release(switchHandle_);
        switchHandle_ = -1;
    }
}

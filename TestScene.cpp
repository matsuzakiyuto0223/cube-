
#include "TestScene.h"

#include "Player.h"
#include "Block.h"

#include "Engine/Model.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"
#include "Engine/Text.h"

#include <cmath>

namespace
{
    const float ROOM_LIMIT = 9.0f;
    const float PLAYER_SIZE = 0.5f;
    const float BLOCK_SIZE = 0.75f;

    const float BLOCK_GROUND_Y = 0.75f;
    const float BLOCK_STEP_Y = 2.25f;
    const float BLOCK_HOLD_Y = 2.3f;

    const float PICKUP_DISTANCE = 1.8f;
    const float PI = 3.14159265f;

    const float GOAL_X = 0.0f;
    const float GOAL_Z = 8.0f;
    const float GOAL_DISTANCE = 1.0f;

    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 720;

    bool IsWallCollision(float x, float z, float size)
    {
        return
            x < -ROOM_LIMIT + size ||
            x > ROOM_LIMIT - size ||
            z < -ROOM_LIMIT + size ||
            z > ROOM_LIMIT - size;
    }
}

TestScene::TestScene(GameObject* parent)
    : GameObject(parent, "TestScene")
{
}

void TestScene::Initialize()
{
    floorHandle_ = Model::Load("floor.fbx");
    wallHandle_ = Model::Load("wall.fbx");
    switchHandle_ = Model::Load("swich.fbx");
    stepHandle_ = Model::Load("PlayerCube.fbx");

    player_ = Instantiate<Player>(this);

    block1_ = Instantiate<Block>(this);
    block2_ = Instantiate<Block>(this);

    block1_->SetPosition(-6.0f, BLOCK_GROUND_Y, -5.0f);
    block2_->SetPosition(5.0f, BLOCK_GROUND_Y, -1.0f);

    floorTransform_.position_ = { 0, 0, 0 };
    floorTransform_.scale_ = { 2, 1, 2 };

    wallTransform_.position_ = { 0, 1, 10 };
    wallTransform_.scale_ = { 5, 2, 1 };

    stepTransform_.position_ = { 4.0f, 0.75f, 3.0f };
    stepTransform_.scale_ = { 2.0f, 2.0f, 2.0f };

    switchTransform1_.position_ = { 4.0f, 2.0f, 3.0f };
    switchTransform1_.scale_ = { 1, 1, 1 };

    switchTransform2_.position_ = { -5.0f, 1.0f, 5.0f };
    switchTransform2_.scale_ = { 1, 1, 1 };

    clearText_ = new Text();
    clearText_->Initialize("char.png", 16, 32, 16);

    Camera::SetPosition({ 0, 18, -16 });
    Camera::SetTarget({ 0, 0, 0 });

    holdingBlock_ = nullptr;

    isHoldingBlock_ = false;
    eKeyPrev_ = false;

    isSwitchOn1_ = false;
    isSwitchOn2_ = false;
    isClear_ = false;
}

bool TestScene::IsOnStep(float x, float z)
{
    return
        x >= 2.5f && x <= 5.5f &&
        z >= 1.5f && z <= 4.5f;
}

bool TestScene::IsBlockOnStep(Block* block)
{
    if (block == nullptr)
        return false;

    XMFLOAT3 pos = block->GetPosition();

    return
        IsOnStep(pos.x, pos.z) &&
        std::fabs(pos.y - BLOCK_STEP_Y) < 0.3f;
}

void TestScene::MovePlayer(float moveX, float moveZ)
{
    if (player_ == nullptr)
        return;

    XMFLOAT3 oldPos = player_->GetPlayerPosition();
    XMFLOAT3 playerPos = oldPos;

    Block* blocks[2] = { block1_, block2_ };

    bool pushed = false;

    if (moveX != 0.0f)
    {
        float nextX = playerPos.x + moveX;

        if (!IsWallCollision(nextX, playerPos.z, PLAYER_SIZE))
        {
            bool hitBlock = false;

            if (!isHoldingBlock_)
            {
                for (int i = 0; i < 2; i++)
                {
                    if (blocks[i] == nullptr)
                        continue;

                    XMFLOAT3 blockPos = blocks[i]->GetPosition();

                    if (std::fabs(nextX - blockPos.x) < PLAYER_SIZE + BLOCK_SIZE &&
                        std::fabs(playerPos.z - blockPos.z) < PLAYER_SIZE + BLOCK_SIZE &&
                        std::fabs(blockPos.y - BLOCK_GROUND_Y) < 0.3f)
                    {
                        float nextBlockX = blockPos.x + moveX;

                        if (!IsWallCollision(nextBlockX, blockPos.z, BLOCK_SIZE))
                        {
                            blocks[i]->SetPosition(
                                nextBlockX,
                                blockPos.y,
                                blockPos.z
                            );

                            playerPos.x = nextX;
                            pushed = true;
                        }

                        hitBlock = true;
                        break;
                    }
                }
            }

            if (!hitBlock)
                playerPos.x = nextX;
        }
    }

    if (moveZ != 0.0f)
    {
        float nextZ = playerPos.z + moveZ;

        if (!IsWallCollision(playerPos.x, nextZ, PLAYER_SIZE))
        {
            bool hitBlock = false;

            if (!isHoldingBlock_)
            {
                for (int i = 0; i < 2; i++)
                {
                    if (blocks[i] == nullptr)
                        continue;

                    XMFLOAT3 blockPos = blocks[i]->GetPosition();

                    if (std::fabs(playerPos.x - blockPos.x) < PLAYER_SIZE + BLOCK_SIZE &&
                        std::fabs(nextZ - blockPos.z) < PLAYER_SIZE + BLOCK_SIZE &&
                        std::fabs(blockPos.y - BLOCK_GROUND_Y) < 0.3f)
                    {
                        float nextBlockZ = blockPos.z + moveZ;

                        if (!IsWallCollision(blockPos.x, nextBlockZ, BLOCK_SIZE))
                        {
                            blocks[i]->SetPosition(
                                blockPos.x,
                                blockPos.y,
                                nextBlockZ
                            );

                            playerPos.z = nextZ;
                            pushed = true;
                        }

                        hitBlock = true;
                        break;
                    }
                }
            }

            if (!hitBlock)
                playerPos.z = nextZ;
        }
    }

    player_->SetMove(
        playerPos.x - oldPos.x,
        playerPos.z - oldPos.z,
        pushed
    );
}

void TestScene::CheckSwitch()
{
    Block* blocks[2] = { block1_, block2_ };

    for (int i = 0; i < 2; i++)
    {
        Block* block = blocks[i];

        if (block == nullptr || block == holdingBlock_)
            continue;

        XMFLOAT3 pos = block->GetPosition();

        if (!isSwitchOn1_ && IsBlockOnStep(block))
        {
            if (std::fabs(pos.x - switchTransform1_.position_.x) < 1.0f &&
                std::fabs(pos.z - switchTransform1_.position_.z) < 1.0f)
            {
                isSwitchOn1_ = true;
                switchTransform1_.position_.y = 1.7f;
            }
        }

        if (!isSwitchOn2_ &&
            std::fabs(pos.y - BLOCK_GROUND_Y) < 0.3f)
        {
            if (std::fabs(pos.x - switchTransform2_.position_.x) < 1.0f &&
                std::fabs(pos.z - switchTransform2_.position_.z) < 1.0f)
            {
                isSwitchOn2_ = true;
                switchTransform2_.position_.y = 0.7f;
            }
        }
    }
}

void TestScene::CheckGoal()
{
    if (isClear_)
        return;

    if (!isSwitchOn1_ || !isSwitchOn2_)
        return;

    XMFLOAT3 playerPos = player_->GetPlayerPosition();

    float distanceX = std::fabs(playerPos.x - GOAL_X);
    float distanceZ = std::fabs(playerPos.z - GOAL_Z);

    if (distanceX < GOAL_DISTANCE &&
        distanceZ < GOAL_DISTANCE)
    {
        isClear_ = true;

        // 子オブジェクトも非表示にする
        if (player_ != nullptr)
            player_->Invisible();

        if (block1_ != nullptr)
            block1_->Invisible();

        if (block2_ != nullptr)
            block2_->Invisible();
    }
}

void TestScene::Update()
{
    if (player_ == nullptr || isClear_)
        return;

    bool eKey = Input::IsKey(DIK_E);

    if (eKey && !eKeyPrev_)
    {
        XMFLOAT3 playerPos = player_->GetPlayerPosition();

        if (isHoldingBlock_ && holdingBlock_ != nullptr)
        {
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

            float dropY = BLOCK_GROUND_Y;

            if (IsOnStep(dropX, dropZ))
                dropY = BLOCK_STEP_Y;

            holdingBlock_->SetPosition(dropX, dropY, dropZ);
            holdingBlock_->SetHolding(false);

            holdingBlock_ = nullptr;
            isHoldingBlock_ = false;
        }
        else
        {
            Block* blocks[2] = { block1_, block2_ };

            Block* nearestBlock = nullptr;

            float nearestDistanceSq =
                PICKUP_DISTANCE * PICKUP_DISTANCE;

            for (int i = 0; i < 2; i++)
            {
                if (blocks[i] == nullptr)
                    continue;

                XMFLOAT3 blockPos = blocks[i]->GetPosition();

                float dx = playerPos.x - blockPos.x;
                float dz = playerPos.z - blockPos.z;

                float distanceSq = dx * dx + dz * dz;

                if (distanceSq < nearestDistanceSq)
                {
                    nearestDistanceSq = distanceSq;
                    nearestBlock = blocks[i];
                }
            }

            if (nearestBlock != nullptr)
            {
                holdingBlock_ = nearestBlock;
                holdingBlock_->SetHolding(true);
                isHoldingBlock_ = true;
            }
        }
    }

    eKeyPrev_ = eKey;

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

    if (isHoldingBlock_ && holdingBlock_ != nullptr)
    {
        XMFLOAT3 playerPos = player_->GetPlayerPosition();

        float angle =
            player_->GetRotationY() * PI / 180.0f;

        float holdX =
            playerPos.x + std::sin(angle) * 1.0f;

        float holdZ =
            playerPos.z + std::cos(angle) * 1.0f;

        holdingBlock_->SetPosition(
            holdX,
            BLOCK_HOLD_Y,
            holdZ
        );
    }

    CheckSwitch();
    CheckGoal();
}

void TestScene::Draw()
{
    if (isClear_)
    {
        if (clearText_ != nullptr)
        {
            int textWidth = 10 * 16;

            int x = (SCREEN_WIDTH - textWidth) / 2;
            int y = (SCREEN_HEIGHT - 32) / 2;

            clearText_->Draw(x, y, "GAME CLEAR");
        }

        return;
    }

    if (floorHandle_ >= 0)
    {
        Model::SetTransform(floorHandle_, floorTransform_);
        Model::Draw(floorHandle_);
    }

    if (wallHandle_ >= 0)
    {
        Model::SetTransform(wallHandle_, wallTransform_);
        Model::Draw(wallHandle_);
    }

    if (stepHandle_ >= 0)
    {
        Model::SetTransform(stepHandle_, stepTransform_);
        Model::Draw(stepHandle_);
    }

    if (switchHandle_ >= 0)
    {
        Model::SetTransform(switchHandle_, switchTransform1_);
        Model::Draw(switchHandle_);

        Model::SetTransform(switchHandle_, switchTransform2_);
        Model::Draw(switchHandle_);
    }
}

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

    if (stepHandle_ >= 0)
    {
        Model::Release(stepHandle_);
        stepHandle_ = -1;
    }

    if (clearText_ != nullptr)
    {
        clearText_->Release();
        delete clearText_;
        clearText_ = nullptr;
    }
}

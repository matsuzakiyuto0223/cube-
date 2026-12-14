
#include "TestScene.h"

#include "Engine/Model.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"

#include <cmath>

// マップ設定
namespace
{
    const float ROOM_LIMIT = 9.0f;

    const float PLAYER_SIZE = 0.5f;
    const float BLOCK_SIZE = 0.75f;

    // 壁の内側に入ってしまわないように判定
    bool IsWallCollision(float x, float z, float objectSize)
    {
        if (x < -ROOM_LIMIT + objectSize ||
            x > ROOM_LIMIT - objectSize ||
            z < -ROOM_LIMIT + objectSize ||
            z > ROOM_LIMIT - objectSize)
        {
            return true;
        }

        return false;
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
    blockHandle_ = Model::Load("PlayerCube.fbx");

    // キャラクターのアニメーションモデル
    idleHandle_ = Model::Load("Idle.fbx");
    walkingHandle_ = Model::Load("Walking.fbx");
    pushHandle_ = Model::Load("Push.fbx");

    // アニメーション設定
    if (idleHandle_ >= 0)
        Model::SetAnimFrame(idleHandle_, 0, 60, 1.0f);

    if (walkingHandle_ >= 0)
        Model::SetAnimFrame(walkingHandle_, 0, 60, 1.0f);

    if (pushHandle_ >= 0)
        Model::SetAnimFrame(pushHandle_, 0, 60, 1.0f);

    // 床
    floorTransform_.position_ = { 0, 0, 0 };
    floorTransform_.scale_ = { 2, 1, 2 };

    // プレイヤー
    playerTransform_.position_ = { -4, 0, -4 };
    playerTransform_.scale_ = { 1, 1, 1 };

    // ブロック
    blockTransform_.position_ = { 0, 0.75f, 0 };
    blockTransform_.scale_ = { 1.5f, 1.5f, 1.5f };

    // 壁
    wallTransform_.position_ = { 0, 1, 10 };
    wallTransform_.scale_ = { 20, 2, 1 };

    // カメラ
    Camera::SetPosition({ 0, 10, -22 });
    Camera::SetTarget({ 0, 0, 0 });

    // アニメーション状態
    currentAnimation_ = ANIM_IDLE;

    // ブロックを持っているか
    isHoldingBlock_ = false;

    // Eキー入力状態
    eKeyPrev_ = false;
}

// アニメーション切り替え
void TestScene::ChangeAnimation(ANIMATION_STATE nextAnimation)
{
    if (currentAnimation_ == nextAnimation)
        return;

    // 再生フレームはリセットしない
    currentAnimation_ = nextAnimation;
}

// プレイヤー移動
void TestScene::MovePlayer(float moveX, float moveZ)
{
    bool pushed = false;
    bool moved = false;

    // -------------------------
    // X方向の移動
    // -------------------------
    if (moveX != 0.0f)
    {
        float nextX = playerTransform_.position_.x + moveX;
        float currentZ = playerTransform_.position_.z;

        // プレイヤーが壁にぶつからないか確認
        if (!IsWallCollision(nextX, currentZ, PLAYER_SIZE))
        {
            // ブロックとの衝突判定
            bool hitBlock = false;

            if (!isHoldingBlock_ &&
                std::fabs(nextX - blockTransform_.position_.x)
                < PLAYER_SIZE + BLOCK_SIZE &&
                std::fabs(currentZ - blockTransform_.position_.z)
                < PLAYER_SIZE + BLOCK_SIZE)
            {
                hitBlock = true;
            }

            if (hitBlock)
            {
                float blockNextX =
                    blockTransform_.position_.x + moveX;

                // ブロックが壁にぶつからないか確認
                if (!IsWallCollision(
                    blockNextX,
                    blockTransform_.position_.z,
                    BLOCK_SIZE))
                {
                    // ブロックを押す
                    blockTransform_.position_.x = blockNextX;

                    // プレイヤーも移動
                    playerTransform_.position_.x = nextX;

                    pushed = true;
                    moved = true;
                }
            }
            else
            {
                // 通常移動
                playerTransform_.position_.x = nextX;
                moved = true;
            }
        }
    }

    // -------------------------
    // Z方向の移動
    // -------------------------
    if (moveZ != 0.0f)
    {
        float nextZ = playerTransform_.position_.z + moveZ;
        float currentX = playerTransform_.position_.x;

        // プレイヤーが壁にぶつからないか確認
        if (!IsWallCollision(currentX, nextZ, PLAYER_SIZE))
        {
            // ブロックとの衝突判定
            bool hitBlock = false;

            if (!isHoldingBlock_ &&
                std::fabs(currentX - blockTransform_.position_.x)
                < PLAYER_SIZE + BLOCK_SIZE &&
                std::fabs(nextZ - blockTransform_.position_.z)
                < PLAYER_SIZE + BLOCK_SIZE)
            {
                hitBlock = true;
            }

            if (hitBlock)
            {
                float blockNextZ =
                    blockTransform_.position_.z + moveZ;

                // ブロックが壁にぶつからないか確認
                if (!IsWallCollision(
                    blockTransform_.position_.x,
                    blockNextZ,
                    BLOCK_SIZE))
                {
                    // ブロックを押す
                    blockTransform_.position_.z = blockNextZ;

                    // プレイヤーも移動
                    playerTransform_.position_.z = nextZ;

                    pushed = true;
                    moved = true;
                }
            }
            else
            {
                // 通常移動
                playerTransform_.position_.z = nextZ;
                moved = true;
            }
        }
    }

    // -------------------------
    // アニメーション切り替え
    // -------------------------
    if (pushed)
    {
        ChangeAnimation(ANIM_PUSH);
    }
    else if (moved)
    {
        ChangeAnimation(ANIM_WALK);
    }
    else
    {
        ChangeAnimation(ANIM_IDLE);
    }
}

// 更新
void TestScene::Update()
{
    // -------------------------
    // ブロックを持つ・下ろす
    // -------------------------
    bool eKey = Input::IsKey(DIK_E);

    // Eキーを押した瞬間だけ処理
    if (eKey && !eKeyPrev_)
    {
        if (isHoldingBlock_)
        {
            // ブロックを下ろす
            isHoldingBlock_ = false;

            // プレイヤーの向きをラジアンに変換
            float angle =
                playerTransform_.rotate_.y *
                3.14159265f / 180.0f;

            // プレイヤーの前方にブロックを下ろす
            float dropX =
                playerTransform_.position_.x +
                std::sin(angle) * 1.3f;

            float dropZ =
                playerTransform_.position_.z +
                std::cos(angle) * 1.3f;

            // 壁の外に出ないようにする
            if (dropX < -ROOM_LIMIT + BLOCK_SIZE)
                dropX = -ROOM_LIMIT + BLOCK_SIZE;

            if (dropX > ROOM_LIMIT - BLOCK_SIZE)
                dropX = ROOM_LIMIT - BLOCK_SIZE;

            if (dropZ < -ROOM_LIMIT + BLOCK_SIZE)
                dropZ = -ROOM_LIMIT + BLOCK_SIZE;

            if (dropZ > ROOM_LIMIT - BLOCK_SIZE)
                dropZ = ROOM_LIMIT - BLOCK_SIZE;

            blockTransform_.position_.x = dropX;
            blockTransform_.position_.y = 0.75f;
            blockTransform_.position_.z = dropZ;
        }
        else
        {
            // プレイヤーとブロックの距離
            float distanceX =
                std::fabs(
                    playerTransform_.position_.x -
                    blockTransform_.position_.x
                );

            float distanceZ =
                std::fabs(
                    playerTransform_.position_.z -
                    blockTransform_.position_.z
                );

            // ブロックが近ければ持ち上げる
            if (distanceX < 1.5f && distanceZ < 1.5f)
            {
                isHoldingBlock_ = true;
            }
        }
    }

    // 前回のEキー入力を保存
    eKeyPrev_ = eKey;

    // -------------------------
    // プレイヤー移動
    // -------------------------
    float moveX = 0.0f;
    float moveZ = 0.0f;

    // キー入力
    if (Input::IsKey(DIK_W))
        moveZ += moveSpeed_;

    if (Input::IsKey(DIK_S))
        moveZ -= moveSpeed_;

    if (Input::IsKey(DIK_A))
        moveX -= moveSpeed_;

    if (Input::IsKey(DIK_D))
        moveX += moveSpeed_;

    // 移動方向にキャラクターを向ける
    if (moveX != 0.0f || moveZ != 0.0f)
    {
        float angle = std::atan2(moveX, moveZ);

        playerTransform_.rotate_.y =
            angle * 180.0f / 3.14159265f;
    }

    // 移動処理
    MovePlayer(moveX, moveZ);

    // -------------------------
    // 持っているブロックの位置更新
    // -------------------------
    if (isHoldingBlock_)
    {
        // プレイヤーの真上にブロックを配置
        blockTransform_.position_.x =
            playerTransform_.position_.x;

        blockTransform_.position_.y = 4.8f;

        blockTransform_.position_.z =
            playerTransform_.position_.z;
    }
}

// 描画
void TestScene::Draw()
{
    // -------------------------
    // 床
    // -------------------------
    if (floorHandle_ >= 0)
    {
        Model::SetTransform(floorHandle_, floorTransform_);
        Model::Draw(floorHandle_);
    }

    // -------------------------
    // ブロック
    // -------------------------
    if (blockHandle_ >= 0)
    {
        Model::SetTransform(blockHandle_, blockTransform_);
        Model::Draw(blockHandle_);
    }

    // -------------------------
    // キャラクター
    // -------------------------
    int characterHandle = idleHandle_;

    switch (currentAnimation_)
    {
    case ANIM_IDLE:
        characterHandle = idleHandle_;
        break;

    case ANIM_WALK:
        characterHandle = walkingHandle_;
        break;

    case ANIM_PUSH:
        characterHandle = pushHandle_;
        break;
    }

    if (characterHandle >= 0)
    {
        Model::SetTransform(characterHandle, playerTransform_);
        Model::Draw(characterHandle);
    }
}

// 解放
void TestScene::Release()
{
    if (floorHandle_ >= 0)
        Model::Release(floorHandle_);

    if (wallHandle_ >= 0)
        Model::Release(wallHandle_);

    if (blockHandle_ >= 0)
        Model::Release(blockHandle_);

    if (idleHandle_ >= 0)
        Model::Release(idleHandle_);

    if (walkingHandle_ >= 0)
        Model::Release(walkingHandle_);

    if (pushHandle_ >= 0)
        Model::Release(pushHandle_);
}


#pragma once

#include "Engine/GameObject.h"

class TestScene : public GameObject
{
public:

    // コンストラクタ
    TestScene(GameObject* parent);

    // 初期化・更新・描画・解放
    void Initialize();
    void Update();
    void Draw();
    void Release();

private:

    // アニメーション状態
    enum ANIMATION_STATE
    {
        ANIM_IDLE,
        ANIM_WALK,
        ANIM_PUSH
    };

    // モデルハンドル
    int floorHandle_ = -1;
    int wallHandle_ = -1;
    int blockHandle_ = -1;

    int idleHandle_ = -1;
    int walkingHandle_ = -1;
    int pushHandle_ = -1;

    // Transform
    Transform floorTransform_;
    Transform wallTransform_;
    Transform playerTransform_;
    Transform blockTransform_;

    // 現在のアニメーション
    ANIMATION_STATE currentAnimation_ = ANIM_IDLE;

    // プレイヤー移動速度
    float moveSpeed_ = 0.05f;

    // アニメーション切り替え
    void ChangeAnimation(ANIMATION_STATE nextAnimation);

    // プレイヤー移動
    void MovePlayer(float moveX, float moveZ);
    bool isHoldingBlock_ = false;
    bool eKeyPrev_ = false;
};

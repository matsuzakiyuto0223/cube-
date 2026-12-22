
#include "PlayerCube.h"
#include <vector>
#include <iostream>

using namespace DirectX;

PlayerCube::PlayerCube()
{
    fbxManager_ = nullptr;
    fbxScene_ = nullptr;
    fbxImporter_ = nullptr;

    vertexBuffer_ = nullptr;
    indexBuffer_ = nullptr;

    position_ = XMFLOAT3(0.0f, 0.5f, 0.0f);
}

bool PlayerCube::Initialize()
{
    // FBX SDKマネージャー作成
    fbxManager_ = FbxManager::Create();

    if (!fbxManager_)
        return false;

    // IO設定
    FbxIOSettings* ioSettings =
        FbxIOSettings::Create(fbxManager_, IOSROOT);

    fbxManager_->SetIOSettings(ioSettings);

    // FBXシーン作成
    fbxScene_ = FbxScene::Create(
        fbxManager_,
        "PlayerScene"
    );

    // インポーター作成
    fbxImporter_ = FbxImporter::Create(
        fbxManager_,
        ""
    );

    // FBXファイル読み込み
    if (!fbxImporter_->Initialize(
        "Assets/PlayerCube.fbx",
        -1,
        fbxManager_->GetIOSettings()))
    {
        return false;
    }

    if (!fbxImporter_->Import(fbxScene_))
        return false;

    // FBXデータをDirectX用の形式に変換
    FbxAxisSystem::DirectX.ConvertScene(fbxScene_);

    // モデルの情報を取得
    FbxNode* rootNode = fbxScene_->GetRootNode();

    if (!rootNode)
        return false;

    // 読み込み確認
    int meshCount = 0;

    for (int i = 0; i < rootNode->GetChildCount(); i++)
    {
        FbxNode* node = rootNode->GetChild(i);

        if (node->GetMesh())
        {
            meshCount++;
        }
    }

    if (meshCount == 0)
    {
        return false;
    }

    return true;
}

void PlayerCube::Update()
{
    // プレイヤーの移動処理は後で追加
}

void PlayerCube::Draw()
{
    // DirectX 11の描画処理は次の段階で追加
}

void PlayerCube::Finalize()
{
    if (vertexBuffer_)
    {
        vertexBuffer_->Release();
        vertexBuffer_ = nullptr;
    }

    if (indexBuffer_)
    {
        indexBuffer_->Release();
        indexBuffer_ = nullptr;
    }

    if (fbxImporter_)
    {
        fbxImporter_->Destroy();
        fbxImporter_ = nullptr;
    }

    if (fbxScene_)
    {
        fbxScene_->Destroy();
        fbxScene_ = nullptr;
    }

    if (fbxManager_)
    {
        fbxManager_->Destroy();
        fbxManager_ = nullptr;
    }
}

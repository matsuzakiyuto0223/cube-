
#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include <fbxsdk.h>

class PlayerCube
{
private:
    // FBX SDK
    FbxManager* fbxManager_;
    FbxScene* fbxScene_;
    FbxImporter* fbxImporter_;

    // DirectX 11
    ID3D11Buffer* vertexBuffer_;
    ID3D11Buffer* indexBuffer_;

    // プレイヤー座標
    DirectX::XMFLOAT3 position_;

public:
    PlayerCube();

    bool Initialize();

    void Update();

    void Draw();

    void Finalize();
};


#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using namespace DirectX;

// ウィンドウサイズ
const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;

// DirectX関連
ID3D11Device* g_device = nullptr;
ID3D11DeviceContext* g_context = nullptr;
IDXGISwapChain* g_swapChain = nullptr;
ID3D11RenderTargetView* g_renderTargetView = nullptr;
ID3D11DepthStencilView* g_depthStencilView = nullptr;

// 描画関連
ID3D11VertexShader* g_vertexShader = nullptr;
ID3D11PixelShader* g_pixelShader = nullptr;
ID3D11InputLayout* g_inputLayout = nullptr;
ID3D11Buffer* g_vertexBuffer = nullptr;
ID3D11Buffer* g_indexBuffer = nullptr;
ID3D11Buffer* g_constantBuffer = nullptr;
ID3D11RasterizerState* g_rasterizerState = nullptr;

// 頂点データ
struct Vertex
{
    XMFLOAT3 position;
    XMFLOAT4 color;
};

// シェーダーに渡すデータ
struct ConstantBuffer
{
    XMMATRIX worldViewProjection;
};

// ウィンドウプロシージャ
LRESULT CALLBACK WndProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    if (msg == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// DirectX初期化
bool InitializeDirectX(HWND hwnd)
{
    DXGI_SWAP_CHAIN_DESC swapDesc = {};

    swapDesc.BufferCount = 1;
    swapDesc.BufferDesc.Width = SCREEN_WIDTH;
    swapDesc.BufferDesc.Height = SCREEN_HEIGHT;
    swapDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapDesc.OutputWindow = hwnd;
    swapDesc.SampleDesc.Count = 1;
    swapDesc.Windowed = TRUE;

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        0,
        nullptr,
        0,
        D3D11_SDK_VERSION,
        &swapDesc,
        &g_swapChain,
        &g_device,
        nullptr,
        &g_context
    );

    if (FAILED(hr))
        return false;

    // バックバッファ取得
    ID3D11Texture2D* backBuffer = nullptr;

    hr = g_swapChain->GetBuffer(
        0,
        __uuidof(ID3D11Texture2D),
        (void**)&backBuffer
    );

    if (FAILED(hr))
        return false;

    hr = g_device->CreateRenderTargetView(
        backBuffer,
        nullptr,
        &g_renderTargetView
    );

    backBuffer->Release();

    if (FAILED(hr))
        return false;

    // 深度バッファ作成
    D3D11_TEXTURE2D_DESC depthDesc = {};

    depthDesc.Width = SCREEN_WIDTH;
    depthDesc.Height = SCREEN_HEIGHT;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = 1;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    ID3D11Texture2D* depthBuffer = nullptr;

    hr = g_device->CreateTexture2D(
        &depthDesc,
        nullptr,
        &depthBuffer
    );

    if (FAILED(hr))
        return false;

    hr = g_device->CreateDepthStencilView(
        depthBuffer,
        nullptr,
        &g_depthStencilView
    );

    depthBuffer->Release();

    if (FAILED(hr))
        return false;

    g_context->OMSetRenderTargets(
        1,
        &g_renderTargetView,
        g_depthStencilView
    );

    // ビューポート
    D3D11_VIEWPORT viewport = {};

    viewport.Width = (float)SCREEN_WIDTH;
    viewport.Height = (float)SCREEN_HEIGHT;
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;

    g_context->RSSetViewports(1, &viewport);

    // 裏面カリングを無効化
    D3D11_RASTERIZER_DESC rasterDesc = {};

    rasterDesc.FillMode = D3D11_FILL_SOLID;
    rasterDesc.CullMode = D3D11_CULL_NONE;
    rasterDesc.DepthClipEnable = TRUE;

    hr = g_device->CreateRasterizerState(
        &rasterDesc,
        &g_rasterizerState
    );

    if (FAILED(hr))
        return false;

    g_context->RSSetState(g_rasterizerState);

    return true;
}

// キューブ作成
bool InitializeCube()
{
    // 8個の頂点
    Vertex vertices[] =
    {
        { XMFLOAT3(-1,  1, -1), XMFLOAT4(1, 0, 0, 1) },
        { XMFLOAT3(1,  1, -1), XMFLOAT4(0, 1, 0, 1) },
        { XMFLOAT3(1, -1, -1), XMFLOAT4(0, 0, 1, 1) },
        { XMFLOAT3(-1, -1, -1), XMFLOAT4(1, 1, 0, 1) },

        { XMFLOAT3(-1,  1,  1), XMFLOAT4(1, 0, 1, 1) },
        { XMFLOAT3(1,  1,  1), XMFLOAT4(0, 1, 1, 1) },
        { XMFLOAT3(1, -1,  1), XMFLOAT4(1, 1, 1, 1) },
        { XMFLOAT3(-1, -1,  1), XMFLOAT4(1, 0.5f, 0, 1) }
    };

    // 12個の三角形
    unsigned int indices[] =
    {
        0, 1, 2, 0, 2, 3,
        4, 6, 5, 4, 7, 6,
        4, 5, 1, 4, 1, 0,
        3, 2, 6, 3, 6, 7,
        1, 5, 6, 1, 6, 2,
        4, 0, 3, 4, 3, 7
    };

    // 頂点バッファ
    D3D11_BUFFER_DESC vertexDesc = {};

    vertexDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexDesc.ByteWidth = sizeof(vertices);
    vertexDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vertexData = {};
    vertexData.pSysMem = vertices;

    HRESULT hr = g_device->CreateBuffer(
        &vertexDesc,
        &vertexData,
        &g_vertexBuffer
    );

    if (FAILED(hr))
        return false;

    // インデックスバッファ
    D3D11_BUFFER_DESC indexDesc = {};

    indexDesc.Usage = D3D11_USAGE_DEFAULT;
    indexDesc.ByteWidth = sizeof(indices);
    indexDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA indexData = {};
    indexData.pSysMem = indices;

    hr = g_device->CreateBuffer(
        &indexDesc,
        &indexData,
        &g_indexBuffer
    );

    if (FAILED(hr))
        return false;

    // シェーダー
    const char* shaderCode = R"(
        cbuffer ConstantBuffer : register(b0)
        {
            matrix worldViewProjection;
        };

        struct VS_INPUT
        {
            float3 position : POSITION;
            float4 color : COLOR;
        };

        struct PS_INPUT
        {
            float4 position : SV_POSITION;
            float4 color : COLOR;
        };

        PS_INPUT VS(VS_INPUT input)
        {
            PS_INPUT output;

            output.position = mul(
                float4(input.position, 1.0f),
                worldViewProjection
            );

            output.color = input.color;

            return output;
        }

        float4 PS(PS_INPUT input) : SV_TARGET
        {
            return input.color;
        }
    )";

    ID3DBlob* vertexBlob = nullptr;
    ID3DBlob* pixelBlob = nullptr;
    ID3DBlob* errorBlob = nullptr;

    // 頂点シェーダーコンパイル
    hr = D3DCompile(
        shaderCode,
        strlen(shaderCode),
        nullptr,
        nullptr,
        nullptr,
        "VS",
        "vs_5_0",
        0,
        0,
        &vertexBlob,
        &errorBlob
    );

    if (FAILED(hr))
    {
        if (errorBlob)
        {
            OutputDebugStringA(
                (char*)errorBlob->GetBufferPointer()
            );
            errorBlob->Release();
        }
        return false;
    }

    // ピクセルシェーダーコンパイル
    hr = D3DCompile(
        shaderCode,
        strlen(shaderCode),
        nullptr,
        nullptr,
        nullptr,
        "PS",
        "ps_5_0",
        0,
        0,
        &pixelBlob,
        &errorBlob
    );

    if (FAILED(hr))
    {
        if (errorBlob)
        {
            OutputDebugStringA(
                (char*)errorBlob->GetBufferPointer()
            );
            errorBlob->Release();
        }
        vertexBlob->Release();
        return false;
    }

    // シェーダー作成
    hr = g_device->CreateVertexShader(
        vertexBlob->GetBufferPointer(),
        vertexBlob->GetBufferSize(),
        nullptr,
        &g_vertexShader
    );

    if (FAILED(hr))
    {
        vertexBlob->Release();
        pixelBlob->Release();
        return false;
    }

    hr = g_device->CreatePixelShader(
        pixelBlob->GetBufferPointer(),
        pixelBlob->GetBufferSize(),
        nullptr,
        &g_pixelShader
    );

    if (FAILED(hr))
    {
        vertexBlob->Release();
        pixelBlob->Release();
        return false;
    }

    // 頂点レイアウト
    D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        {
            "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,
            0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0
        },
        {
            "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT,
            0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0
        }
    };

    hr = g_device->CreateInputLayout(
        layout,
        2,
        vertexBlob->GetBufferPointer(),
        vertexBlob->GetBufferSize(),
        &g_inputLayout
    );

    vertexBlob->Release();
    pixelBlob->Release();

    if (FAILED(hr))
        return false;

    // 定数バッファ
    D3D11_BUFFER_DESC constantDesc = {};

    constantDesc.Usage = D3D11_USAGE_DEFAULT;
    constantDesc.ByteWidth = sizeof(ConstantBuffer);
    constantDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

    hr = g_device->CreateBuffer(
        &constantDesc,
        nullptr,
        &g_constantBuffer
    );

    if (FAILED(hr))
        return false;

    return true;
}

// 描画
void Render()
{
    float clearColor[4] =
    {
        0.05f, 0.05f, 0.10f, 1.0f
    };

    g_context->ClearRenderTargetView(
        g_renderTargetView,
        clearColor
    );

    g_context->ClearDepthStencilView(
        g_depthStencilView,
        D3D11_CLEAR_DEPTH,
        1.0f,
        0
    );

    // カメラ設定
    XMMATRIX view = XMMatrixLookAtLH(
        XMVectorSet(0.0f, 3.0f, -6.0f, 1.0f),
        XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f),
        XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f)
    );

    XMMATRIX projection = XMMatrixPerspectiveFovLH(
        XMConvertToRadians(45.0f),
        (float)SCREEN_WIDTH / SCREEN_HEIGHT,
        0.1f,
        100.0f
    );

    // キューブを回転
    static float angle = 0.0f;
    angle += 0.01f;

    XMMATRIX world = XMMatrixRotationY(angle);

    XMMATRIX wvp = world * view * projection;

    ConstantBuffer cb = {};
    cb.worldViewProjection = XMMatrixTranspose(wvp);

    g_context->UpdateSubresource(
        g_constantBuffer,
        0,
        nullptr,
        &cb,
        0,
        0
    );

    // 描画設定
    UINT stride = sizeof(Vertex);
    UINT offset = 0;

    g_context->IASetVertexBuffers(
        0,
        1,
        &g_vertexBuffer,
        &stride,
        &offset
    );

    g_context->IASetIndexBuffer(
        g_indexBuffer,
        DXGI_FORMAT_R32_UINT,
        0
    );

    g_context->IASetInputLayout(g_inputLayout);

    g_context->IASetPrimitiveTopology(
        D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );

    g_context->VSSetShader(
        g_vertexShader,
        nullptr,
        0
    );

    g_context->PSSetShader(
        g_pixelShader,
        nullptr,
        0
    );

    g_context->VSSetConstantBuffers(
        0,
        1,
        &g_constantBuffer
    );

    // キューブ描画
    g_context->DrawIndexed(36, 0, 0);

    // 画面更新
    g_swapChain->Present(1, 0);
}

// 終了処理
void FinalizeDirectX()
{
    if (g_constantBuffer) g_constantBuffer->Release();
    if (g_inputLayout) g_inputLayout->Release();
    if (g_vertexShader) g_vertexShader->Release();
    if (g_pixelShader) g_pixelShader->Release();
    if (g_vertexBuffer) g_vertexBuffer->Release();
    if (g_indexBuffer) g_indexBuffer->Release();
    if (g_rasterizerState) g_rasterizerState->Release();
    if (g_depthStencilView) g_depthStencilView->Release();
    if (g_renderTargetView) g_renderTargetView->Release();
    if (g_swapChain) g_swapChain->Release();
    if (g_context) g_context->Release();
    if (g_device) g_device->Release();
}

// エントリーポイント
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow)
{
    WNDCLASSEX wc = {};

    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "CUBE_SHIFT_WINDOW";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    RegisterClassEx(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        "CUBE_SHIFT_WINDOW",
        "CUBE SHIFT",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hwnd)
        return -1;

    ShowWindow(hwnd, nCmdShow);

    if (!InitializeDirectX(hwnd))
    {
        MessageBox(
            hwnd,
            "DirectX initialization failed.",
            "Error",
            MB_OK
        );

        FinalizeDirectX();
        return -1;
    }

    if (!InitializeCube())
    {
        MessageBox(
            hwnd,
            "Cube initialization failed.",
            "Error",
            MB_OK
        );

        FinalizeDirectX();
        return -1;
    }

    MSG msg = {};

    while (msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            Render();
        }
    }

    FinalizeDirectX();

    return 0;
}

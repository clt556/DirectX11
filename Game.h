#pragma once
class Game
{
public:
	Game();
	~Game();

	void Init(HWND hwnd);
	void Update();
	void Render();

private:
	HWND _hwnd;
	uint32 _width = 0;
	uint32 _height = 0;

	//DX : Command to GPU
	ComPtr<ID3D11Device> _device = nullptr;;
	ComPtr<ID3D11DeviceContext> _deviceContext = nullptr;;
	//accessing dx11 resources through those 2

	ComPtr<IDXGISwapChain> _swapChain = nullptr;
	//swap buff and main window

	ComPtr<ID3D11RenderTargetView> _renderTargetView;
	//buff<->main, tag buff and alert GPU so that can access buff

	D3D11_VIEWPORT _viewport = { 0 };
	//viewport is of just before the rendering
	float _clearColor[4] = { 0.5f,0.5f, 0.5f, 0.5f };


private:
	void CreateDeviceAndSwapChain();
	void CreateRenderTargetView();
	void SetViewport();

	void RenderBegin();
	void RenderEnd();
};


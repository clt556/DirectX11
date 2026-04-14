#include "pch.h"
#include "Game.h"

Game::Game()
{
}

Game::~Game()
{
}

void Game::Init(HWND hwnd)
{
	_hwnd = hwnd;
	_width = GWinSizeX;
	_height = GWinSizeY;

	//TODO
	CreateDeviceAndSwapChain();
	CreateRenderTargetView();
	SetViewport();
}

void Game::Update()
{
}

void Game::Render()
{
	RenderBegin();

	//TODO



	RenderEnd();
}

void Game::CreateDeviceAndSwapChain()
{
	DXGI_SWAP_CHAIN_DESC desc;
	ZeroMemory(&desc, sizeof(desc));
	{
		desc.BufferDesc.Width = _width;
		desc.BufferDesc.Height = _height;
		desc.BufferDesc.RefreshRate.Numerator = 60;
		desc.BufferDesc.RefreshRate.Denominator = 1;
		desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
		desc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.BufferCount = 1;
		desc.OutputWindow = _hwnd;
		desc.Windowed = true;
		desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	}
	// DXGI_SWAP_CHAIN_DESC introduce and initialize

	
	//_device.Get(); //ID3D11Device*
	//_device.GetAddressOf(); //ID3D11Device**
	//how to use ComPtr

	HRESULT hr = ::D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		nullptr,
		0,
		D3D11_SDK_VERSION,
		&desc,
		_swapChain.GetAddressOf(),
		_device.GetAddressOf(),
		nullptr,
		_deviceContext.GetAddressOf()
	);

	CHECK(hr); //crash if failed
}

void Game::CreateRenderTargetView()
{
	HRESULT hr;

	ComPtr<ID3D11Texture2D> backBuffer = nullptr;
	//texture2d file

	hr = _swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)backBuffer.GetAddressOf());
	CHECK(hr);

	_device->CreateRenderTargetView(
		backBuffer.Get(),
		nullptr,
		_renderTargetView.GetAddressOf()
	);
	CHECK(hr);
	//using backBuffer as RenderTargetView
}

void Game::SetViewport()
{
	_viewport.TopLeftX = 0.f;
	_viewport.TopLeftY = 0.f;
	_viewport.Width = static_cast<float>(_width);
	_viewport.Height = static_cast<float>(_height);
	_viewport.MinDepth = 0.f;
	_viewport.MaxDepth = 1.f;
}

void Game::RenderBegin()
{
	//Rendering pipeline, connect all resources I made
	_deviceContext->OMSetRenderTargets(
		1,
		_renderTargetView.GetAddressOf(),
		nullptr
	); //setup renderTargetView

	_deviceContext->ClearRenderTargetView(
		_renderTargetView.Get(),
		_clearColor
	);//clear past contents of renderTargetView

	_deviceContext->RSSetViewports(1, &_viewport);

}

void Game::RenderEnd()
{
	HRESULT hr =_swapChain->Present(1, 0); //present renderTargetView to buff
	CHECK(hr);
}

/*
Device가 도화지(RenderTargetView)와 물감을 만듭니다.

DeviceContext가 도화지를 집어 들고(OMSetRenderTargets),

액자(Viewport)를 맞춘 뒤(RSSetViewports),

열심히 그림을 그려서 화면을 완성합니다.
*/
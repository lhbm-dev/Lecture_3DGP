#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

#include "GPUTarget.hpp"
#include "GPUTexture2D.hpp"

namespace TUK
{
	/**
	 * @struct GPUSwapChainCreateInfo
	 * @brief 스왑 체인의 백 버퍼, 깊이 버퍼 및 디스크립터 관련 생성 정보를 정의합니다.
	 */
	struct GPUSwapChainCreateInfo final
	{
		Microsoft::WRL::ComPtr<IDXGISwapChain4>      dxgiSwapChain;
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;
		GPUTexture2D                                 depthStencil;
		std::vector<GPUTexture2D>                    backBuffers;
		u32                                          rtvDescriptorSize = 0;
	};

	/**
	 * @class GPUSwapChain
	 * @brief 출력 창의 백 버퍼 및 깊이 버퍼를 관리하고 프레임 표시를 제공합니다.
	 */
	class GPUSwapChain
	{
	public:
		explicit GPUSwapChain(GPUSwapChainCreateInfo&& createInfo) noexcept;

		GPUSwapChain(const GPUSwapChain&) = delete;
		GPUSwapChain& operator=(const GPUSwapChain&) = delete;

		GPUSwapChain(GPUSwapChain&&) noexcept = default;
		GPUSwapChain& operator=(GPUSwapChain&&) noexcept = default;

		void Present() const;

		[[nodiscard]] GPUTarget        GetCurrentBackBufferTarget() const noexcept;
		[[nodiscard]] IDXGISwapChain4& GetDXGISwapChain() const noexcept;

	private:
		Microsoft::WRL::ComPtr<IDXGISwapChain4> dxgiSwapChain;

		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;
		UINT                                         rtvDescriptorSize;

		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;
		GPUTexture2D                                 depthStencil;

		std::vector<GPUTexture2D> backBuffers;
	};

	inline GPUSwapChain::GPUSwapChain(GPUSwapChainCreateInfo&& createInfo) noexcept
		: dxgiSwapChain(std::move(createInfo.dxgiSwapChain))
		, rtvHeap(std::move(createInfo.rtvHeap))
		, dsvHeap(std::move(createInfo.dsvHeap))
		, depthStencil(std::move(createInfo.depthStencil))
		, backBuffers(std::move(createInfo.backBuffers))
		, rtvDescriptorSize(createInfo.rtvDescriptorSize)
	{
		ASSERT_FMT(this->dxgiSwapChain.Get(), "dxgiSwapChain이 nullptr입니다.");
		ASSERT_FMT(this->rtvHeap.Get(), "rtvHeap이 nullptr입니다.");
		ASSERT_FMT(this->dsvHeap.Get(), "dsvHeap이 nullptr입니다.");
	}

	inline IDXGISwapChain4& GPUSwapChain::GetDXGISwapChain() const noexcept
	{
		ASSERT_FMT(dxgiSwapChain.Get(), "dxgiSwapChain이 nullptr입니다.");
		return *dxgiSwapChain.Get();
	}
}

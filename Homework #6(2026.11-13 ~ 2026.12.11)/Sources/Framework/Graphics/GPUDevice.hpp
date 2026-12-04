#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class Display;
	class GPUBuffer;
	class GPUCommandBuffer;
	class GPUComputePipeline;
	class GPUFence;
	class GPUGraphicsPipeline;
	class GPUMesh;
	class GPUSwapChain;

	/**
	 * @struct GPUDeviceCreateInfo
	 * @brief 디바이스 래퍼에서 사용하는 D3D12 객체와 공용 실행 상태를 정의합니다.
	 */
	struct GPUDeviceCreateInfo final
	{
		Microsoft::WRL::ComPtr<IDXGIFactory6>       dxgiFactory;
		Microsoft::WRL::ComPtr<ID3D12Device>        d3dDevice;
		Microsoft::WRL::ComPtr<ID3D12CommandQueue>  d3dCommandQueue;
		Microsoft::WRL::ComPtr<ID3D12RootSignature> d3dRootSignature;
	};

	/**
	 * @class GPUDevice
	 * @brief D3D12의 버퍼, 명령 버퍼, 스왑 체인 및 파이프라인 생성을 제공합니다.
	 */
	class GPUDevice
	{
	public:
		explicit GPUDevice(GPUDeviceCreateInfo&& createInfo) noexcept;

		GPUDevice(const GPUDevice&) = delete;
		GPUDevice& operator=(const GPUDevice&) = delete;

		GPUDevice(GPUDevice&&) noexcept = default;
		GPUDevice& operator=(GPUDevice&&) noexcept = default;

		[[nodiscard]] std::expected<GPUBuffer, std::string> CreateBuffer(
			D3D12_HEAP_TYPE       heapType,
			u64                   sizeInBytes,
			D3D12_RESOURCE_STATES initialState = D3D12_RESOURCE_STATE_COMMON,
			D3D12_RESOURCE_FLAGS  flags = D3D12_RESOURCE_FLAG_NONE) const;
		[[nodiscard]] std::expected<GPUBuffer, std::string> CreateUploadBuffer(std::span<const std::byte> data) const;
		[[nodiscard]] std::expected<GPUCommandBuffer, std::string> CreateCommandBuffer() const;
		[[nodiscard]] std::expected<GPUFence, std::string>         CreateFence() const;
		[[nodiscard]] std::expected<GPUSwapChain, std::string>     CreateSwapChain(
				const Display*               display,
				const DXGI_SWAP_CHAIN_DESC1& description) const;

		[[nodiscard]] std::expected<GPUGraphicsPipeline, std::string> CreateGraphicsPipeline(
			const D3D12_GRAPHICS_PIPELINE_STATE_DESC& description) const;
		/**
		 * @brief 주어진 바인딩 레이아웃으로 D3D12 루트 시그니처를 생성합니다.
		 * @param description 생성할 루트 시그니처의 버전 및 바인딩 레이아웃
		 * @return 생성된 루트 시그니처 또는 오류 메시지
		 */
		[[nodiscard]] std::expected<Microsoft::WRL::ComPtr<ID3D12RootSignature>, std::string> CreateRootSignature(
			const D3D12_VERSIONED_ROOT_SIGNATURE_DESC& description) const;

		/**
		 * @brief 셰이더와 명시적으로 지정된 루트 시그니처로 컴퓨트 파이프라인을 생성합니다.
		 * @param description 유효한 CS 바이트코드와 호환되는 pRootSignature를 포함한 생성 정보
		 * @return 생성된 컴퓨트 파이프라인 또는 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUComputePipeline, std::string> CreateComputePipeline(
			const D3D12_COMPUTE_PIPELINE_STATE_DESC& description) const;

		[[nodiscard]] std::expected<GPUMesh, std::string> CreateMesh(
			GPUBuffer                vertexBuffer,
			u32                      vertexStride,
			GPUBuffer                indexBuffer,
			DXGI_FORMAT              indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY primitive) const;
		[[nodiscard]] std::expected<GPUMesh, std::string> CreateMesh(
			std::span<const std::byte> vertexData,
			u32                        vertexStride,
			std::span<const std::byte> indexData,
			DXGI_FORMAT                indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY   primitive) const;

		[[nodiscard]] IDXGIFactory6&       GetDXGIFactory() const noexcept;
		[[nodiscard]] ID3D12Device&        GetD3DDevice() const noexcept;
		[[nodiscard]] ID3D12CommandQueue&  GetD3DCommandQueue() const noexcept;
		[[nodiscard]] ID3D12RootSignature& GetD3DRootSignature() const noexcept;

	private:
		Microsoft::WRL::ComPtr<IDXGIFactory6>       dxgiFactory;
		Microsoft::WRL::ComPtr<ID3D12Device>        d3dDevice;
		Microsoft::WRL::ComPtr<ID3D12CommandQueue>  d3dCommandQueue;
		Microsoft::WRL::ComPtr<ID3D12RootSignature> d3dRootSignature;
	};

	inline GPUDevice::GPUDevice(GPUDeviceCreateInfo&& createInfo) noexcept
		: dxgiFactory(std::move(createInfo.dxgiFactory))
		, d3dDevice(std::move(createInfo.d3dDevice))
		, d3dCommandQueue(std::move(createInfo.d3dCommandQueue))
		, d3dRootSignature(std::move(createInfo.d3dRootSignature))
	{
		ASSERT_FMT(this->dxgiFactory.Get(), "dxgiFactory가 nullptr입니다.");
		ASSERT_FMT(this->d3dDevice.Get(), "d3dDevice가 nullptr입니다.");
		ASSERT_FMT(this->d3dCommandQueue.Get(), "d3dCommandQueue가 nullptr입니다.");
		ASSERT_FMT(this->d3dRootSignature.Get(), "d3dRootSignature가 nullptr입니다.");
	}

	inline IDXGIFactory6& GPUDevice::GetDXGIFactory() const noexcept
	{
		ASSERT_FMT(dxgiFactory.Get(), "dxgiFactory가 nullptr입니다.");

		return *dxgiFactory.Get();
	}

	inline ID3D12Device& GPUDevice::GetD3DDevice() const noexcept
	{
		ASSERT_FMT(d3dDevice.Get(), "d3dDevice가 nullptr입니다.");

		return *d3dDevice.Get();
	}

	inline ID3D12CommandQueue& GPUDevice::GetD3DCommandQueue() const noexcept
	{
		ASSERT_FMT(d3dCommandQueue.Get(), "d3dCommandQueue가 nullptr입니다.");

		return *d3dCommandQueue.Get();
	}

	inline ID3D12RootSignature& GPUDevice::GetD3DRootSignature() const noexcept
	{
		ASSERT_FMT(d3dRootSignature.Get(), "d3dRootSignature가 nullptr입니다.");

		return *d3dRootSignature.Get();
	}
}

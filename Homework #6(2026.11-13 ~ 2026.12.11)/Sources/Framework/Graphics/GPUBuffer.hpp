#pragma once

#include "GPUResource.hpp"

namespace TUK
{
	struct GPUBufferCreateInfo final
	{
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;
		D3D12_HEAP_TYPE                        heapType = D3D12_HEAP_TYPE_DEFAULT;
	};

	class GPUBuffer : public GPUResource
	{
	public:
		explicit GPUBuffer(GPUBufferCreateInfo&& createInfo) noexcept;

		GPUBuffer(const GPUBuffer&) = delete;
		GPUBuffer& operator=(const GPUBuffer&) = delete;

		GPUBuffer(GPUBuffer&&) noexcept = default;
		GPUBuffer& operator=(GPUBuffer&&) noexcept = default;

		[[nodiscard]] std::expected<void, std::string> Write(std::span<const u8> data, u64 offset = 0);
		[[nodiscard]] std::expected<void, std::string> Read(std::span<u8> data, u64 offset = 0) const;

		[[nodiscard]] u64                       GetSizeInBytes() const noexcept;
		[[nodiscard]] D3D12_HEAP_TYPE           GetD3DHeapType() const noexcept;
		[[nodiscard]] D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const noexcept;

	private:
		D3D12_HEAP_TYPE heapType;
	};

	inline GPUBuffer::GPUBuffer(GPUBufferCreateInfo&& createInfo) noexcept
		: GPUResource(std::move(createInfo.d3dResource))
		, heapType(createInfo.heapType)
	{
	}

	inline u64 GPUBuffer::GetSizeInBytes() const noexcept
	{
		return GetD3DResource().GetDesc().Width;
	}

	inline D3D12_HEAP_TYPE GPUBuffer::GetD3DHeapType() const noexcept
	{
		return heapType;
	}

	inline D3D12_GPU_VIRTUAL_ADDRESS GPUBuffer::GetGPUVirtualAddress() const noexcept
	{
		return GetD3DResource().GetGPUVirtualAddress();
	}
}

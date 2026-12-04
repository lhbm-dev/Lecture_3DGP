#pragma once

#include "GPUResource.hpp"

namespace TUK
{
	/**
	 * @struct GPUBufferCreateInfo
	 * @brief 버퍼 래퍼가 인수할 D3D12 리소스와 힙 종류를 정의합니다.
	 */
	struct GPUBufferCreateInfo final
	{
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;
		D3D12_HEAP_TYPE                        heapType = D3D12_HEAP_TYPE_DEFAULT;
	};

	/**
	 * @class GPUBuffer
	 * @brief GPU 버퍼의 크기와 주소를 제공하고 힙 종류에 따라 CPU 읽기 또는 쓰기를 지원합니다.
	 */
	class GPUBuffer : public GPUResource
	{
	public:
		explicit GPUBuffer(GPUBufferCreateInfo&& createInfo) noexcept;

		GPUBuffer(const GPUBuffer&) = delete;
		GPUBuffer& operator=(const GPUBuffer&) = delete;

		GPUBuffer(GPUBuffer&&) noexcept = default;
		GPUBuffer& operator=(GPUBuffer&&) noexcept = default;

		/**
		 * @brief UPLOAD 힙의 지정 범위를 매핑해 데이터를 복사합니다.
		 * @param[in] data 버퍼에 복사할 바이트
		 * @param[in] offset 버퍼 시작 기준 바이트 오프셋
		 * @return 성공 또는 힙, 범위, 매핑 오류
		 */
		[[nodiscard]] std::expected<void, std::string> Write(std::span<const u8> data, u64 offset = 0);
		/**
		 * @brief READBACK 힙의 지정 범위를 매핑해 CPU 메모리에 복사합니다.
		 * @param[out] data 읽어 온 바이트를 받을 버퍼
		 * @param[in] offset 버퍼 시작 기준 바이트 오프셋
		 * @return 성공 또는 힙, 범위, 매핑 오류
		 */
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

#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class GPUDevice;

	class GPUFence
	{
	public:
		explicit GPUFence(Microsoft::WRL::ComPtr<ID3D12Fence> fence) noexcept;

		GPUFence(const GPUFence&) = delete;
		GPUFence& operator=(const GPUFence&) = delete;

		GPUFence(GPUFence&&) noexcept = default;
		GPUFence& operator=(GPUFence&&) noexcept = default;

		void Wait() const;
		void Signal(const GPUDevice& device);

		[[nodiscard]] bool IsCompleted() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D12Fence> d3dFence;
		u64                                 fenceValue;
	};

	inline GPUFence::GPUFence(Microsoft::WRL::ComPtr<ID3D12Fence> fence) noexcept
		: d3dFence(std::move(fence))
		, fenceValue(0)
	{
		ASSERT_FMT(this->d3dFence.Get(), "d3dFence가 nullptr입니다.");
	}
}

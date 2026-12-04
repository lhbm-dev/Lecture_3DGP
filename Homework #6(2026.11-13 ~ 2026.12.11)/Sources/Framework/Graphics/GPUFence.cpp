/**
 * @file
 * @brief 펜스가 목표 값에 도달할 때까지 CPU에서 대기하는 경로를 구현합니다.
 */

#include "Precompiled.hpp"
#include "GPUFence.hpp"

#include "GPUDevice.hpp"

namespace TUK
{
	void GPUFence::Wait() const
	{
		ASSERT_FMT(d3dFence.Get(), "d3dFence가 nullptr입니다.");

		const u64 completedValue = d3dFence->GetCompletedValue();
		if (completedValue < fenceValue)
		{
			d3dFence->SetEventOnCompletion(fenceValue, nullptr);
		}
	}

	void GPUFence::Signal(const GPUDevice& device)
	{
		ASSERT_FMT(d3dFence.Get(), "d3dFence가 nullptr입니다.");

		const u64 nextFenceValue = fenceValue + 1;
		device.GetD3DCommandQueue().Signal(d3dFence.Get(), nextFenceValue);

		fenceValue = nextFenceValue;
	}

	bool GPUFence::IsCompleted() const noexcept
	{
		ASSERT_FMT(d3dFence.Get(), "d3dFence가 nullptr입니다.");

		const u64 completedValue = d3dFence->GetCompletedValue();
		return completedValue != std::numeric_limits<u64>::max() && completedValue >= fenceValue;
	}
}

/**
 * @file
 * @brief 컴퓨트 PSO의 소유권 인수와 네이티브 객체 접근을 구현합니다.
 */

#include "Precompiled.hpp"
#include "GPUComputePipeline.hpp"

namespace TUK
{
	GPUComputePipeline::GPUComputePipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState) noexcept
		: d3dPipelineState(std::move(pipelineState))
	{
		ASSERT_FMT(this->d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
	}

	ID3D12PipelineState& GPUComputePipeline::GetD3DPipelineState() const noexcept
	{
		ASSERT_FMT(d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
		return *d3dPipelineState.Get();
	}
}

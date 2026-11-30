#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class GPUGraphicsPipeline
	{
	public:
		explicit GPUGraphicsPipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept;

		GPUGraphicsPipeline(const GPUGraphicsPipeline&) = delete;
		GPUGraphicsPipeline& operator=(const GPUGraphicsPipeline&) = delete;

		GPUGraphicsPipeline(GPUGraphicsPipeline&&) noexcept = default;
		GPUGraphicsPipeline& operator=(GPUGraphicsPipeline&&) noexcept = default;

		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState;
	};

	inline GPUGraphicsPipeline::GPUGraphicsPipeline(
		Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept
		: d3dPipelineState(std::move(d3dPipelineState))
	{
		ASSERT_FMT(this->d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
	}

	inline ID3D12PipelineState& GPUGraphicsPipeline::GetD3DPipelineState() const noexcept
	{
		ASSERT_FMT(d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
		return *d3dPipelineState.Get();
	}
}

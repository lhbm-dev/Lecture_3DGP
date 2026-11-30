#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class GPUComputePipeline
	{
	public:
		explicit GPUComputePipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept;

		GPUComputePipeline(const GPUComputePipeline&) = delete;
		GPUComputePipeline& operator=(const GPUComputePipeline&) = delete;

		GPUComputePipeline(GPUComputePipeline&&) noexcept = default;
		GPUComputePipeline& operator=(GPUComputePipeline&&) noexcept = default;

		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState;
	};
}

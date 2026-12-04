#pragma once

#include "GPUResource.hpp"

namespace TUK
{
	/**
	 * @class GPUTexture2D
	 * @brief 2D 텍스처를 GPU 리소스로 보관합니다.
	 */
	class GPUTexture2D : public GPUResource
	{
	public:
		explicit GPUTexture2D(Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource) noexcept;

		GPUTexture2D(const GPUTexture2D&) = delete;
		GPUTexture2D& operator=(const GPUTexture2D&) = delete;

		GPUTexture2D(GPUTexture2D&&) noexcept = default;
		GPUTexture2D& operator=(GPUTexture2D&&) noexcept = default;
	};

	inline GPUTexture2D::GPUTexture2D(Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource) noexcept
		: GPUResource(std::move(d3dResource))
	{
	}
}

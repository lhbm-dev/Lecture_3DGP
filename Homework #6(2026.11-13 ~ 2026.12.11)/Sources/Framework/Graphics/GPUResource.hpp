#pragma once

#include <utility>

#include <wrl/client.h>

#include <d3d12.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class GPUResource
	 * @brief 버퍼와 텍스처가 사용하는 D3D12 리소스의 수명을 관리합니다.
	 */
	class GPUResource
	{
	public:
		[[nodiscard]] ID3D12Resource& GetD3DResource() const noexcept;

	protected:
		explicit GPUResource(Microsoft::WRL::ComPtr<ID3D12Resource>&& resource) noexcept;
		~GPUResource() noexcept = default;

		GPUResource(const GPUResource&) = delete;
		GPUResource& operator=(const GPUResource&) = delete;
		GPUResource(GPUResource&&) noexcept = default;
		GPUResource& operator=(GPUResource&&) noexcept = default;

		[[nodiscard]] bool HasD3DResource() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;
	};

	inline GPUResource::GPUResource(Microsoft::WRL::ComPtr<ID3D12Resource>&& resource) noexcept
		: d3dResource(std::move(resource))
	{
		ASSERT_FMT(this->d3dResource.Get(), "d3dResource가 nullptr입니다.");
	}

	inline ID3D12Resource& GPUResource::GetD3DResource() const noexcept
	{
		ASSERT_FMT(d3dResource.Get(), "d3dResource가 nullptr입니다.");
		return *d3dResource.Get();
	}

	inline bool GPUResource::HasD3DResource() const noexcept
	{
		return d3dResource.Get() != nullptr;
	}
}

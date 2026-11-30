#pragma once

#include <utility>

#include <d3d12.h>
#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class GPUResource
	{
	public:
		[[nodiscard]] ID3D12Resource& GetD3DResource() const noexcept;

	protected:
		explicit GPUResource(Microsoft::WRL::ComPtr<ID3D12Resource>&& d3dResource) noexcept;
		~GPUResource() noexcept = default;

		GPUResource(const GPUResource&) = delete;
		GPUResource& operator=(const GPUResource&) = delete;
		GPUResource(GPUResource&&) noexcept = default;
		GPUResource& operator=(GPUResource&&) noexcept = default;

		[[nodiscard]] bool HasD3DResource() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;
	};

	inline GPUResource::GPUResource(Microsoft::WRL::ComPtr<ID3D12Resource>&& d3dResource) noexcept
		: d3dResource(std::move(d3dResource))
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

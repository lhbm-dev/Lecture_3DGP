#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class GPUShader
	 * @brief 파이프라인 생성에 필요한 컴파일된 D3D12 셰이더 바이트코드를 보관합니다.
	 */
	class GPUShader
	{
	public:
		explicit GPUShader(Microsoft::WRL::ComPtr<IDxcBlob> shaderBlob) noexcept;

		GPUShader(const GPUShader&) = delete;
		GPUShader& operator=(const GPUShader&) = delete;

		GPUShader(GPUShader&&) noexcept = default;
		GPUShader& operator=(GPUShader&&) noexcept = default;

		[[nodiscard]] IDxcBlob&             GetDXCBlob() const noexcept;
		[[nodiscard]] D3D12_SHADER_BYTECODE GetD3DBytecode() const noexcept;

	private:
		Microsoft::WRL::ComPtr<IDxcBlob> dxcBlob;
	};

	inline GPUShader::GPUShader(Microsoft::WRL::ComPtr<IDxcBlob> shaderBlob) noexcept
		: dxcBlob(std::move(shaderBlob))
	{
		ASSERT_FMT(this->dxcBlob.Get(), "dxcBlob이 nullptr입니다.");
	}

	inline IDxcBlob& GPUShader::GetDXCBlob() const noexcept
	{
		ASSERT_FMT(dxcBlob.Get(), "dxcBlob이 nullptr입니다.");

		return *dxcBlob.Get();
	}

	inline D3D12_SHADER_BYTECODE GPUShader::GetD3DBytecode() const noexcept
	{
		ASSERT_FMT(dxcBlob.Get(), "dxcBlob이 nullptr입니다.");

		return CD3DX12_SHADER_BYTECODE(dxcBlob->GetBufferPointer(), dxcBlob->GetBufferSize());
	}
}

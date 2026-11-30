#pragma once

#include "../Core/Common.hpp"

#include "../Graphics/GPUGraphicsPipelineState.hpp"

#include "../Math/ColorRGBA.hpp"

#include "Content.hpp"

namespace TUK
{
	class TextureContent;
	class ShaderContent;

	enum class MaterialTextureSlot : u32
	{
		BASE_COLOR,
		NORMAL,
		METALLIC,
		ROUGHNESS,
		OCCLUSION,
		EMISSIVE,
		SPECULAR,
		MASK,
		COUNT
	};

	using MaterialTextures = std::array<const TextureContent*, static_cast<usize>(MaterialTextureSlot::COUNT)>;

	class MaterialContent final : public Content
	{
	public:
		explicit MaterialContent(
			std::filesystem::path path,
			const ShaderContent* vertexShader,
			const ShaderContent* pixelShader,
			GPUGraphicsPipelineState&& pipelineState) noexcept;

		[[nodiscard]] D3D12_CULL_MODE GetCullMode() const noexcept;
		void SetCullMode(D3D12_CULL_MODE value) noexcept;

		[[nodiscard]] D3D12_FILL_MODE GetFillMode() const noexcept;
		void SetFillMode(D3D12_FILL_MODE value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetBaseColor() const noexcept;
		void SetBaseColor(const ColorRGBA<f32>& value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetEmissiveColor() const noexcept;
		void SetEmissiveColor(const ColorRGBA<f32>& value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetSpecularColor() const noexcept;
		void SetSpecularColor(const ColorRGBA<f32>& value) noexcept;

		[[nodiscard]] f32 GetMetallic() const noexcept;
		void SetMetallic(f32 value) noexcept;

		[[nodiscard]] f32 GetRoughness() const noexcept;
		void SetRoughness(f32 value) noexcept;

		[[nodiscard]] f32 GetSmoothness() const noexcept;
		void SetSmoothness(f32 value) noexcept;

		[[nodiscard]] const MaterialTextures& GetTextures() const noexcept;
		void SetTextures(const MaterialTextures& value) noexcept;

		[[nodiscard]] D3D_PRIMITIVE_TOPOLOGY GetPrimitive() const noexcept;
		void SetPrimitive(D3D_PRIMITIVE_TOPOLOGY value) noexcept;

		[[nodiscard]] const ShaderContent* GetVertexShader() const noexcept;
		[[nodiscard]] const ShaderContent* GetPixelShader() const noexcept;

		[[nodiscard]] const GPUGraphicsPipelineState& GetGraphicsPipelineState() const noexcept;

		[[nodiscard]] DXGI_FORMAT GetTargetFormat() const noexcept;
		void SetTargetFormat(DXGI_FORMAT value) noexcept;

	private:
		D3D12_CULL_MODE cullMode = D3D12_CULL_MODE_BACK;
		D3D12_FILL_MODE fillMode = D3D12_FILL_MODE_SOLID;

		ColorRGBA<f32> baseColor{ 1.0f, 1.0f, 1.0f, 1.0f };
		ColorRGBA<f32> emissiveColor{ 0.0f, 0.0f, 0.0f, 1.0f };
		ColorRGBA<f32> specularColor{ 1.0f, 1.0f, 1.0f, 1.0f };

		f32 metallic = 0.0f;
		f32 roughness = 0.5f;

		MaterialTextures textures{};
		const ShaderContent* vertexShader = nullptr;
		const ShaderContent* pixelShader = nullptr;

		GPUGraphicsPipelineState pipelineState;
		DXGI_FORMAT targetFormat = DXGI_FORMAT_UNKNOWN;
		D3D_PRIMITIVE_TOPOLOGY primitive = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	};

	inline MaterialContent::MaterialContent(
		std::filesystem::path path,
		const ShaderContent* vertexShader,
		const ShaderContent* pixelShader,
		GPUGraphicsPipelineState&& pipelineState) noexcept
		: Content(std::move(path))
		, vertexShader(vertexShader)
		, pixelShader(pixelShader)
		, pipelineState(std::move(pipelineState))
	{
		ASSERT_FMT(this->vertexShader, "머티리얼의 정점 셰이더 에셋이 nullptr입니다.");
		ASSERT_FMT(this->pixelShader, "머티리얼의 픽셀 셰이더 에셋이 nullptr입니다.");
	}

	inline D3D12_CULL_MODE MaterialContent::GetCullMode() const noexcept
	{
		return cullMode;
	}

	inline void MaterialContent::SetCullMode(D3D12_CULL_MODE value) noexcept
	{
		cullMode = value;
	}

	inline D3D12_FILL_MODE MaterialContent::GetFillMode() const noexcept
	{
		return fillMode;
	}

	inline void MaterialContent::SetFillMode(D3D12_FILL_MODE value) noexcept
	{
		fillMode = value;
	}

	inline const ColorRGBA<f32>& MaterialContent::GetBaseColor() const noexcept
	{
		return baseColor;
	}

	inline void MaterialContent::SetBaseColor(const ColorRGBA<f32>& value) noexcept
	{
		baseColor = value;
	}

	inline const ColorRGBA<f32>& MaterialContent::GetEmissiveColor() const noexcept
	{
		return emissiveColor;
	}

	inline void MaterialContent::SetEmissiveColor(const ColorRGBA<f32>& value) noexcept
	{
		emissiveColor = value;
	}

	inline const ColorRGBA<f32>& MaterialContent::GetSpecularColor() const noexcept
	{
		return specularColor;
	}

	inline void MaterialContent::SetSpecularColor(const ColorRGBA<f32>& value) noexcept
	{
		specularColor = value;
	}

	inline f32 MaterialContent::GetMetallic() const noexcept
	{
		return metallic;
	}

	inline void MaterialContent::SetMetallic(f32 value) noexcept
	{
		metallic = value;
	}

	inline f32 MaterialContent::GetRoughness() const noexcept
	{
		return roughness;
	}

	inline void MaterialContent::SetRoughness(f32 value) noexcept
	{
		roughness = value;
	}

	inline f32 MaterialContent::GetSmoothness() const noexcept
	{
		return 1.0f - roughness;
	}

	inline void MaterialContent::SetSmoothness(f32 value) noexcept
	{
		roughness = 1.0f - value;
	}

	inline const MaterialTextures& MaterialContent::GetTextures() const noexcept
	{
		return textures;
	}

	inline void MaterialContent::SetTextures(const MaterialTextures& value) noexcept
	{
		textures = value;
	}

	inline D3D_PRIMITIVE_TOPOLOGY MaterialContent::GetPrimitive() const noexcept
	{
		return primitive;
	}

	inline void MaterialContent::SetPrimitive(D3D_PRIMITIVE_TOPOLOGY value) noexcept
	{
		primitive = value;
	}

	inline const ShaderContent* MaterialContent::GetVertexShader() const noexcept
	{
		return vertexShader;
	}

	inline const ShaderContent* MaterialContent::GetPixelShader() const noexcept
	{
		return pixelShader;
	}

	inline const GPUGraphicsPipelineState& MaterialContent::GetGraphicsPipelineState() const noexcept
	{
		return pipelineState;
	}

	inline DXGI_FORMAT MaterialContent::GetTargetFormat() const noexcept
	{
		return targetFormat;
	}

	inline void MaterialContent::SetTargetFormat(DXGI_FORMAT value) noexcept
	{
		targetFormat = value;
	}
}

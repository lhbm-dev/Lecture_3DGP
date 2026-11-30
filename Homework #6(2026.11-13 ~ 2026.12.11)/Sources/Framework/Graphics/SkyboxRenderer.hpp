#pragma once

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class CubemapContent;
	class MaterialContent;

	class SkyboxRenderer final : public Component
	{
	public:
		using Component::Component;

		void OnRender(SystemContext&, GPUCommandBuffer& commandBuffer) override;

		[[nodiscard]] const CubemapContent* GetCubemap() const noexcept;
		void SetCubemap(const CubemapContent* value) noexcept;

		[[nodiscard]] const MaterialContent* GetMaterial() const noexcept;
		void SetMaterial(const MaterialContent* value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetColor() const noexcept;
		void SetColor(const ColorRGBA<f32>& value) noexcept;

	private:
		ColorRGBA<f32> color = ColorRGBA<f32>::GetWhite();
		const CubemapContent* cubemap = nullptr;
		const MaterialContent* material = nullptr;
	};

	inline const CubemapContent* SkyboxRenderer::GetCubemap() const noexcept
	{
		return cubemap;
	}

	inline void SkyboxRenderer::SetCubemap(const CubemapContent* value) noexcept
	{
		cubemap = value;
	}

	inline const MaterialContent* SkyboxRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	inline void SkyboxRenderer::SetMaterial(const MaterialContent* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<f32>& SkyboxRenderer::GetColor() const noexcept
	{
		return color;
	}

	inline void SkyboxRenderer::SetColor(const ColorRGBA<f32>& value) noexcept
	{
		color = value;
	}
}

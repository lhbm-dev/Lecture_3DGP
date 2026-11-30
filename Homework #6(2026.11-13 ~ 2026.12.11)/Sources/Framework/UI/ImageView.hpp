#pragma once

#include "../Graphics/GPUGraphicsPipelineState.hpp"

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class TextureContent;
	class MaterialContent;

	class ImageView final : public Component
	{
	public:
		using Component::Component;

		void OnPostRender(SystemContext&, GPUCommandBuffer& commandBuffer) override;

		[[nodiscard]] const TextureContent* GetImage() const noexcept;
		void SetImage(const TextureContent* value) noexcept;

		[[nodiscard]] const MaterialContent* GetMaterial() const noexcept;
		void SetMaterial(const MaterialContent* value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetColor() const noexcept;
		void SetColor(const ColorRGBA<f32>& value) noexcept;

	private:
		ColorRGBA<f32> color = ColorRGBA<f32>::GetWhite();
		const TextureContent* texture = nullptr;
		const MaterialContent* material = nullptr;
	};

	inline const TextureContent* ImageView::GetImage() const noexcept
	{
		return texture;
	}

	inline void ImageView::SetImage(const TextureContent* value) noexcept
	{
		texture = value;
	}

	inline const MaterialContent* ImageView::GetMaterial() const noexcept
	{
		return material;
	}

	inline void ImageView::SetMaterial(const MaterialContent* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<f32>& ImageView::GetColor() const noexcept
	{
		return color;
	}

	inline void ImageView::SetColor(const ColorRGBA<f32>& value) noexcept
	{
		color = value;
	}
}

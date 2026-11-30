#pragma once

#include "../Core/Common.hpp"

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class BitmapFontContent;
	class MaterialContent;
	class TextureContent;
	struct FontCharacterData;

	enum class TextHorizontalAlignment : u8
	{
		LEFT,
		CENTER,
		RIGHT
	};

	class TextView final : public Component
	{
	public:
		using Component::Component;

		void OnPostRender(SystemContext&, GPUCommandBuffer& commandBuffer) override;

		[[nodiscard]] const TextureContent* GetTexture() const noexcept;
		void SetTexture(const TextureContent* value) noexcept;

		[[nodiscard]] const BitmapFontContent* GetFont() const noexcept;
		void SetFont(const BitmapFontContent* value) noexcept;

		[[nodiscard]] const MaterialContent* GetMaterial() const noexcept;
		void SetMaterial(const MaterialContent* value) noexcept;

		[[nodiscard]] const std::string& GetText() const noexcept;
		void SetText(std::string value) noexcept;

		[[nodiscard]] f32 GetFontSize() const noexcept;
		void SetFontSize(f32 value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetColor() const noexcept;
		void SetColor(const ColorRGBA<f32>& value) noexcept;

		[[nodiscard]] TextHorizontalAlignment GetHorizontalAlignment() const noexcept;
		void SetHorizontalAlignment(TextHorizontalAlignment value) noexcept;

	private:
		[[nodiscard]] const FontCharacterData* GetCharacter(u32 unicode) const noexcept;

		const TextureContent* texture = nullptr;
		const BitmapFontContent* font = nullptr;
		const MaterialContent* material = nullptr;

		std::string text = "New Text!";
		f32 fontSize = 32.0f;
		TextHorizontalAlignment horizontalAlignment = TextHorizontalAlignment::LEFT;
		ColorRGBA<f32> color = ColorRGBA<f32>::GetWhite();
		std::unordered_map<u32, const FontCharacterData*> characterMap;
	};

	inline const TextureContent* TextView::GetTexture() const noexcept
	{
		return texture;
	}

	inline void TextView::SetTexture(const TextureContent* value) noexcept
	{
		texture = value;
	}

	inline const BitmapFontContent* TextView::GetFont() const noexcept
	{
		return font;
	}

	inline const MaterialContent* TextView::GetMaterial() const noexcept
	{
		return material;
	}

	inline void TextView::SetMaterial(const MaterialContent* value) noexcept
	{
		material = value;
	}

	inline const std::string& TextView::GetText() const noexcept
	{
		return text;
	}

	inline void TextView::SetText(std::string value) noexcept
	{
		text = std::move(value);
	}

	inline f32 TextView::GetFontSize() const noexcept
	{
		return fontSize;
	}

	inline void TextView::SetFontSize(f32 value) noexcept
	{
		fontSize = value;
	}

	inline const ColorRGBA<f32>& TextView::GetColor() const noexcept
	{
		return color;
	}

	inline void TextView::SetColor(const ColorRGBA<f32>& value) noexcept
	{
		color = value;
	}

	inline TextHorizontalAlignment TextView::GetHorizontalAlignment() const noexcept
	{
		return horizontalAlignment;
	}

	inline void TextView::SetHorizontalAlignment(TextHorizontalAlignment value) noexcept
	{
		horizontalAlignment = value;
	}
}

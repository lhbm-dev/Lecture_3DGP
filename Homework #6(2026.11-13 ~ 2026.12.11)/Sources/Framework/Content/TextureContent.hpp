#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Content.hpp"

namespace TUK
{
	class TextureContent final : public Content
	{
	public:
		explicit TextureContent(std::filesystem::path path, GPUTexture2D&& texture) noexcept;

		[[nodiscard]] const GPUTexture2D& GetTexture() const noexcept;

	private:
		GPUTexture2D texture;
	};

	inline TextureContent::TextureContent(std::filesystem::path path, GPUTexture2D&& texture) noexcept
		: Content(std::move(path))
		, texture(std::move(texture))
	{
	}

	inline const GPUTexture2D& TextureContent::GetTexture() const noexcept
	{
		return texture;
	}
}

#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Content.hpp"

namespace TUK
{
	class CubemapContent final : public Content
	{
	public:
		explicit CubemapContent(std::filesystem::path path, GPUTexture2D&& texture) noexcept;

		[[nodiscard]] const GPUTexture2D& GetTexture() const noexcept;

	private:
		GPUTexture2D texture;
	};

	inline CubemapContent::CubemapContent(std::filesystem::path path, GPUTexture2D&& texture) noexcept
		: Content(std::move(path))
		, texture(std::move(texture))
	{
	}

	inline const GPUTexture2D& CubemapContent::GetTexture() const noexcept
	{
		return texture;
	}
}

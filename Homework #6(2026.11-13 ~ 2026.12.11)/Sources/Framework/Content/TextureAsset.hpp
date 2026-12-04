#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class TextureAsset
	 * @brief 셰이더에서 샘플링할 2D GPU 텍스처를 보관합니다.
	 */
	class TextureAsset final : public Asset
	{
	public:
		explicit TextureAsset(std::filesystem::path path, GPUTexture2D&& gpuTexture) noexcept;

		[[nodiscard]] const GPUTexture2D& GetTexture() const noexcept;

	private:
		GPUTexture2D texture;
	};

	inline TextureAsset::TextureAsset(std::filesystem::path path, GPUTexture2D&& gpuTexture) noexcept
		: Asset(std::move(path))
		, texture(std::move(gpuTexture))
	{
	}

	inline const GPUTexture2D& TextureAsset::GetTexture() const noexcept
	{
		return texture;
	}
}

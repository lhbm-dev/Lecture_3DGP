#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class CubemapAsset
	 * @brief 스카이박스에서 샘플링할 큐브맵 텍스처를 보관합니다.
	 */
	class CubemapAsset final : public Asset
	{
	public:
		explicit CubemapAsset(std::filesystem::path path, GPUTexture2D&& cubeTexture) noexcept;

		[[nodiscard]] const GPUTexture2D& GetTexture() const noexcept;

	private:
		GPUTexture2D texture;
	};

	inline CubemapAsset::CubemapAsset(std::filesystem::path path, GPUTexture2D&& cubeTexture) noexcept
		: Asset(std::move(path))
		, texture(std::move(cubeTexture))
	{
	}

	inline const GPUTexture2D& CubemapAsset::GetTexture() const noexcept
	{
		return texture;
	}
}

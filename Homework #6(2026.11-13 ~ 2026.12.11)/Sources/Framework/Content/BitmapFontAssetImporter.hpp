#pragma once

#include "AssetImporter.hpp"
#include "BitmapFontAsset.hpp"

namespace TUK
{
	/**
	 * @class BitmapFontAssetImporter
	 * @brief 파일에 저장된 비트맵 글꼴 메트릭과 글리프를 읽습니다.
	 */
	class BitmapFontAssetImporter final : public AssetImporter<BitmapFontAsset>
	{
	public:
		explicit BitmapFontAssetImporter(AssetSubsystem* owner) noexcept;
		[[nodiscard]] std::expected<std::unique_ptr<BitmapFontAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline BitmapFontAssetImporter::BitmapFontAssetImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<BitmapFontAsset>(owner)
	{
	}
}

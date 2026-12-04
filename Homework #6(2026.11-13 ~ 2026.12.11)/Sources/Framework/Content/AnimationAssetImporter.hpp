#pragma once

#include "AssetImporter.hpp"
#include "AnimationAsset.hpp"

namespace TUK
{
	/**
	 * @class AnimationAssetImporter
	 * @brief 바이너리 애니메이션 파일에서 재생에 필요한 프레임과 변환 데이터를 읽습니다.
	 */
	class AnimationAssetImporter final : public AssetImporter<AnimationAsset>
	{
	public:
		explicit AnimationAssetImporter(AssetSubsystem* owner) noexcept;
		[[nodiscard]] std::expected<std::unique_ptr<AnimationAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline AnimationAssetImporter::AnimationAssetImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<AnimationAsset>(owner)
	{
	}
}

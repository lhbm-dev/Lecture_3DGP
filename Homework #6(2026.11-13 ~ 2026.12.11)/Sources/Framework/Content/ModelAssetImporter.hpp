#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "ModelAsset.hpp"

namespace TUK
{
	/**
	 * @class ModelAssetImporter
	 * @brief 모델 계층을 복원하고 각 노드의 메시 및 머티리얼 경로를 해석합니다.
	 */
	class ModelAssetImporter final : public AssetImporter<ModelAsset>
	{
	public:
		using AssetImporter<ModelAsset>::AssetImporter;

		[[nodiscard]] std::expected<std::unique_ptr<ModelAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}

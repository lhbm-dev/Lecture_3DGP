#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "ShaderAsset.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class ShaderAssetImporter
	 * @brief 컴파일된 셰이더를 읽고 입력 레이아웃 및 렌더링 상태 메타데이터를 복원합니다.
	 */
	class ShaderAssetImporter final : public AssetImporter<ShaderAsset>
	{
	public:
		using AssetImporter<ShaderAsset>::AssetImporter;

		[[nodiscard]] std::expected<std::unique_ptr<ShaderAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}

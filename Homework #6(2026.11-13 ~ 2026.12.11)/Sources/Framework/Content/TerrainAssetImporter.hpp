#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "TerrainAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class TerrainAssetImporter
	 * @brief 높이 샘플과 설정을 읽어 지형 에셋 및 렌더링 메시를 생성합니다.
	 */
	class TerrainAssetImporter final : public AssetImporter<TerrainAsset>
	{
	public:
		explicit TerrainAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<TerrainAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
	};

	inline TerrainAssetImporter::TerrainAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<TerrainAsset>(owner)
		, device(gpuDevice)
	{
	}
}

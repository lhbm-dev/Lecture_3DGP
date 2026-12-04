#pragma once

#include "AssetImporter.hpp"
#include "CubemapAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class CubemapAssetImporter
	 * @brief 큐브맵 이미지를 읽고 각 면과 밉 레벨을 GPU로 올립니다.
	 */
	class CubemapAssetImporter final : public AssetImporter<CubemapAsset>
	{
	public:
		explicit CubemapAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<CubemapAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
	};

	inline CubemapAssetImporter::CubemapAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<CubemapAsset>(owner)
		, device(gpuDevice)
	{
	}
}

#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "MeshAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class MeshAssetImporter
	 * @brief 메시 파일의 정점과 인덱스를 읽어 GPU 메시를 생성합니다.
	 */
	class MeshAssetImporter final : public AssetImporter<MeshAsset>
	{
	public:
		explicit MeshAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<MeshAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
	};

	inline MeshAssetImporter::MeshAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<MeshAsset>(owner)
		, device(gpuDevice)
	{
	}
}

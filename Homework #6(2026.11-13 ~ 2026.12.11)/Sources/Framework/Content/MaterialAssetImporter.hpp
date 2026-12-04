#pragma once

#include <dxgi.h>

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "MaterialAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class MaterialAssetImporter
	 * @brief 머티리얼의 셰이더와 텍스처 참조를 해석하고 그래픽 파이프라인을 준비합니다.
	 */
	class MaterialAssetImporter final : public AssetImporter<MaterialAsset>
	{
	public:
		explicit MaterialAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<MaterialAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
		DXGI_FORMAT      targetFormat;
	};

	inline MaterialAssetImporter::MaterialAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<MaterialAsset>(owner)
		, device(gpuDevice)
		, targetFormat(DXGI_FORMAT_R8G8B8A8_UNORM)
	{
	}
}

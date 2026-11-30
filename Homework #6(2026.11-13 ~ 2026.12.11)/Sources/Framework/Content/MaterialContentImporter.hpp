#pragma once

#include <dxgi.h>

#include "../Core/Common.hpp"

#include "ContentImporter.hpp"
#include "MaterialContent.hpp"

namespace TUK
{
	class ContentSubsystem;
	class GPUDevice;

	class MaterialContentImporter final : public ContentImporter<MaterialContent>
	{
	public:
		explicit MaterialContentImporter(
			ContentSubsystem* owner,
			const GPUDevice& device) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<MaterialContent>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
		DXGI_FORMAT targetFormat;
	};

	inline MaterialContentImporter::MaterialContentImporter(
		ContentSubsystem* owner,
		const GPUDevice& device) noexcept
		: ContentImporter<MaterialContent>(owner)
		, device(device)
		, targetFormat(DXGI_FORMAT_R8G8B8A8_UNORM)
	{
	}
}

#pragma once

#include "ContentImporter.hpp"
#include "CubemapContent.hpp"

namespace TUK
{
	class ContentSubsystem;
	class GPUDevice;

	class CubemapContentImporter final : public ContentImporter<CubemapContent>
	{
	public:
		explicit CubemapContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<CubemapContent>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
	};

	inline CubemapContentImporter::CubemapContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept
		: ContentImporter<CubemapContent>(owner)
		, device(device)
	{
	}
}

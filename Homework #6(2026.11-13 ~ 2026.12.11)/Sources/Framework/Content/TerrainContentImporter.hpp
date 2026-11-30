#pragma once

#include "../Core/Common.hpp"

#include "ContentImporter.hpp"
#include "TerrainContent.hpp"

namespace TUK
{
	class ContentSubsystem;
	class GPUDevice;

	class TerrainContentImporter final : public ContentImporter<TerrainContent>
	{
	public:
		explicit TerrainContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<TerrainContent>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
	};

	inline TerrainContentImporter::TerrainContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept
		: ContentImporter<TerrainContent>(owner)
		, device(device)
	{
	}
}

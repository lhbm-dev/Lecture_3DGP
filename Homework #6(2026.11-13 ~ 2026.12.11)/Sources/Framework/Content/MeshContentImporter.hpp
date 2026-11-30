#pragma once

#include "../Core/Common.hpp"

#include "ContentImporter.hpp"
#include "MeshContent.hpp"

namespace TUK
{
	class ContentSubsystem;
	class GPUDevice;

	class MeshContentImporter final : public ContentImporter<MeshContent>
	{
	public:
		explicit MeshContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<MeshContent>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
	};

	inline MeshContentImporter::MeshContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept
		: ContentImporter<MeshContent>(owner)
		, device(device)
	{
	}
}

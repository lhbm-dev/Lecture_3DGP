#pragma once

#include "ContentImporter.hpp"
#include "TextureContent.hpp"

namespace TUK
{
	class ContentSubsystem;
	class GPUDevice;

	class TextureContentImporter final : public ContentImporter<TextureContent>
	{
	public:
		explicit TextureContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept;

		[[nodiscard]] std::expected<std::unique_ptr<TextureContent>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		const GPUDevice& device;
	};

	inline TextureContentImporter::TextureContentImporter(ContentSubsystem* owner, const GPUDevice& device) noexcept
		: ContentImporter<TextureContent>(owner)
		, device(device)
	{
	}
}

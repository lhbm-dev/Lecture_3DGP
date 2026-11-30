#pragma once

#include "ContentImporter.hpp"
#include "BitmapFontContent.hpp"

namespace TUK
{
	class BitmapFontContentImporter final : public ContentImporter<BitmapFontContent>
	{
	public:
		explicit BitmapFontContentImporter(ContentSubsystem* owner) noexcept;
		[[nodiscard]] std::expected<std::unique_ptr<BitmapFontContent>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline BitmapFontContentImporter::BitmapFontContentImporter(ContentSubsystem* owner) noexcept
		: ContentImporter<BitmapFontContent>(owner)
	{
	}
}

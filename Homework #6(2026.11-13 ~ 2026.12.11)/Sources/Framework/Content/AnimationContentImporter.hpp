#pragma once

#include "ContentImporter.hpp"
#include "AnimationContent.hpp"

namespace TUK
{
	class AnimationContentImporter final : public ContentImporter<AnimationContent>
	{
	public:
		explicit AnimationContentImporter(ContentSubsystem* owner) noexcept;
		[[nodiscard]] std::expected<std::unique_ptr<AnimationContent>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline AnimationContentImporter::AnimationContentImporter(ContentSubsystem* owner) noexcept
		: ContentImporter<AnimationContent>(owner)
	{
	}
}

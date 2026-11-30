#pragma once

#include "../Core/Common.hpp"

#include "Content.hpp"

namespace TUK
{
	class ContentSubsystem;

	template <std::derived_from<Content> TContent = Content>
	class ContentImporter;

	template <>
	class ContentImporter<Content>
	{
	public:
		explicit ContentImporter(ContentSubsystem* owner) noexcept;
		virtual ~ContentImporter() noexcept = default;

		ContentImporter(const ContentImporter&) noexcept = delete;
		ContentImporter& operator=(const ContentImporter&) noexcept = delete;

		ContentImporter(ContentImporter&&) noexcept = delete;
		ContentImporter& operator=(ContentImporter&&) noexcept = delete;

		[[nodiscard]] ContentSubsystem* GetOwner() const noexcept;

	private:
		ContentSubsystem* owner = nullptr;
	};

	template <std::derived_from<Content> TContent>
	class ContentImporter : public ContentImporter<>
	{
	public:
		using ContentImporter<>::ContentImporter;

		[[nodiscard]] virtual std::expected<std::unique_ptr<TContent>, std::string> Import(
			const std::filesystem::path& path) const = 0;
	};

	inline ContentImporter<Content>::ContentImporter(ContentSubsystem* owner) noexcept
		: owner(owner)
	{
		ASSERT_FMT(owner, "에셋 임포터 소유자가 nullptr입니다.");
	}

	inline ContentSubsystem* ContentImporter<Content>::GetOwner() const noexcept
	{
		return owner;
	}
}

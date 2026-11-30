#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	class Content
	{
	public:
		explicit Content(std::filesystem::path path) noexcept;
		virtual ~Content() noexcept = default;

		Content(const Content&) = delete;
		Content& operator=(const Content&) = delete;

		Content(Content&&) = delete;
		Content& operator=(Content&&) = delete;

		[[nodiscard]] std::string_view GetName() const noexcept;
		[[nodiscard]] const std::filesystem::path& GetPath() const noexcept;

	private:
		std::string name;
		std::filesystem::path path;
	};

	inline Content::Content(std::filesystem::path path) noexcept
		: name(path.stem().string())
		, path(std::move(path))
	{
	}

	inline std::string_view Content::GetName() const noexcept
	{
		return name;
	}

	inline const std::filesystem::path& Content::GetPath() const noexcept
	{
		return path;
	}
}

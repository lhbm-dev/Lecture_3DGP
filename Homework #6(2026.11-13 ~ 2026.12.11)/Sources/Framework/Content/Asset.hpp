#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class Asset
	 * @brief 로드된 에셋의 원본 경로와 이름을 보관합니다.
	 */
	class Asset
	{
	public:
		explicit Asset(std::filesystem::path sourcePath) noexcept;
		virtual ~Asset() noexcept = default;

		Asset(const Asset&) = delete;
		Asset& operator=(const Asset&) = delete;

		Asset(Asset&&) = delete;
		Asset& operator=(Asset&&) = delete;

		[[nodiscard]] std::string_view             GetName() const noexcept;
		[[nodiscard]] const std::filesystem::path& GetPath() const noexcept;

	private:
		std::string           name;
		std::filesystem::path path;
	};

	inline Asset::Asset(std::filesystem::path sourcePath) noexcept
		: name(sourcePath.stem().string())
		, path(std::move(sourcePath))
	{
	}

	inline std::string_view Asset::GetName() const noexcept
	{
		return name;
	}

	inline const std::filesystem::path& Asset::GetPath() const noexcept
	{
		return path;
	}
}

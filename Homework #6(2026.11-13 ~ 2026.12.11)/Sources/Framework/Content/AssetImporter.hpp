#pragma once

#include "../Core/Common.hpp"

#include "Asset.hpp"

namespace TUK
{
	class AssetSubsystem;

	template <std::derived_from<Asset> TAsset = Asset>
	class AssetImporter;

	/**
	 * @class AssetImporter<Asset>
	 * @brief 임포터가 자신의 에셋 서브시스템에 접근할 수 있게 합니다.
	 */
	template <>
	class AssetImporter<Asset>
	{
	public:
		explicit AssetImporter(AssetSubsystem* owningSubsystem) noexcept;
		virtual ~AssetImporter() noexcept = default;

		AssetImporter(const AssetImporter&) noexcept = delete;
		AssetImporter& operator=(const AssetImporter&) noexcept = delete;

		AssetImporter(AssetImporter&&) noexcept = delete;
		AssetImporter& operator=(AssetImporter&&) noexcept = delete;

		[[nodiscard]] AssetSubsystem* GetOwner() const noexcept;

	private:
		AssetSubsystem* owner = nullptr;
	};

	/**
	 * @class AssetImporter
	 * @brief 에셋 타입별 파일 읽기 계약과 소유 서브시스템 접근을 제공합니다.
	 */
	template <std::derived_from<Asset> TAsset>
	class AssetImporter : public AssetImporter<>
	{
	public:
		using AssetImporter<>::AssetImporter;

		[[nodiscard]] virtual std::expected<std::unique_ptr<TAsset>, std::string> Import(
			const std::filesystem::path& path) const = 0;
	};

	inline AssetImporter<Asset>::AssetImporter(AssetSubsystem* owningSubsystem) noexcept
		: owner(owningSubsystem)
	{
		ASSERT_FMT(owningSubsystem, "에셋 임포터 소유자가 nullptr입니다.");
	}

	inline AssetSubsystem* AssetImporter<Asset>::GetOwner() const noexcept
	{
		return owner;
	}
}

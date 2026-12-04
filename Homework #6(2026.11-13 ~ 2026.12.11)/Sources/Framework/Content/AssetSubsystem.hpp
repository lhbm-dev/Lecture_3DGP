#pragma once

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

#include "Asset.hpp"
#include "AssetImporter.hpp"

namespace TUK
{
	class MaterialAsset;
	class World;

	/**
	 * @class AssetSubsystem
	 * @brief 타입별 임포터와 경로별 로드 캐시를 관리합니다.
	 */
	class AssetSubsystem : public AppSubsystem
	{
	public:
		AssetSubsystem() noexcept;

		template <std::derived_from<AssetImporter<>> TAssetImporter, class... TArgs>
		void AddImporter(TArgs&&... args);

		/**
		 * @brief 정규화한 경로로 로드된 에셋을 재사용하거나 타입에 맞는 임포터로 읽습니다.
		 * @param[in] path 조회하거나 로드할 파일 경로
		 * @tparam TAsset 요청하는 에셋 타입
		 * @return 캐시에 보관된 에셋을 가리키는 비소유 포인터
		 * @retval nullptr 타입이 일치하지 않거나 로드할 수 없는 경우
		 */
		template <std::derived_from<Asset> TAsset>
		[[nodiscard]] const TAsset* LoadAsset(const std::filesystem::path& path);

		/**
		 * @brief 경로에 대응하는 에셋을 캐시에서 제거합니다.
		 * @param[in] path 해제할 에셋 경로
		 * @warning 캐시에서 반환했던 해당 에셋 포인터는 해제 뒤 사용할 수 없습니다.
		 */
		void UnloadAsset(const std::filesystem::path& path);
		void UnloadAllAsset() noexcept;

		void OnWorldEntered(const World* world);
		void OnWorldExited(const World* world);

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) override;
		void OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

	private:
		template <std::derived_from<Asset> TAsset>
		[[nodiscard]] const TAsset* FindLoadedAssetByPath(const std::filesystem::path& path) const noexcept;

		using AssetImporterList = std::vector<std::unique_ptr<AssetImporter<>>>;
		using AssetImporterDict = std::unordered_map<std::type_index, AssetImporter<>*>;

		using AssetList = std::vector<std::unique_ptr<Asset>>;
		using AssetDict = std::unordered_map<std::filesystem::path, const Asset*>;

		AssetImporterList assetImporters;
		AssetImporterDict assetImportersByType;

		AssetList assets;
		AssetDict assetByPath;
	};

	inline AssetSubsystem::AssetSubsystem() noexcept
		: AppSubsystem(10)
	{
	}

	template <std::derived_from<AssetImporter<>> TAssetImporter, class... TArgs>
	void AssetSubsystem::AddImporter(TArgs&&... args)
	{
		const auto getAssetType = []<class TImporter, std::derived_from<Asset> TAsset>(
									  std::expected<std::unique_ptr<TAsset>, std::string> (TImporter::*)(
										  const std::filesystem::path&) const) noexcept
		{
			return std::type_index(typeid(TAsset));
		};

		const std::type_index assetType = getAssetType(&TAssetImporter::Import);
		if (assetImportersByType.contains(assetType))
		{
			return;
		}

		auto             importer = std::make_unique<TAssetImporter>(this, std::forward<TArgs>(args)...);
		AssetImporter<>* pointer = importer.get();
		assetImporters.emplace_back(std::move(importer));
		assetImportersByType.emplace(assetType, pointer);
	}

	template <std::derived_from<Asset> TAsset>
	const TAsset* AssetSubsystem::FindLoadedAssetByPath(const std::filesystem::path& path) const noexcept
	{
		const auto cached = assetByPath.find(path.lexically_normal());
		if (cached == assetByPath.end())
		{
			return nullptr;
		}
		return dynamic_cast<const TAsset*>(cached->second);
	}

	template <std::derived_from<Asset> TAsset>
	const TAsset* AssetSubsystem::LoadAsset(const std::filesystem::path& path)
	{
		const std::filesystem::path normalizedPath = path.lexically_normal();
		if (const auto cached = assetByPath.find(normalizedPath); cached != assetByPath.end())
		{
			return dynamic_cast<const TAsset*>(cached->second);
		}

		const auto assetImporter = assetImportersByType.find(std::type_index(typeid(TAsset)));
		if (assetImporter == assetImportersByType.end())
		{
			return nullptr;
		}

		const auto* importer = static_cast<const AssetImporter<TAsset>*>(assetImporter->second);
		auto        importResult = importer->Import(normalizedPath);
		if (!importResult)
		{
			LOG_ERROR("에셋 로드에 실패했습니다: {}: {}", normalizedPath.generic_string(), importResult.error());
			return nullptr;
		}

		const TAsset* result = importResult->get();
		if (!result)
		{
			return nullptr;
		}

		assets.emplace_back(std::move(*importResult));
		assetByPath.emplace(normalizedPath, result);
		LOG_TRACE("에셋을 로드했습니다: {}", normalizedPath.generic_string());
		return result;
	}
}

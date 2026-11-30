#pragma once

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

#include "Content.hpp"
#include "ContentImporter.hpp"

namespace TUK
{
	class MaterialContent;
	class Scene;

	class ContentSubsystem : public AppSubsystem
	{
	public:
		ContentSubsystem() noexcept;

		template <std::derived_from<ContentImporter<>> TContentImporter, class... TArgs>
		void AddImporter(TArgs&&... args);

		template <std::derived_from<Content> TContent>
		[[nodiscard]] const TContent* LoadContent(const std::filesystem::path& path);

		void UnloadContent(const std::filesystem::path& path);
		void UnloadAllContent() noexcept;

		void OnSceneEntered(const Scene* scene);
		void OnSceneExited(const Scene* scene);

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) override;
		void OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

	private:
		template <std::derived_from<Content> TContent>
		[[nodiscard]] const TContent* GetLoadedContent(const std::filesystem::path& path) const noexcept;

		using ContentImporterList = std::vector<std::unique_ptr<ContentImporter<>>>;
		using ContentImporterDict = std::unordered_map<std::type_index, ContentImporter<>*>;

		using ContentList = std::vector<std::unique_ptr<Content>>;
		using ContentDict = std::unordered_map<std::filesystem::path, const Content*>;

		ContentImporterList contentImporters;
		ContentImporterDict contentImportersByType;

		ContentList content;
		ContentDict contentByPath;
	};

	inline ContentSubsystem::ContentSubsystem() noexcept
		: AppSubsystem(10)
	{
	}

	template <std::derived_from<ContentImporter<>> TContentImporter, class... TArgs>
	void ContentSubsystem::AddImporter(TArgs&&... args)
	{
		const auto getContentType = []<class TImporter, std::derived_from<Content> TContent>(
										std::expected<std::unique_ptr<TContent>, std::string> (TImporter::*)(
											const std::filesystem::path&) const) noexcept
		{
			return std::type_index(typeid(TContent));
		};

		const std::type_index contentType = getContentType(&TContentImporter::Import);
		if (contentImportersByType.contains(contentType))
		{
			return;
		}

		auto importer = std::make_unique<TContentImporter>(this, std::forward<TArgs>(args)...);
		ContentImporter<>* pointer = importer.get();
		contentImporters.emplace_back(std::move(importer));
		contentImportersByType.emplace(contentType, pointer);
	}

	template <std::derived_from<Content> TContent>
	const TContent* ContentSubsystem::GetLoadedContent(const std::filesystem::path& path) const noexcept
	{
		const auto cached = contentByPath.find(path.lexically_normal());
		if (cached == contentByPath.end())
		{
			return nullptr;
		}
		return dynamic_cast<const TContent*>(cached->second);
	}

	template <std::derived_from<Content> TContent>
	const TContent* ContentSubsystem::LoadContent(const std::filesystem::path& path)
	{
		const std::filesystem::path normalizedPath = path.lexically_normal();
		if (const auto cached = contentByPath.find(normalizedPath); cached != contentByPath.end())
		{
			return dynamic_cast<const TContent*>(cached->second);
		}

		const auto contentImporter = contentImportersByType.find(std::type_index(typeid(TContent)));
		if (contentImporter == contentImportersByType.end())
		{
			return nullptr;
		}

		const auto* importer = static_cast<const ContentImporter<TContent>*>(contentImporter->second);
		auto importResult = importer->Import(normalizedPath);
		if (!importResult)
		{
			LOG_ERROR("에셋 로드에 실패했습니다: {}: {}", normalizedPath.generic_string(), importResult.error());
			return nullptr;
		}

		const TContent* result = importResult->get();
		if (!result)
		{
			return nullptr;
		}

		content.emplace_back(std::move(*importResult));
		contentByPath.emplace(normalizedPath, result);
		LOG_TRACE("에셋을 로드했습니다: {}", normalizedPath.generic_string());
		return result;
	}
}

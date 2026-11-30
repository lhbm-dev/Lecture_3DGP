#include "Precompiled.hpp"
#include "ContentSubsystem.hpp"

namespace TUK
{
	void ContentSubsystem::UnloadContent(const std::filesystem::path& path)
	{
		const std::filesystem::path normalizedPath = path.lexically_normal();
		const auto cached = contentByPath.find(normalizedPath);
		if (cached == contentByPath.end())
		{
			return;
		}

		const Content* target = cached->second;
		contentByPath.erase(cached);
		std::erase_if(
			content,
			[target](const std::unique_ptr<Content>& content)
		{
			return content.get() == target;
		});
		LOG_TRACE("에셋을 해제했습니다: {}", normalizedPath.generic_string());
	}

	void ContentSubsystem::UnloadAllContent() noexcept
	{
		for (const auto& [path, content] : contentByPath)
		{
			LOG_TRACE("에셋을 해제했습니다: {}", path.generic_string());
		}

		contentByPath.clear();
		content.clear();
	}

	void ContentSubsystem::OnSceneEntered([[maybe_unused]] const Scene* scene)
	{
	}

	void ContentSubsystem::OnSceneExited([[maybe_unused]] const Scene* scene)
	{
		UnloadAllContent();
	}

	SystemStatus ContentSubsystem::OnStartup([[maybe_unused]] SystemContext& systemContext)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus ContentSubsystem::OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus ContentSubsystem::OnFixedUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus ContentSubsystem::OnUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus ContentSubsystem::OnLateUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		return SystemStatus::CONTINUE;
	}

	void ContentSubsystem::OnShutdown([[maybe_unused]] SystemContext& systemContext)
	{
		UnloadAllContent();
		contentImportersByType.clear();
		contentImporters.clear();
	}
}

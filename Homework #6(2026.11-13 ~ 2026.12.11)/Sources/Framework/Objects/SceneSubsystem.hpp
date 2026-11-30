#pragma once

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

namespace TUK
{
	class GPUCommandBuffer;
	class Scene;

	class SceneSubsystem : public AppSubsystem
	{
	public:
		SceneSubsystem() noexcept;
		~SceneSubsystem() noexcept override;

		Scene* AddScene(std::unique_ptr<Scene> scene);
		void ExitScene();

		[[nodiscard]] bool RequestSceneChange(Scene* targetScene) noexcept;

		[[nodiscard]] Delegate<Scene*>& OnEnterScene() noexcept;
		[[nodiscard]] Delegate<Scene*>& OnExitScene() noexcept;

		[[nodiscard]] Scene* GetCurrentScene() noexcept;
		[[nodiscard]] const Scene* GetCurrentScene() const noexcept;

		void PreRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void Render(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void PostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) override;
		void OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

	private:
		void ExitCurrentScene();
		void NotifyIfSceneExited(Scene* scene);

		std::vector<std::unique_ptr<Scene>> scenes;
		Scene* currentScene = nullptr;
		Scene* nextScene = nullptr;

		Delegate<Scene*> onEnterScene;
		Delegate<Scene*> onExitScene;
	};

	inline SceneSubsystem::SceneSubsystem() noexcept
		: AppSubsystem(20)
		, scenes()
	{
	}

	inline Delegate<Scene*>& SceneSubsystem::OnEnterScene() noexcept
	{
		return onEnterScene;
	}

	inline Delegate<Scene*>& SceneSubsystem::OnExitScene() noexcept
	{
		return onExitScene;
	}

	inline Scene* SceneSubsystem::GetCurrentScene() noexcept
	{
		return currentScene;
	}

	inline const Scene* SceneSubsystem::GetCurrentScene() const noexcept
	{
		return currentScene;
	}
}

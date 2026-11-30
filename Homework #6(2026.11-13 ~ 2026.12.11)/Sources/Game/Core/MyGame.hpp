#pragma once

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Content.hpp"

#include "SceneManager.hpp"

class MyGame : public TUK::App
{
public:
	using App::App;

	TUK::SystemStatus Startup(TUK::SystemContext& systemContext) override;
	TUK::SystemStatus Routine(TUK::SystemContext& systemContext) override;
	void Shutdown(TUK::SystemContext& systemContext) override;

	[[nodiscard]] SceneManager& GetSceneManager() noexcept;

private:
	SceneManager sceneManager;
	TUK::Delegate<const TUK::Event&>::ListenerId inputActivationListenerId = 0;
	TUK::Delegate<const TUK::Event&>::ListenerId inputDisplayCreateListenerId = 0;
	TUK::Delegate<const TUK::Event&>::ListenerId inputDisplayCloseListenerId = 0;
	TUK::Delegate<const TUK::Event&>::ListenerId inputDisplayFocusListenerId = 0;
	TUK::Delegate<TUK::SystemContext&, TUK::GPUCommandBuffer&>::ListenerId renderSceneListenerId = 0;

	void OnInputSubsystemAdded(TUK::InputSubsystem* subsystem);
	void OnInputSubsystemRemoved(TUK::InputSubsystem* subsystem);
	void OnSceneSubsystemAdded(TUK::SceneSubsystem* subsystem);
	void OnSceneSubsystemRemoved(TUK::SceneSubsystem* subsystem);
	void OnContentSubsystemAdded(TUK::ContentSubsystem* subsystem);

	TUK::EventSubsystem* eventSubsystem = nullptr;
	TUK::DisplaySubsystem* displaySubsystem = nullptr;
	TUK::RenderSubsystem* renderSubsystem = nullptr;
	TUK::SceneSubsystem* sceneSubsystem = nullptr;
	TUK::InputSubsystem* inputSubsystem = nullptr;
	TUK::ContentSubsystem* contentSubsystem = nullptr;
};

inline SceneManager& MyGame::GetSceneManager() noexcept
{
	return sceneManager;
}

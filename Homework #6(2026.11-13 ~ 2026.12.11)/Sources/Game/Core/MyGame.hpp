#pragma once

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Content.hpp"

class MyGame : public TUK::App
{
public:
	using App::App;

	TUK::SystemStatus Startup() override;
	TUK::SystemStatus Routine() override;
	void Shutdown() override;

private:
	void OnInputSubsystemAdded(TUK::InputSubsystem* subsystem);
	void OnInputSubsystemRemoved(TUK::InputSubsystem* subsystem);
	void OnSceneSubsystemAdded(TUK::SceneSubsystem* subsystem);
	void OnSceneSubsystemRemoved(TUK::SceneSubsystem* subsystem);
	void OnContentSubsystemAdded(TUK::ContentSubsystem* subsystem);
	void OnContentSubsystemRemoved(TUK::ContentSubsystem* subsystem);

	TUK::EventSubsystem* eventSubsystem = nullptr;
	TUK::DisplaySubsystem* displaySubsystem = nullptr;
	TUK::RenderSubsystem* renderSubsystem = nullptr;
	TUK::SceneSubsystem* sceneSubsystem = nullptr;
	TUK::InputSubsystem* inputSubsystem = nullptr;
	TUK::ContentSubsystem* contentSubsystem = nullptr;
};

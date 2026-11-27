#pragma once

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

class MyEngine : public TUK::Engine
{
public:
	using Engine::Engine;

	TUK::SystemStatus Startup() override;

private:
	void OnRenderSubsystemAdded(TUK::RenderSubsystem* subsystem);

	TUK::DisplaySubsystem* displaySubsystem = nullptr;
	TUK::RenderSubsystem* renderSubsystem = nullptr;
	TUK::EventSubsystem* eventSubsystem = nullptr;
};

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

/**
 * @class MyEngine
 * @brief 6차 과제 실행에 필요한 플랫폼 및 렌더링 서브시스템을 구성합니다.
 */
class MyEngine : public TUK::Engine
{
public:
	using Engine::Engine;

	TUK::SystemStatus Startup(TUK::SystemContext& systemContext) override;

private:
	void OnRenderSubsystemAdded(TUK::RenderSubsystem* subsystem);

	TUK::DisplaySubsystem* displaySubsystem = nullptr;
	TUK::RenderSubsystem*  renderSubsystem = nullptr;
	TUK::EventSubsystem*   eventSubsystem = nullptr;
};

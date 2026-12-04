/**
 * @file
 * @brief 과제에서 사용할 시간, 창, 이벤트와 렌더링 서브시스템을 엔진에 추가합니다.
 */

#include "Precompiled.hpp"
#include "MyEngine.hpp"

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

SystemStatus MyEngine::Startup(SystemContext& systemContext)
{
	OnSubsystemAdded<RenderSubsystem>(this, &MyEngine::OnRenderSubsystemAdded);

	AddSubsystem<TimeSubsystem>();

	displaySubsystem = AddSubsystem<DisplaySubsystem>();
	if (!displaySubsystem)
	{
		LOG_ERROR("디스플레이 서브시스템을 추가하지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	eventSubsystem = AddSubsystem<EventSubsystem>();
	if (!eventSubsystem)
	{
		LOG_ERROR("이벤트 서브시스템을 추가하지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	renderSubsystem = AddSubsystem<RenderSubsystem>();
	if (!renderSubsystem)
	{
		LOG_ERROR("렌더링 서브시스템을 추가하지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	return Engine::Startup(systemContext);
}

void MyEngine::OnRenderSubsystemAdded(RenderSubsystem* subsystem)
{
	ASSERT_FMT(eventSubsystem, "이벤트 서브시스템이 nullptr입니다.");

	eventSubsystem->AddListener<DisplayCreateEvent>(subsystem, &RenderSubsystem::OnDisplayCreate);
	eventSubsystem->AddListener<DisplayCloseEvent>(subsystem, &RenderSubsystem::OnDisplayClose);
}

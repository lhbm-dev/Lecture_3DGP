/**
 * @file
 * @brief 앱 갱신 단계 순서와 시간 서브시스템에 따른 고정 스텝 반복을 구현합니다.
 */

#include "Precompiled.hpp"

#include "SystemContext.hpp"
#include "App.hpp"

#include "Engine.hpp"

#include "../Platform/TimeSubsystem.hpp"

namespace TUK
{
	SystemStatus App::Startup(SystemContext& systemContext)
	{
		return System::Startup(systemContext);
	}

	SystemStatus App::Routine(SystemContext& systemContext)
	{
		if (SystemStatus status = EarlyUpdate(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (TimeSubsystem* timeSubsystem = systemContext.GetEngineSubsystem<TimeSubsystem>())
		{
			while (timeSubsystem->ShouldFixedStep())
			{
				if (SystemStatus status = FixedUpdate(systemContext); status != SystemStatus::CONTINUE)
				{
					return status;
				}
			}
		}
		else if (SystemStatus status = FixedUpdate(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = Update(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = LateUpdate(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		return SystemStatus::CONTINUE;
	}

	void App::Shutdown(SystemContext& systemContext)
	{
		System::Shutdown(systemContext);
	}

	SystemStatus App::EarlyUpdate(SystemContext& systemContext)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnEarlyUpdate(systemContext); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::FixedUpdate(SystemContext& systemContext)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnFixedUpdate(systemContext); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::Update(SystemContext& systemContext)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnUpdate(systemContext); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::LateUpdate(SystemContext& systemContext)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnLateUpdate(systemContext); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}
}

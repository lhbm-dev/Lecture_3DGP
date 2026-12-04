/**
 * @file
 * @brief 엔진과 앱의 시작·프레임 실행·종료 순서를 구현합니다.
 */

#include "Precompiled.hpp"

#include "SystemContext.hpp"
#include "Engine.hpp"

#include "App.hpp"

namespace TUK
{
	i32 Engine::Run(App* target)
	{
		ASSERT_FMT(target, "실행할 App이 nullptr입니다.");

		app = target;
		SystemContext systemContext(*this, *app);

		if (const SystemStatus status = Startup(systemContext); status != SystemStatus::CONTINUE)
		{
			Shutdown(systemContext);
			app = nullptr;
			return std::to_underlying(status);
		}

		if (const SystemStatus status = app->Startup(systemContext); status != SystemStatus::CONTINUE)
		{
			app->Shutdown(systemContext);
			Shutdown(systemContext);
			app = nullptr;
			return std::to_underlying(status);
		}

		while (true)
		{
			if (SystemStatus status = Routine(systemContext); status != SystemStatus::CONTINUE)
			{
				app->Shutdown(systemContext);
				Shutdown(systemContext);

				app = nullptr;
				return std::to_underlying(status);
			}
		}

		std::unreachable();
	}

	SystemStatus Engine::Startup(SystemContext& systemContext)
	{
		return System::Startup(systemContext);
	}

	SystemStatus Engine::Routine(SystemContext& systemContext)
	{
		if (SystemStatus status = PreTick(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = Tick(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = app->Routine(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = PostTick(systemContext); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		return SystemStatus::CONTINUE;
	}

	void Engine::Shutdown(SystemContext& systemContext)
	{
		System::Shutdown(systemContext);
	}

	SystemStatus Engine::PreTick(SystemContext& systemContext)
	{
		for (EngineSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnPreTick(systemContext); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus Engine::Tick(SystemContext& systemContext)
	{
		for (EngineSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnTick(systemContext); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus Engine::PostTick(SystemContext& systemContext)
	{
		for (EngineSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnPostTick(systemContext); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}
}

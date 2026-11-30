#include "Precompiled.hpp"
#include "EventSubsystem.hpp"

namespace TUK
{
	SystemStatus EventSubsystem::OnStartup([[maybe_unused]] SystemContext& systemContext)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnPreTick([[maybe_unused]] SystemContext& systemContext)
	{
		MSG message{};
		while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
		{
			if (message.message == WM_QUIT)
			{
				return SystemStatus::SUCCESS;
			}

			TranslateMessage(&message);
			DispatchMessage(&message);
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnTick([[maybe_unused]] SystemContext& systemContext)
	{
		readBuffer.swap(writeBuffer);

		for (const Action<>& action : readBuffer)
		{
			if (action)
			{
				action();
			}
		}

		readBuffer.clear();
		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnPostTick([[maybe_unused]] SystemContext& systemContext)
	{
		return SystemStatus::CONTINUE;
	}

	void EventSubsystem::OnShutdown([[maybe_unused]] SystemContext& systemContext)
	{
		writeBuffer.clear();
		readBuffer.clear();
		for (auto& [type, delegate] : listeners)
		{
			delegate.Clear();
		}
		listeners.clear();
	}
}

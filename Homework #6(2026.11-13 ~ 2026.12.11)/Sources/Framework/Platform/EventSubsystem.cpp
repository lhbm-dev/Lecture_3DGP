/**
 * @file
 * @brief Win32 메시지를 처리하고 두 버퍼를 교대해 지연 이벤트를 전달합니다.
 */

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

		for (const Event& event : readBuffer)
		{
			std::visit(
				[this](const auto& value)
			{
				DispatchEvent(value);
			},
				event);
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
		std::apply(
			[](auto&... eventListeners)
		{
			(eventListeners.Clear(), ...);
		},
			listeners);
	}
}

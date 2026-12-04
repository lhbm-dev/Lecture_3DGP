#include "Precompiled.hpp"
#include "InputSubsystem.hpp"

#include "Display.hpp"

namespace TUK::Framework
{
	SystemStatus InputSubsystem::OnStartup()
	{
		return SystemStatus::CONTINUE;
	}

	Vector2D<i32> InputSubsystem::GetClientSize() const noexcept
	{
		RECT size{};
		if (activeDisplay && GetClientRect(activeDisplay->GetHWND(), &size))
		{
			return { static_cast<i32>(size.right - size.left), static_cast<i32>(size.bottom - size.top) };
		}
		return {};
	}

	SystemStatus InputSubsystem::OnEarlyUpdate()
	{
		const auto it = providers.find(activeDisplay);
		if (it == providers.end())
		{
			return SystemStatus::CONTINUE;
		}

		InputProvider& provider = it->second;
		if (GetForegroundWindow() != activeDisplay->GetHWND())
		{
			provider.Reset();
			hasMouseHistory = false;
			return SystemStatus::CONTINUE;
		}

		provider.Update();
		PollKeyboard(provider);
		PollMouse(provider);

		return SystemStatus::CONTINUE;
	}

	SystemStatus InputSubsystem::OnFixedUpdate()
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus InputSubsystem::OnUpdate()
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus InputSubsystem::OnLateUpdate()
	{
		return SystemStatus::CONTINUE;
	}

	void InputSubsystem::OnShutdown()
	{
		activeDisplay = nullptr;
		providers.clear();
		hasMouseHistory = false;
	}

	void InputSubsystem::AddProvider(const Display& display)
	{
		providers.try_emplace(&display);
		if (display.GetHWND() == GetFocus())
		{
			activeDisplay = &display;
			hasMouseHistory = false;
		}
	}

	void InputSubsystem::RemoveProvider(const Display& display)
	{
		if (activeDisplay == &display)
		{
			activeDisplay = nullptr;
			hasMouseHistory = false;
		}
		providers.erase(&display);
	}

	void InputSubsystem::OnCreate(const DisplayCreateEvent& event)
	{
		AddProvider(event.display);
	}

	void InputSubsystem::OnClose(const DisplayCloseEvent& event)
	{
		RemoveProvider(event.display);
	}

	void InputSubsystem::OnFocus(const DisplayFocusEvent& event)
	{
		const auto it = providers.find(&event.display);
		if (it == providers.end())
		{
			return;
		}

		it->second.Reset();
		hasMouseHistory = false;

		if (!event.isFocused)
		{
			if (activeDisplay == &event.display)
			{
				activeDisplay = nullptr;
			}
			return;
		}

		if (const auto previous = providers.find(activeDisplay); previous != providers.end())
		{
			previous->second.Reset();
		}

		activeDisplay = &event.display;
	}

	void InputSubsystem::OnActivation(const InputActivationEvent& event)
	{
		if (!event.isActive)
		{
			for (InputProvider& provider : providers | std::views::values)
			{
				provider.Reset();
			}
			hasMouseHistory = false;
		}
	}

	void InputSubsystem::PollKeyboard(InputProvider& provider) noexcept
	{
		for (int key = 8; key < 256; ++key)
		{
			provider.SetKey(static_cast<KeyCode>(key), (GetAsyncKeyState(key) & 0x8000) != 0);
		}
	}

	void InputSubsystem::PollMouse(InputProvider& provider) noexcept
	{
		POINT cursor{};
		if (GetCursorPos(&cursor) && ScreenToClient(activeDisplay->GetHWND(), &cursor))
		{
			const Vector2D<i32> current(static_cast<i32>(cursor.x), static_cast<i32>(cursor.y));
			provider.SetMousePosition(current);
			if (hasMouseHistory)
			{
				provider.AddMousePositionDelta(current - lastMousePosition);
			}
			lastMousePosition = current;
			hasMouseHistory = true;
		}
		else
		{
			hasMouseHistory = false;
		}
		provider.SetMouseButton(ButtonCode::LEFT, (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0);
		provider.SetMouseButton(ButtonCode::RIGHT, (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0);
		provider.SetMouseButton(ButtonCode::MIDDLE, (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0);
		provider.SetMouseButton(ButtonCode::X1, (GetAsyncKeyState(VK_XBUTTON1) & 0x8000) != 0);
		provider.SetMouseButton(ButtonCode::X2, (GetAsyncKeyState(VK_XBUTTON2) & 0x8000) != 0);
	}
}

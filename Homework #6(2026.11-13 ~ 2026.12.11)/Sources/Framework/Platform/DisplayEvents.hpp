#pragma once

#include "../Core/Common.hpp"

#include "../Math/Vector2D.hpp"

#include "Display.hpp"

namespace TUK
{
	struct DisplayCreateEvent
	{
		const Display* display = nullptr;
	};

	struct DisplayCloseEvent
	{
		const Display* display = nullptr;
	};

	struct DisplayDestroyEvent
	{
		Display::ID displayId{};
	};

	struct DisplayFocusEvent
	{
		const Display* display = nullptr;
		bool           isFocused = false;
	};

	struct DisplayMoveEvent
	{
		const Display* display = nullptr;
		Vector2D<i32>  position{ 0, 0 };
	};

	struct DisplayResizeEvent
	{
		const Display* display = nullptr;
		Vector2D<i32>  size{ 0, 0 };
	};
}

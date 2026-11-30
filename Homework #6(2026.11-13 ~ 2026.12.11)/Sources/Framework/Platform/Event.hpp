#pragma once

#include <concepts>
#include <variant>

#include "DisplayEvents.hpp"
#include "InputEvents.hpp"

namespace TUK
{
	using Event = std::variant<
		DisplayCreateEvent,
		DisplayCloseEvent,
		DisplayDestroyEvent,
		DisplayFocusEvent,
		DisplayMoveEvent,
		DisplayResizeEvent,
		InputActivationEvent>;

	template <class TEvent>
	concept EventType = []<class... TEvents>(const std::variant<TEvents...>*)
	{
		return (std::same_as<TEvent, TEvents> || ...);
	}(static_cast<const Event*>(nullptr));
}

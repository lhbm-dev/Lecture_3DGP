#pragma once

#include "Event.hpp"

namespace TUK
{
	struct InputActivationEvent : Event
	{
		bool isActive = false;
	};
}

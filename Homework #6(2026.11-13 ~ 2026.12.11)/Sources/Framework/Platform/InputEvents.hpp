#pragma once

namespace TUK
{
	class Display;

	struct InputActivationEvent
	{
		const Display* display = nullptr;
		bool           isActive = false;
	};
}

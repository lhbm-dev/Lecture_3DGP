#pragma once

#include "Common.hpp"
#include "Subsystem.hpp"

namespace TUK
{
	class AppSubsystem : public Subsystem
	{
	public:
		using Subsystem::Subsystem;

		virtual SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
	};
}

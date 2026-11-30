#pragma once

#include "Common.hpp"
#include "Subsystem.hpp"

namespace TUK
{
	class EngineSubsystem : public Subsystem
	{
	public:
		using Subsystem::Subsystem;

		virtual SystemStatus OnPreTick([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnTick([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnPostTick([[maybe_unused]] SystemContext& systemContext) = 0;
	};
}

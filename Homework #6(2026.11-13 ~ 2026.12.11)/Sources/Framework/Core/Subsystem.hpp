#pragma once

#include "Common.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	class SystemContext;

	class Subsystem
	{
	public:
		explicit Subsystem(u8 updatePriority) noexcept;
		virtual ~Subsystem() noexcept = default;

		Subsystem(const Subsystem&) = delete;
		Subsystem& operator=(const Subsystem&) = delete;

		Subsystem(Subsystem&&) = delete;
		Subsystem& operator=(Subsystem&&) = delete;

		virtual SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual void         OnShutdown([[maybe_unused]] SystemContext& systemContext) = 0;

		[[nodiscard]] u8 GetPriority() const noexcept;

	private:
		u8 priority;
	};

	inline Subsystem::Subsystem(u8 updatePriority) noexcept
		: priority(updatePriority)
	{
	}

	inline u8 Subsystem::GetPriority() const noexcept
	{
		return priority;
	}
}

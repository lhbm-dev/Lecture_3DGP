#pragma once

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"

namespace Time
{
	void Initialize(const TUK::TimeSubsystem* subsystem) noexcept;
	void Release() noexcept;

	[[nodiscard]] const TUK::TimeSubsystem* GetSubsystem() noexcept;

	[[nodiscard]] TUK::f32 GetTimeScale() noexcept;

	[[nodiscard]] TUK::f32 GetDeltaTime() noexcept;
	[[nodiscard]] TUK::f32 GetUnscaledDeltaTime() noexcept;

	[[nodiscard]] TUK::f32 GetFixedDeltaTime() noexcept;
	[[nodiscard]] TUK::f32 GetUnscaledFixedDeltaTime() noexcept;
}

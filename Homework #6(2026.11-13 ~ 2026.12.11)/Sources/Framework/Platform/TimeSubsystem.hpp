#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/EngineSubsystem.hpp"

namespace TUK
{
	class App;

	/**
	 * @class TimeSubsystem
	 * @brief 프레임 시간, 시간 배율 및 고정 스텝 누적 시간을 제공합니다.
	 */
	class TimeSubsystem : public EngineSubsystem
	{
		friend class App;

	public:
		TimeSubsystem() noexcept;

		[[nodiscard]] f32 GetTotalTime() const noexcept;

		[[nodiscard]] f32 GetTimeScale() const noexcept;
		void              SetTimeScale(f32 value) noexcept;

		[[nodiscard]] u32 GetFixedStep() const noexcept;
		void              SetFixedStep(u32 value) noexcept;

		[[nodiscard]] f32 GetDeltaTime() const noexcept;
		[[nodiscard]] f32 GetUnscaledDeltaTime() const noexcept;

		[[nodiscard]] f32 GetFixedDeltaTime() const noexcept;
		[[nodiscard]] f32 GetUnscaledFixedDeltaTime() const noexcept;

		[[nodiscard]] u32 GetFrameCount() const noexcept;

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) noexcept override;
		SystemStatus OnPreTick([[maybe_unused]] SystemContext& systemContext) noexcept override;
		SystemStatus OnTick([[maybe_unused]] SystemContext& systemContext) noexcept override;
		SystemStatus OnPostTick([[maybe_unused]] SystemContext& systemContext) noexcept override;
		void         OnShutdown([[maybe_unused]] SystemContext& systemContext) noexcept override;

	private:
		/**
		 * @brief 고정 갱신이 가능하면 누적 시간에서 한 스텝을 소비합니다.
		 * @return 고정 갱신을 한 번 더 실행할 수 있는지 여부
		 */
		[[nodiscard]] bool ShouldFixedStep() noexcept;

		LARGE_INTEGER startTime{};
		LARGE_INTEGER previousTime{};

		f64 totalTime = 0.0;
		f64 secondsPerCount = 0.0;

		f64 deltaTime = 0.0;
		f32 timeScale = 1.0f;

		f64 fixedDeltaTime = 1.0 / 60.0;
		f64 fixedAccumulator = 0.0;

		u32 maxFixedStepsPerFrame = 5;
		u32 fixedSteps = 0;
		u32 frameCount = 0;
	};
}

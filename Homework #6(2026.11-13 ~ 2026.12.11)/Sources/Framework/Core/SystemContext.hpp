#pragma once

#include "App.hpp"
#include "Engine.hpp"

namespace TUK
{
	/**
	 * @class SystemContext
	 * @brief 한 번의 실행에 속한 엔진과 앱의 서브시스템에 접근할 수 있게 합니다.
	 */
	class SystemContext final
	{
	public:
		SystemContext(Engine& owningEngine, App& runningApp) noexcept;

		SystemContext(const SystemContext&) = delete;
		SystemContext& operator=(const SystemContext&) = delete;

		[[nodiscard]] Engine& GetEngine() const noexcept;
		[[nodiscard]] App&    GetApp() const noexcept;

		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetEngineSubsystem() const noexcept;

		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetAppSubsystem() const noexcept;

	private:
		Engine& engine;
		App&    app;
	};

	inline SystemContext::SystemContext(Engine& owningEngine, App& runningApp) noexcept
		: engine(owningEngine)
		, app(runningApp)
	{
	}

	inline Engine& SystemContext::GetEngine() const noexcept
	{
		return engine;
	}

	inline App& SystemContext::GetApp() const noexcept
	{
		return app;
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* SystemContext::GetEngineSubsystem() const noexcept
	{
		return engine.GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	TSubsystem* SystemContext::GetAppSubsystem() const noexcept
	{
		return app.GetSubsystem<TSubsystem>();
	}
}

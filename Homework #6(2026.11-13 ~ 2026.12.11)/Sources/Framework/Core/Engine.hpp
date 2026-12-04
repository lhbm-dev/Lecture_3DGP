#pragma once

#include "Common.hpp"

#include "System.hpp"
#include "EngineSubsystem.hpp"

namespace TUK
{
	class App;

	class Engine : public System<EngineSubsystem>
	{
	public:
		SystemStatus Startup(SystemContext& systemContext) override;
		SystemStatus Routine(SystemContext& systemContext) override;
		void         Shutdown(SystemContext& systemContext) override;

		template <std::derived_from<EngineSubsystem> TSubsystem>
		TSubsystem* AddSubsystem();

		template <std::derived_from<EngineSubsystem> TSubsystem>
		void RemoveSubsystem(SystemContext& systemContext);

		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem() noexcept;

		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const noexcept;

		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(Action<TSubsystem*> callback);

		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*));

		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(Action<TSubsystem*> callback);

		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(
			TObject* object,
			void (TObject::*method)(TSubsystem*));

		[[nodiscard]] i32 Run(App* target);

	private:
		SystemStatus PreTick(SystemContext& systemContext);
		SystemStatus Tick(SystemContext& systemContext);
		SystemStatus PostTick(SystemContext& systemContext);

		App* app;
	};

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* Engine::AddSubsystem()
	{
		return System::AddSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	void Engine::RemoveSubsystem(SystemContext& systemContext)
	{
		System::RemoveSubsystem<TSubsystem>(systemContext);
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* Engine::GetSubsystem() noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	const TSubsystem* Engine::GetSubsystem() const noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemAdded(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemAdded<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemAdded(
		TObject* object,
		void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemAdded<TSubsystem>(object, method);
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemRemoved(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemRemoved<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemRemoved(
		TObject* object,
		void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemRemoved<TSubsystem>(object, method);
	}
}

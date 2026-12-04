#pragma once

#include "Common.hpp"

#include "AppSubsystem.hpp"
#include "System.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class App
	 * @brief 게임 측 서브시스템과 프레임 갱신 순서를 관리합니다.
	 */
	class App : public System<AppSubsystem>
	{
	public:
		SystemStatus Startup(SystemContext& systemContext) override;
		SystemStatus Routine(SystemContext& systemContext) override;
		void         Shutdown(SystemContext& systemContext) override;

		template <std::derived_from<AppSubsystem> TSubsystem>
		TSubsystem* AddSubsystem();

		template <std::derived_from<AppSubsystem> TSubsystem>
		void RemoveSubsystem(SystemContext& systemContext);

		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem() noexcept;

		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const noexcept;

		template <std::derived_from<AppSubsystem> TSubsystem>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemAdded(Action<TSubsystem*> callback);

		template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*));

		template <std::derived_from<AppSubsystem> TSubsystem>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemRemoved(Action<TSubsystem*> callback);

		template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemRemoved(TObject* object, void (TObject::*method)(TSubsystem*));

	private:
		SystemStatus EarlyUpdate(SystemContext& systemContext);
		SystemStatus FixedUpdate(SystemContext& systemContext);
		SystemStatus Update(SystemContext& systemContext);
		SystemStatus LateUpdate(SystemContext& systemContext);
	};

	template <std::derived_from<AppSubsystem> TSubsystem>
	TSubsystem* App::AddSubsystem()
	{
		return System::AddSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	void App::RemoveSubsystem(SystemContext& systemContext)
	{
		System::RemoveSubsystem<TSubsystem>(systemContext);
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	TSubsystem* App::GetSubsystem() noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	const TSubsystem* App::GetSubsystem() const noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemAdded(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemAdded<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemAdded<TSubsystem>(object, method);
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemRemoved(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemRemoved<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemRemoved(TObject* object, void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemRemoved<TSubsystem>(object, method);
	}
}

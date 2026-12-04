#pragma once

#include <functional>
#include <tuple>
#include <utility>
#include <vector>

#include "../Core/Common.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "Event.hpp"

namespace TUK
{
	class EventSubsystem : public EngineSubsystem
	{
	public:
		using ListenerId = Delegate<>::ListenerId;

		explicit EventSubsystem() noexcept;

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnPreTick([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnTick([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnPostTick([[maybe_unused]] SystemContext& systemContext) override;
		void         OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

		template <EventType TEvent>
		void PushEvent(const TEvent& event);

		template <EventType TEvent, class... TArgs>
		requires std::constructible_from<TEvent, TArgs...> void PushEvent(TArgs&&... args);

		template <EventType TEvent>
		void DispatchEvent(const TEvent& event);

		template <EventType TEvent, class... TArgs>
		requires std::constructible_from<TEvent, TArgs...> void DispatchEvent(TArgs&&... args);

		template <EventType TEvent>
		ListenerId AddListener(Action<const TEvent&> callback);

		template <EventType TEvent, class TObject>
		ListenerId AddListener(TObject* object, void (TObject::*method)(const TEvent&));

		template <EventType TEvent>
		void RemoveListener(ListenerId id) noexcept;

	private:
		template <class... TEvents>
		static auto MakeListenerTuple(const std::variant<TEvents...>*) -> std::tuple<Delegate<const TEvents&>...>;

		decltype(MakeListenerTuple(static_cast<const Event*>(nullptr))) listeners;
		std::vector<Event>                                              writeBuffer;
		std::vector<Event>                                              readBuffer;
	};

	inline EventSubsystem::EventSubsystem() noexcept
		: EngineSubsystem(0)
	{
	}

	template <EventType TEvent>
	void EventSubsystem::PushEvent(const TEvent& event)
	{
		writeBuffer.emplace_back(std::in_place_type<TEvent>, event);
	}

	template <EventType TEvent, class... TArgs>
	requires std::constructible_from<TEvent, TArgs...> void EventSubsystem::PushEvent(TArgs&&... args)
	{
		writeBuffer.emplace_back(std::in_place_type<TEvent>, std::forward<TArgs>(args)...);
	}

	template <EventType TEvent>
	void EventSubsystem::DispatchEvent(const TEvent& event)
	{
		std::get<Delegate<const TEvent&>>(listeners).Broadcast(event);
	}

	template <EventType TEvent, class... TArgs>
	requires std::constructible_from<TEvent, TArgs...> void EventSubsystem::DispatchEvent(TArgs&&... args)
	{
		const TEvent event(std::forward<TArgs>(args)...);
		DispatchEvent(event);
	}

	template <EventType TEvent>
	EventSubsystem::ListenerId EventSubsystem::AddListener(Action<const TEvent&> callback)
	{
		return std::get<Delegate<const TEvent&>>(listeners).AddListener(std::move(callback));
	}

	template <EventType TEvent, class TObject>
	EventSubsystem::ListenerId EventSubsystem::AddListener(TObject* object, void (TObject::*method)(const TEvent&))
	{
		return AddListener<TEvent>(std::bind_front(method, object));
	}

	template <EventType TEvent>
	void EventSubsystem::RemoveListener(ListenerId id) noexcept
	{
		std::get<Delegate<const TEvent&>>(listeners).RemoveListener(id);
	}
}

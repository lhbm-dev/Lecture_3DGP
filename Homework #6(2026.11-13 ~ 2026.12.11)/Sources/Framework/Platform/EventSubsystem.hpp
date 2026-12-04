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
	/**
	 * @class EventSubsystem
	 * @brief 플랫폼 메시지와 지연 이벤트를 타입별 리스너에 전달합니다.
	 */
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

		/**
		 * @brief 이벤트 값을 지연 큐에 복사합니다. 전달 중 추가된 이벤트는 다음 틱에서 처리합니다.
		 * @tparam TEvent 큐가 지원하는 이벤트 구조체 타입
		 * @param[in] event 복사할 이벤트 페이로드
		 */
		template <EventType TEvent>
		void PushEvent(const TEvent& event);

		template <EventType TEvent, class... TArgs>
		requires std::constructible_from<TEvent, TArgs...> void PushEvent(TArgs&&... args);

		/**
		 * @brief 이벤트를 큐에 넣지 않고 해당 타입의 리스너를 동기 호출합니다.
		 * @tparam TEvent 디스패치할 이벤트 구조체 타입
		 * @param[in] event 즉시 전달할 이벤트 페이로드
		 */
		template <EventType TEvent>
		void DispatchEvent(const TEvent& event);

		template <EventType TEvent, class... TArgs>
		requires std::constructible_from<TEvent, TArgs...> void DispatchEvent(TArgs&&... args);

		template <EventType TEvent>
		ListenerId AddListener(Action<const TEvent&> callback);

		template <EventType TEvent, class TObject>
		ListenerId AddListener(TObject* object, void (TObject::*method)(const TEvent&));

		/**
		 * @brief 해당 이벤트 타입에 등록된 ID의 연결을 해제합니다.
		 * @tparam TEvent 등록 시 사용한 이벤트 타입
		 * @param[in] id 해제할 리스너 식별자
		 */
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

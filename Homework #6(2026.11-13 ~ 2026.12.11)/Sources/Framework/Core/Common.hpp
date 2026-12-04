#pragma once

#include <source_location>

namespace TUK
{
	using i8 = std::int8_t;
	using i16 = std::int16_t;
	using i32 = std::int32_t;
	using i64 = std::int64_t;

	using u8 = std::uint8_t;
	using u16 = std::uint16_t;
	using u32 = std::uint32_t;
	using u64 = std::uint64_t;

	using f32 = float;
	using f64 = double;

	using usize = std::size_t;
	using isize = std::ptrdiff_t;

	using byte = std::byte;

	template <class TValue>
	concept Scalarable = std::same_as<TValue, i32> || std::same_as<TValue, f32>;

	template <class TResult, class... TArgs>
	using Func = std::function<TResult(TArgs...)>;

	template <class... TArgs>
	using Action = std::function<void(TArgs...)>;

	template <class... TArgs>
	using Predicate = std::function<bool(TArgs...)>;

	/**
	 * @class Delegate
	 * @brief 리스너 ID를 이용해 콜백을 등록하고 호출 도중의 해제를 안전하게 반영합니다.
	 */
	template <class... TArgs>
	class Delegate
	{
	public:
		using Listener = Action<TArgs...>;
		using ListenerId = i32;

		Delegate() noexcept = default;
		virtual ~Delegate() noexcept = default;

		Delegate(const Delegate&) noexcept = delete;
		Delegate& operator=(const Delegate&) noexcept = delete;

		Delegate(Delegate&&) noexcept = default;
		Delegate& operator=(Delegate&&) noexcept = default;

		Delegate& operator+=(Listener callback) noexcept;

		ListenerId AddListener(Listener callback);
		void       RemoveListener(ListenerId id) noexcept;

		/**
		 * @brief 현재 등록된 리스너 목록을 복사해 호출 중 추가 및 해제가 진행 중인 순회를 무효화하지 않도록 합니다.
		 * @param[in] args 리스너에 전달할 인자
		 */
		void Broadcast(TArgs... args) const;

		void Clear() noexcept;

	private:
		/**
		 * @struct Subscription
		 * @brief 리스너 ID, 콜백과 연결 상태를 함께 보관합니다.
		 */
		struct Subscription final
		{
			ListenerId id;
			Listener   callback;
			bool       isConnected = true;
		};

		std::vector<std::shared_ptr<Subscription>> subscriptions;
		ListenerId                                 nextListenerId = 1;
	};

	template <class... TArgs>
	Delegate<TArgs...>& Delegate<TArgs...>::operator+=(Listener callback) noexcept
	{
		AddListener(std::move(callback));
		return *this;
	}

	template <class... TArgs>
	typename Delegate<TArgs...>::ListenerId Delegate<TArgs...>::AddListener(Listener callback)
	{
		const ListenerId id = nextListenerId++;
		subscriptions.push_back(std::make_shared<Subscription>(Subscription{ id, std::move(callback) }));
		return id;
	}

	template <class... TArgs>
	void Delegate<TArgs...>::RemoveListener(ListenerId id) noexcept
	{
		const auto subscription = std::ranges::find(subscriptions, id, &Subscription::id);
		if (subscription != subscriptions.end())
		{
			(*subscription)->isConnected = false;
			subscriptions.erase(subscription);
		}
	}

	template <class... TArgs>
	void Delegate<TArgs...>::Clear() noexcept
	{
		for (const auto& subscription : subscriptions)
		{
			subscription->isConnected = false;
		}
		subscriptions.clear();
	}

	template <class... TArgs>
	void Delegate<TArgs...>::Broadcast(TArgs... args) const
	{
		const auto snapshot = subscriptions;
		for (const auto& subscription : snapshot)
		{
			if (subscription->isConnected && subscription->callback)
			{
				subscription->callback(args...);
			}
		}
	}

	namespace Random
	{
		[[nodiscard]] i32 RandInt(i32 min, i32 max);
		[[nodiscard]] f32 RandFloat(f32 min, f32 max);
	}

	namespace Logger
	{
		/**
		 * @enum Category
		 * @brief 로그 메시지의 심각도 구분을 정의합니다.
		 */
		enum class Category
		{
			TRACE,
			INFO,
			WARNING,
			ERROR_LEVEL,
			CRITICAL
		};

		/**
		 * @struct Format
		 * @brief 검사된 로그 형식 문자열과 호출 위치를 함께 전달합니다.
		 */
		template <class TChar, class... TArgs>
		struct Format final
		{
			template <std::convertible_to<std::basic_string_view<TChar>> T>
			consteval Format(const T& formatText, std::source_location loc = std::source_location::current()) noexcept;

			std::basic_format_string<TChar, TArgs...> text;
			std::source_location                      location;
		};

		template <class TChar, class... TArgs>
		template <std::convertible_to<std::basic_string_view<TChar>> T>
		consteval Format<TChar, TArgs...>::Format(const T& formatText, std::source_location loc) noexcept
			: text(formatText)
			, location(loc)
		{
		}

		template <class... TArgs>
		using FormatAscii = Format<char, std::type_identity_t<TArgs>...>;

		template <class... TArgs>
		using FormatWide = Format<wchar_t, std::type_identity_t<TArgs>...>;

		void Log(
			Category                    level,
			std::string_view            message,
			const std::source_location& location = std::source_location::current());
		void Log(
			Category                    level,
			std::wstring_view           message,
			const std::source_location& location = std::source_location::current());

		template <class... TArgs>
		void LogTrace(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogTrace(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogInfo(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogInfo(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogWarning(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogWarning(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogError(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogError(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogCritical(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogCritical(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}
	}
}

#ifdef _DEBUG
	#define LOG_TRACE(...) TUK::Logger::LogTrace(__VA_ARGS__)
	#define LOG_INFO(...) TUK::Logger::LogInfo(__VA_ARGS__)
	#define LOG_WARNING(...) TUK::Logger::LogWarning(__VA_ARGS__)
	#define LOG_ERROR(...) TUK::Logger::LogError(__VA_ARGS__)
	#define LOG_CRITICAL(...) TUK::Logger::LogCritical(__VA_ARGS__)
#else
	#define LOG_TRACE(...) ((void)0)
	#define LOG_INFO(...) ((void)0)
	#define LOG_WARNING(...) ((void)0)
	#define LOG_ERROR(...) ((void)0)
	#define LOG_CRITICAL(...) ((void)0)
#endif

#ifndef ABORT
	#define ABORT() \
		do \
		{ \
			__debugbreak(); \
			::exit(1); \
		} while (0)
#endif

#ifndef ASSERT
	#define ASSERT(condition) \
		do \
		{ \
			if (!(condition)) \
			{ \
				ABORT(); \
			} \
		} while (0)
#endif

#ifndef ASSERT_FMT
	#define ASSERT_FMT(condition, msg, ...) \
		do \
		{ \
			if (!(condition)) \
			{ \
				LOG_CRITICAL(msg __VA_OPT__(, ) __VA_ARGS__); \
				ABORT(); \
			} \
		} while (0)
#endif

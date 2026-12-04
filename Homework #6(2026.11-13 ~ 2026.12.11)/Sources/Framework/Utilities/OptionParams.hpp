#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>

#include "../Math/Matrix4x4.hpp"
#include "../Math/Quaternion.hpp"
#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"
#include "../Math/Vector4D.hpp"

namespace TUK
{
	/**
	 * @class OptionParams
	 * @brief 문자열 키로 옵션과 저장 타입을 관리합니다.
	 */
	class OptionParams final
	{
	public:
		/**
		 * @class Value
		 * @brief 지원되는 옵션 값 중 하나를 소유하고 타입이 맞는 경우에만 조회를 허용합니다.
		 */
		class Value final
		{
		private:
			using Storage = std::variant<
				std::monostate,
				i32,
				f32,
				bool,

				std::string,
				std::wstring,

				Vector2D<i32>,
				Vector2D<f32>,

				Vector3D<i32>,
				Vector3D<f32>,

				Vector4D<i32>,
				Vector4D<f32>,

				Matrix4x4<i32>,
				Matrix4x4<f32>,

				Quaternion<i32>,
				Quaternion<f32>>;

			template <class T>
			static constexpr bool IS_STORED_TYPE = []<class... TValues>(std::variant<std::monostate, TValues...>*)
			{
				return (std::is_same_v<T, TValues> || ...);
			}(static_cast<Storage*>(nullptr));

			template <class T>
			static constexpr bool IS_NARROW_TEXT =
				std::is_same_v<T, char*> || std::is_same_v<T, const char*> || std::is_same_v<T, std::string_view>;

			template <class T>
			static constexpr bool IS_WIDE_TEXT = std::is_same_v<T, wchar_t*> || std::is_same_v<T, const wchar_t*> ||
												 std::is_same_v<T, std::wstring_view>;

			template <class T>
			static constexpr bool CAN_STORE =
				IS_STORED_TYPE<std::decay_t<T>> || IS_NARROW_TEXT<std::decay_t<T>> || IS_WIDE_TEXT<std::decay_t<T>>;

		public:
			template <class T>
			Value& operator=(T&& input) requires CAN_STORE<T>;

			/**
			 * @brief 현재 저장된 타입과 요청 타입이 같을 때만 값에 접근합니다.
			 * @tparam T 조회할 저장 타입
			 * @return 옵션이 보관 중인 값의 읽기 전용 포인터
			 * @retval nullptr 값이 없거나 저장 타입이 다른 경우
			 */
			template <class T>
			[[nodiscard]] const T* GetIf() const noexcept requires IS_STORED_TYPE<T>;

		private:
			Storage data;
		};

		[[nodiscard]] Value&       operator[](std::string_view key);
		[[nodiscard]] const Value& operator[](std::string_view key) const noexcept;

		/**
		 * @brief 누락된 키를 추가하지 않고 등록 여부를 확인합니다.
		 * @param[in] key 조회할 옵션 키
		 * @return 옵션 맵에 보관된 값의 읽기 전용 포인터
		 * @retval nullptr 키가 등록되지 않은 경우
		 */
		[[nodiscard]] const Value* FindValueByKey(std::string_view key) const noexcept;

	private:
		inline static const Value                 EMPTY_VALUE{};
		std::map<std::string, Value, std::less<>> values;
	};

	template <class T>
	OptionParams::Value& OptionParams::Value::operator=(T&& input) requires CAN_STORE<T>
	{
		using InputType = std::decay_t<T>;
		using SourceType = std::remove_reference_t<T>;

		if constexpr (IS_NARROW_TEXT<InputType> || IS_WIDE_TEXT<InputType>)
		{
			using String = std::conditional_t<IS_NARROW_TEXT<InputType>, std::string, std::wstring>;

			if constexpr (std::is_array_v<SourceType>)
			{
				constexpr auto SIZE = std::extent_v<SourceType>;
				data = String(input, input[SIZE - 1] == 0 ? SIZE - 1 : SIZE);
			}
			else if constexpr (std::is_pointer_v<InputType>)
			{
				data = input ? String(input) : String{};
			}
			else
			{
				data = String(input);
			}
		}
		else
		{
			data = std::forward<T>(input);
		}

		return *this;
	}

	template <class T>
	const T* OptionParams::Value::GetIf() const noexcept requires IS_STORED_TYPE<T>
	{
		return std::get_if<T>(&data);
	}

	inline OptionParams::Value& OptionParams::operator[](std::string_view key)
	{
		auto position = values.lower_bound(key);
		if (position == values.end() || position->first != key)
		{
			position = values.emplace_hint(position, std::string(key), Value{});
		}

		return position->second;
	}

	inline const OptionParams::Value& OptionParams::operator[](std::string_view key) const noexcept
	{
		const Value* value = FindValueByKey(key);
		return value ? *value : EMPTY_VALUE;
	}

	inline const OptionParams::Value* OptionParams::FindValueByKey(std::string_view key) const noexcept
	{
		const auto position = values.find(key);
		return position != values.end() ? &position->second : nullptr;
	}
}

#pragma once

#include <algorithm>

#include "../Core/Common.hpp"

namespace TUK::Framework
{
	namespace Mathf
	{
		/** @brief 부동소수점 비교에 사용하는 엡실론을 정의합니다. */
		constexpr f32 Epsilon = 0.0001f;

		/** @brief 원주율을 정의합니다. */
		constexpr f32 PI = 3.141592f;

		/** @brief 도를 라디안으로 환산하는 계수를 정의합니다. */
		constexpr f32 Deg2Rad = PI / 180.0f;

		/** @brief 라디안을 도로 환산하는 계수를 정의합니다. */
		constexpr f32 Rad2Deg = 180.0f / PI;

		/** @brief 원주율의 절반을 정의합니다. */
		constexpr f32 HalfPI = PI / 2;

		/** @brief 값을 지정한 범위 안으로 제한합니다. */
		[[nodiscard]] constexpr f32 Clamp(f32 value, f32 min, f32 max) noexcept
		{
			return std::max(min, std::min(max, value));
		}

		/** @brief 두 값 사이를 선형 보간합니다. */
		[[nodiscard]] constexpr f32 Lerp(f32 start, f32 end, f32 t) noexcept
		{
			return start + t * (end - start);
		}

		/** @brief 부드러운 보간을 수행합니다. */
		[[nodiscard]] constexpr f32 SmootherStep(f32 edge0, f32 edge1, f32 x) noexcept
		{
			f32 t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}

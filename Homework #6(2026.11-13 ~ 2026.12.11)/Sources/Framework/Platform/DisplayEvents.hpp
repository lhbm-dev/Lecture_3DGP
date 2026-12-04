#pragma once

#include "../Core/Common.hpp"

#include "../Math/Vector2D.hpp"

#include "Display.hpp"

namespace TUK
{
	/**
	 * @struct DisplayCreateEvent
	 * @brief 창이 만들어졌을 때 전달할 디스플레이 참조를 정의합니다.
	 */
	struct DisplayCreateEvent
	{
		const Display* display = nullptr;
	};

	/**
	 * @struct DisplayCloseEvent
	 * @brief 창 닫기가 요청됐을 때 전달할 디스플레이 참조를 정의합니다.
	 */
	struct DisplayCloseEvent
	{
		const Display* display = nullptr;
	};

	/**
	 * @struct DisplayDestroyEvent
	 * @brief 창 파괴 뒤에도 사용할 수 있는 디스플레이 식별자를 전달합니다.
	 */
	struct DisplayDestroyEvent
	{
		Display::ID displayId{};
	};

	/**
	 * @struct DisplayFocusEvent
	 * @brief 창이 포커스를 얻었는지 잃었는지와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayFocusEvent
	{
		const Display* display = nullptr;
		bool           isFocused = false;
	};

	/**
	 * @struct DisplayMoveEvent
	 * @brief 창의 이동으로 갱신된 위치와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayMoveEvent
	{
		const Display* display = nullptr;
		Vector2D<i32>  position{ 0, 0 };
	};

	/**
	 * @struct DisplayResizeEvent
	 * @brief 창의 클라이언트 영역 크기와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayResizeEvent
	{
		const Display* display = nullptr;
		Vector2D<i32>  size{ 0, 0 };
	};
}

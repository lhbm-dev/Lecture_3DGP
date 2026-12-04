#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/Common.hpp"

#include "../Math/Vector2D.hpp"

namespace TUK
{
	/**
	 * @struct DisplayOptions
	 * @brief 초기 창의 제목, 위치, 크기, 스타일 및 표시 상태를 정의합니다.
	 */
	struct DisplayOptions final
	{
		LPCTSTR       caption;
		Vector2D<i32> position;
		Vector2D<i32> size;
		DWORD         style;
		DWORD         styleEx;
		int           show;
	};
}

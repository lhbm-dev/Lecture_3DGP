#pragma once

#include "Common.hpp"

namespace TUK
{
	/**
	 * @enum SystemStatus
	 * @brief 생명주기 콜백의 처리 결과와 실행 지속 여부를 정의합니다.
	 */
	enum class SystemStatus : u8
	{
		SUCCESS,
		FAILURE,
		CONTINUE,
	};
}

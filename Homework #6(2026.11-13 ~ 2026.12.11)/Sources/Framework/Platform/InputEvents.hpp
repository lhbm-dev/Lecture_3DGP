#pragma once

namespace TUK
{
	class Display;

	/**
	 * @struct InputActivationEvent
	 * @brief 앱의 입력 활성 상태 변경과 관련 디스플레이를 전달합니다.
	 */
	struct InputActivationEvent
	{
		const Display* display = nullptr;
		bool           isActive = false;
	};
}

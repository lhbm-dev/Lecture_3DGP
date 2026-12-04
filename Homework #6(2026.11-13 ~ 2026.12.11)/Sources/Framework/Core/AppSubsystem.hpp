#pragma once

#include "Common.hpp"
#include "Subsystem.hpp"

namespace TUK
{
	/**
	 * @class AppSubsystem
	 * @brief 게임 프레임에 참여하는 서브시스템의 갱신 콜백을 정의합니다.
	 */
	class AppSubsystem : public Subsystem
	{
	public:
		using Subsystem::Subsystem;

		virtual SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) = 0;
	};
}

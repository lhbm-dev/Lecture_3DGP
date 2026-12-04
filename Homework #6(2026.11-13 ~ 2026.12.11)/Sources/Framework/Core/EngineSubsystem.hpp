#pragma once

#include "Common.hpp"
#include "Subsystem.hpp"

namespace TUK
{
	/**
	 * @class EngineSubsystem
	 * @brief 게임 프레임 전후에 실행되는 엔진 서브시스템의 콜백을 정의합니다.
	 */
	class EngineSubsystem : public Subsystem
	{
	public:
		using Subsystem::Subsystem;

		virtual SystemStatus OnPreTick([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnTick([[maybe_unused]] SystemContext& systemContext) = 0;
		virtual SystemStatus OnPostTick([[maybe_unused]] SystemContext& systemContext) = 0;
	};
}

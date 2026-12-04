#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"

/**
 * @class World_LevelClear
 * @brief 게임 클리어 화면과 타이틀로 돌아가는 입력을 구성합니다.
 */
class World_LevelClear final : public TUK::World
{
public:
	using World::World;

protected:
	void OnEnter(TUK::SystemContext&) override;
	void OnExit(TUK::SystemContext&) override;

private:
	TUK::InputAction::ActionCallback::ListenerId returnListenerId = -1;
};

#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

/**
 * @class World_LevelJet
 * @brief 비행체 레벨의 객체, HUD와 완료·실패 조건을 구성합니다.
 */
class World_LevelJet : public TUK::World
{
public:
	using World::World;

	[[nodiscard]] TUK::usize GetEnemyCount() const noexcept;

protected:
	void OnEnter(TUK::SystemContext&) override;
	void OnLateUpdate(TUK::SystemContext&) override;
	void OnExit(TUK::SystemContext&) override;

private:
	TUK::usize enemyCount = 0;
	TUK::usize totalEnemyCount = 10;
	TUK::i32   maxPlayerHealth = 10;

	bool isGameOver = false;

	TUK::TextView*                               hpTextView = nullptr;
	TUK::TextView*                               leftTextView = nullptr;
	TUK::InputAction::ActionCallback::ListenerId returnListenerId = -1;
};

inline TUK::usize World_LevelJet::GetEnemyCount() const noexcept
{
	return enemyCount;
}

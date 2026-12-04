#pragma once

#include "Framework/Objects.hpp"

#include "../UI/WorldTransition.hpp"

/**
 * @class WorldManager
 * @brief 등록된 이름으로 월드를 찾고 전환 효과와 월드 교체를 연결합니다.
 */
class WorldManager final
{
public:
	void Initialize(TUK::WorldSubsystem* subsystem) noexcept;
	void Release() noexcept;

	TUK::World*               AddWorld(std::string_view name, std::unique_ptr<TUK::World> world);
	[[nodiscard]] TUK::World* FindWorldByName(std::string_view name) noexcept;

	bool LoadWorld(TUK::World* targetWorld, TUK::f32 duration = 0.35f);
	bool LoadWorld(std::string_view name, TUK::f32 duration = 0.35f);

private:
	[[nodiscard]] WorldTransition* GetOrCreateTransition(TUK::World* world);

	TUK::WorldSubsystem*                         worldSubsystem = nullptr;
	std::unordered_map<std::string, TUK::World*> worldsByName;
	TUK::Delegate<TUK::World*>::ListenerId       enterWorldListenerId = 0;
};

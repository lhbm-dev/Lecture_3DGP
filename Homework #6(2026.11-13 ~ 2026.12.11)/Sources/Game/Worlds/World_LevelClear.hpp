#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"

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

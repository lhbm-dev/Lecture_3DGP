#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"

class Scene_LevelClear final : public TUK::Scene
{
public:
	using Scene::Scene;

protected:
	void OnEnter() override;
	void OnExit() override;

private:
	TUK::InputAction::ActionCallback::ListenerId returnListenerId = -1;
};

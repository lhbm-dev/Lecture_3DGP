#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"

class Scene_LevelClear final : public TUK::Scene
{
public:
	using Scene::Scene;

protected:
	void OnEnter(TUK::SystemContext&) override;
	void OnExit(TUK::SystemContext&) override;

private:
	TUK::InputAction::ActionCallback::ListenerId returnListenerId = -1;
};

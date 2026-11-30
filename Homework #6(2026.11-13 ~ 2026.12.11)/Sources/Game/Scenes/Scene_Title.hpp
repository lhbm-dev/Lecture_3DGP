#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

class Scene_Title : public TUK::Scene
{
public:
	using Scene::Scene;

	void OnEnter(TUK::SystemContext&) override;
};

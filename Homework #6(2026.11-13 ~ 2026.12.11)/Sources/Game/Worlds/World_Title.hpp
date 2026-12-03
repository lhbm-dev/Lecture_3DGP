#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

class World_Title : public TUK::World
{
public:
	using World::World;

	void OnEnter(TUK::SystemContext&) override;
};

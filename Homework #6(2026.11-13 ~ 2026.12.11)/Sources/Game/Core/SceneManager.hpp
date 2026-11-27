#pragma once

#include "Framework/Objects.hpp"

#include "../UI/SceneTransition.hpp"

namespace SceneManager
{
	void Initialize(TUK::SceneSubsystem* subsystem) noexcept;
	void Release() noexcept;

	TUK::Scene* AddScene(std::string_view name, std::unique_ptr<TUK::Scene> scene);
	[[nodiscard]] TUK::Scene* FindSceneByName(std::string_view name) noexcept;
	[[nodiscard]] TUK::Scene* GetCurrentScene() noexcept;

	bool LoadScene(TUK::Scene* targetScene, TUK::f32 duration = 0.35f);
	bool LoadScene(std::string_view name, TUK::f32 duration = 0.35f);

	[[nodiscard]] bool IsTransitioning() noexcept;
}

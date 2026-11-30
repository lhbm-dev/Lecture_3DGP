#pragma once

#include "Framework/Objects.hpp"

#include "../UI/SceneTransition.hpp"

class SceneManager final
{
public:
	void Initialize(TUK::SceneSubsystem* subsystem) noexcept;
	void Release() noexcept;

	TUK::Scene* AddScene(std::string_view name, std::unique_ptr<TUK::Scene> scene);
	[[nodiscard]] TUK::Scene* FindSceneByName(std::string_view name) noexcept;

	bool LoadScene(TUK::Scene* targetScene, TUK::f32 duration = 0.35f);
	bool LoadScene(std::string_view name, TUK::f32 duration = 0.35f);

private:
	[[nodiscard]] SceneTransition* GetTransition(TUK::Scene* scene);

	TUK::SceneSubsystem* sceneSubsystem = nullptr;
	std::unordered_map<std::string, TUK::Scene*> scenesByName;
	TUK::Delegate<TUK::Scene*>::ListenerId enterSceneListenerId = 0;
};

#pragma once

#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"

#include "Transition.hpp"

class SceneTransition : public Transition
{
public:
	using Transition::Transition;

	void OnAwake(TUK::SystemContext&) override;
	void OnPostRender(TUK::SystemContext&, TUK::GPUCommandBuffer& commandBuffer) override;
	void OnDestroy(TUK::SystemContext&) override;

	void Reset() noexcept override;
	void OpenComplete() override;
	void CloseComplete() override;

	[[nodiscard]] bool Go(TUK::Scene* scene, TUK::f32 duration = 0.35f);
	virtual void NextScene();

	[[nodiscard]] bool IsActive() const noexcept;
	[[nodiscard]] TUK::Scene* GetTargetScene() const noexcept;
	void SetTargetScene(TUK::Scene* scene) noexcept;

	[[nodiscard]] const TUK::MaterialContent* GetMaterial() const noexcept;
	void SetMaterial(const TUK::MaterialContent* value) noexcept;

	[[nodiscard]] const TUK::ColorRGBA<TUK::f32>& GetFadeColor() const noexcept;
	void SetFadeColor(const TUK::ColorRGBA<TUK::f32>& value) noexcept;

	[[nodiscard]] TUK::Delegate<>& OnNextScene() noexcept;

private:
	TUK::SceneSubsystem* scenes = nullptr;
	TUK::InputSubsystem* input = nullptr;
	const TUK::MaterialContent* material = nullptr;
	std::filesystem::path materialPath = "Content/Materials/SceneTransition.tukmat";
	TUK::ColorRGBA<TUK::f32> fadeColor{ 0.0f, 0.0f, 0.0f, 1.0f };
	TUK::Scene* targetScene = nullptr;
	bool wasInputEnabled = true;

	TUK::Delegate<TUK::Scene*>::ListenerId exitSceneListenerId = 0;
	TUK::Delegate<> onNextScene;
};

inline bool SceneTransition::IsActive() const noexcept
{
	return GetState() != TransitionState::IDLE && GetState() != TransitionState::CLOSE_COMPLETE;
}

inline TUK::Scene* SceneTransition::GetTargetScene() const noexcept
{
	return targetScene;
}

inline void SceneTransition::SetTargetScene(TUK::Scene* scene) noexcept
{
	targetScene = scene;
}

inline const TUK::MaterialContent* SceneTransition::GetMaterial() const noexcept
{
	return material;
}

inline void SceneTransition::SetMaterial(const TUK::MaterialContent* value) noexcept
{
	material = value;
	if (material)
	{
		materialPath = material->GetPath();
	}
}

inline const TUK::ColorRGBA<TUK::f32>& SceneTransition::GetFadeColor() const noexcept
{
	return fadeColor;
}

inline void SceneTransition::SetFadeColor(const TUK::ColorRGBA<TUK::f32>& value) noexcept
{
	fadeColor = value;
}

inline TUK::Delegate<>& SceneTransition::OnNextScene() noexcept
{
	return onNextScene;
}

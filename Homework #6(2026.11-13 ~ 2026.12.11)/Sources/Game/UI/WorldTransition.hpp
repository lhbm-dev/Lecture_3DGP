#pragma once

#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"

#include "Transition.hpp"

/**
 * @class WorldTransition
 * @brief 화면 전환 효과의 재생과 실제 월드 교체 시점을 연결합니다.
 */
class WorldTransition : public Transition
{
public:
	using Transition::Transition;

	void OnAwake(TUK::SystemContext&) override;
	void OnPostRender(TUK::SystemContext&, TUK::GPUCommandBuffer& commandBuffer) override;
	void OnDestroy(TUK::SystemContext&) override;

	void Reset() noexcept override;
	void OpenComplete() override;
	void CloseComplete() override;

	[[nodiscard]] bool Go(TUK::World* world, TUK::f32 duration = 0.35f);
	virtual void       NextWorld();

	[[nodiscard]] bool        IsActive() const noexcept;
	[[nodiscard]] TUK::World* GetTargetWorld() const noexcept;
	void                      SetTargetWorld(TUK::World* world) noexcept;

	[[nodiscard]] const TUK::MaterialAsset* GetMaterial() const noexcept;
	void                                    SetMaterial(const TUK::MaterialAsset* value) noexcept;

	[[nodiscard]] const TUK::ColorRGBA<TUK::f32>& GetFadeColor() const noexcept;
	void                                          SetFadeColor(const TUK::ColorRGBA<TUK::f32>& value) noexcept;

	[[nodiscard]] TUK::Delegate<>& OnNextWorld() noexcept;

private:
	TUK::WorldSubsystem*      worlds = nullptr;
	TUK::InputSubsystem*      input = nullptr;
	const TUK::MaterialAsset* material = nullptr;
	std::filesystem::path     materialPath = "Content/Materials/SceneTransition.tukmat";
	TUK::ColorRGBA<TUK::f32>  fadeColor{ 0.0f, 0.0f, 0.0f, 1.0f };
	TUK::World*               targetWorld = nullptr;
	bool                      wasInputEnabled = true;

	TUK::Delegate<TUK::World*>::ListenerId exitWorldListenerId = 0;
	TUK::Delegate<>                        onNextWorld;
};

inline bool WorldTransition::IsActive() const noexcept
{
	return GetState() != TransitionState::IDLE && GetState() != TransitionState::CLOSE_COMPLETE;
}

inline TUK::World* WorldTransition::GetTargetWorld() const noexcept
{
	return targetWorld;
}

inline void WorldTransition::SetTargetWorld(TUK::World* world) noexcept
{
	targetWorld = world;
}

inline const TUK::MaterialAsset* WorldTransition::GetMaterial() const noexcept
{
	return material;
}

inline void WorldTransition::SetMaterial(const TUK::MaterialAsset* value) noexcept
{
	material = value;
	if (material)
	{
		materialPath = material->GetPath();
	}
}

inline const TUK::ColorRGBA<TUK::f32>& WorldTransition::GetFadeColor() const noexcept
{
	return fadeColor;
}

inline void WorldTransition::SetFadeColor(const TUK::ColorRGBA<TUK::f32>& value) noexcept
{
	fadeColor = value;
}

inline TUK::Delegate<>& WorldTransition::OnNextWorld() noexcept
{
	return onNextWorld;
}

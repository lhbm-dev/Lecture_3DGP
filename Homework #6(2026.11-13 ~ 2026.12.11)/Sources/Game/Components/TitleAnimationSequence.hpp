#pragma once

#include "Framework/Graphics.hpp"
#include "Framework/Objects.hpp"

/**
 * @class TitleAnimationSequence
 * @brief 타이틀 화면의 카메라와 배경 연출을 시간에 따라 진행합니다.
 */
class TitleAnimationSequence final : public TUK::Component
{
public:
	using Component::Component;

	void OnLateUpdate(TUK::SystemContext&) override;

	[[nodiscard]] const TUK::Entity* GetTarget() const noexcept;
	void                             SetTarget(const TUK::Entity* value) noexcept;

	[[nodiscard]] const TUK::SkyboxRenderer* GetNightSkybox() const noexcept;
	void                                     SetNightSkybox(TUK::SkyboxRenderer* value) noexcept;

private:
	static constexpr TUK::f32 ORBIT_RADIUS = 10.0f;
	static constexpr TUK::f32 ORBIT_DURATION = 90.0f;
	static constexpr TUK::f32 SKYBOX_CYCLE_DURATION = 30.0f;

	const TUK::Entity*   target = nullptr;
	TUK::SkyboxRenderer* nightSkybox = nullptr;
	TUK::f32             orbitTime = 0.0f;
	TUK::f32             skyboxCycleTime = 0.0f;
};

inline const TUK::Entity* TitleAnimationSequence::GetTarget() const noexcept
{
	return target;
}

inline void TitleAnimationSequence::SetTarget(const TUK::Entity* value) noexcept
{
	target = value;
	orbitTime = 0.0f;
}

inline const TUK::SkyboxRenderer* TitleAnimationSequence::GetNightSkybox() const noexcept
{
	return nightSkybox;
}

inline void TitleAnimationSequence::SetNightSkybox(TUK::SkyboxRenderer* value) noexcept
{
	nightSkybox = value;
	skyboxCycleTime = 0.0f;
	if (nightSkybox)
	{
		TUK::ColorRGBA<TUK::f32> nightColor = nightSkybox->GetColor();
		nightColor.SetA(0.0f);
		nightSkybox->SetColor(nightColor);
	}
}

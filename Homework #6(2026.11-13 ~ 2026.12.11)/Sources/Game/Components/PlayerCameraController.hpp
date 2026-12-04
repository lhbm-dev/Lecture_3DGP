#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Content.hpp"

/**
 * @class PlayerCameraController
 * @brief 플레이어 시점과 조준 UI를 입력에 따라 갱신합니다.
 */
class PlayerCameraController final : public TUK::Component
{
public:
	using Component::Component;

	void OnStart(TUK::SystemContext&) override;
	void OnLateUpdate(TUK::SystemContext&) override;
	void OnPostRender(TUK::SystemContext&, TUK::GPUCommandBuffer& commandBuffer) override;

	[[nodiscard]] const TUK::Transform* GetTarget() const noexcept;
	void                                SetTarget(const TUK::Transform* value) noexcept;

	[[nodiscard]] TUK::f32 GetFollowDistance() const noexcept;
	void                   SetFollowDistance(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetFollowHeight() const noexcept;
	void                   SetFollowHeight(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetSmoothSpeed() const noexcept;
	void                   SetSmoothSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] bool IsFirstPerson() const noexcept;
	void               SetFirstPerson(bool value) noexcept;

	[[nodiscard]] const TUK::Vector3D<TUK::f32>& GetFirstPersonOffset() const noexcept;
	void                                         SetFirstPersonOffset(const TUK::Vector3D<TUK::f32>& value) noexcept;

private:
	static constexpr TUK::f32 DEFAULT_FOLLOW_DISTANCE = 10.0f;
	static constexpr TUK::f32 DEFAULT_FOLLOW_HEIGHT = 3.0f;
	static constexpr TUK::f32 DEFAULT_SMOOTH_SPEED = 10.0f;

	static constexpr TUK::f32 DEFAULT_FIRST_PERSON_HEIGHT = 1.5f;
	static constexpr TUK::f32 DEFAULT_FIRST_PERSON_FORWARD = 0.5f;

	static constexpr TUK::f32 CROSSHAIR_SIZE = 32.0f;

	const TUK::Transform*   target = nullptr;
	TUK::f32                followDistance = DEFAULT_FOLLOW_DISTANCE;
	TUK::f32                followHeight = DEFAULT_FOLLOW_HEIGHT;
	TUK::f32                smoothSpeed = DEFAULT_SMOOTH_SPEED;
	TUK::Vector3D<TUK::f32> firstPersonOffset{ 0.0f, DEFAULT_FIRST_PERSON_HEIGHT, DEFAULT_FIRST_PERSON_FORWARD };

	bool isFirstPerson = false;
	bool isFirstFrame = true;

	const TUK::TextureAsset*  crosshairTexture = nullptr;
	const TUK::MaterialAsset* crosshairMaterial = nullptr;
};

inline const TUK::Transform* PlayerCameraController::GetTarget() const noexcept
{
	return target;
}

inline void PlayerCameraController::SetTarget(const TUK::Transform* value) noexcept
{
	target = value;
	isFirstFrame = true;
}

inline TUK::f32 PlayerCameraController::GetFollowDistance() const noexcept
{
	return followDistance;
}

inline void PlayerCameraController::SetFollowDistance(TUK::f32 value) noexcept
{
	ASSERT_FMT(value > 0.0f, "카메라 추적 거리는 0보다 커야 합니다.");
	followDistance = value;
}

inline TUK::f32 PlayerCameraController::GetFollowHeight() const noexcept
{
	return followHeight;
}

inline void PlayerCameraController::SetFollowHeight(TUK::f32 value) noexcept
{
	followHeight = value;
}

inline TUK::f32 PlayerCameraController::GetSmoothSpeed() const noexcept
{
	return smoothSpeed;
}

inline void PlayerCameraController::SetSmoothSpeed(TUK::f32 value) noexcept
{
	smoothSpeed = value;
}

inline bool PlayerCameraController::IsFirstPerson() const noexcept
{
	return isFirstPerson;
}

inline void PlayerCameraController::SetFirstPerson(bool value) noexcept
{
	isFirstPerson = value;
}

inline const TUK::Vector3D<TUK::f32>& PlayerCameraController::GetFirstPersonOffset() const noexcept
{
	return firstPersonOffset;
}

inline void PlayerCameraController::SetFirstPersonOffset(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	firstPersonOffset = value;
}

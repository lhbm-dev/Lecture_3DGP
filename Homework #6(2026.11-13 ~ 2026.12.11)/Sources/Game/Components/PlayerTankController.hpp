#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"

/**
 * @class PlayerTankController
 * @brief 입력 상태를 전차 이동, 조준 및 발사 동작으로 변환합니다.
 */
class PlayerTankController : public TUK::Component
{
public:
	using Component::Component;

	void OnStart(TUK::SystemContext&) override;
	void OnUpdate(TUK::SystemContext&) override;
	void OnLateUpdate(TUK::SystemContext&) override;

	[[nodiscard]] TUK::f32 GetMoveSpeed() const noexcept;
	void                   SetMoveSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetBoostMultiplier() const noexcept;
	void                   SetBoostMultiplier(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetRotationSpeed() const noexcept;
	void                   SetRotationSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetMouseSensitivity() const noexcept;
	void                   SetMouseSensitivity(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetTiltAlignSpeed() const noexcept;
	void                   SetTiltAlignSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetProjectileSpeed() const noexcept;
	void                   SetProjectileSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetProjectileLifetime() const noexcept;
	void                   SetProjectileLifetime(TUK::f32 value) noexcept;

	[[nodiscard]] const TUK::Vector3D<TUK::f32>& GetMuzzleOffset() const noexcept;
	void                                         SetMuzzleOffset(const TUK::Vector3D<TUK::f32>& value) noexcept;

	[[nodiscard]] TUK::i32 GetHealth() const noexcept;
	void                   SetHealth(TUK::i32 value) noexcept;
	[[nodiscard]] bool     IsAlive() const noexcept;
	bool                   TakeDamage(TUK::i32 amount = 1) noexcept;

private:
	void Fire(const TUK::Vector3D<TUK::f32>& direction);

	static constexpr TUK::i32 DEFAULT_HEALTH = 10;

	static constexpr TUK::f32 DEFAULT_MOVE_SPEED = 12.0f;
	static constexpr TUK::f32 DEFAULT_BOOST_MULTIPLIER = 2.0f;
	static constexpr TUK::f32 DEFAULT_ROTATION_SPEED = 90.0f;
	static constexpr TUK::f32 DEFAULT_MOUSE_SENSITIVITY = 0.1f;
	static constexpr TUK::f32 DEFAULT_TILT_ALIGN_SPEED = 10.0f;

	static constexpr TUK::f32                   DEFAULT_PROJECTILE_SPEED = 120.0f;
	static constexpr TUK::f32                   DEFAULT_PROJECTILE_LIFETIME = 5.0f;
	static inline const TUK::Vector3D<TUK::f32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 2.33f, 6.43f };

	TUK::i32 health = DEFAULT_HEALTH;

	TUK::f32 moveSpeed = DEFAULT_MOVE_SPEED;
	TUK::f32 boostMultiplier = DEFAULT_BOOST_MULTIPLIER;
	TUK::f32 rotationSpeed = DEFAULT_ROTATION_SPEED;
	TUK::f32 mouseSensitivity = DEFAULT_MOUSE_SENSITIVITY;
	TUK::f32 tiltAlignSpeed = DEFAULT_TILT_ALIGN_SPEED;

	TUK::Quaternion<TUK::f32> yawRotation = TUK::Quaternion<TUK::f32>::GetIdentity();
	TUK::Vector3D<TUK::f32>   smoothedUp = TUK::Vector3D<TUK::f32>::GetUp();

	TUK::f32                projectileSpeed = DEFAULT_PROJECTILE_SPEED;
	TUK::f32                projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;
	TUK::Vector3D<TUK::f32> muzzleOffset = DEFAULT_MUZZLE_OFFSET;

	const TUK::MeshAsset*     projectileMesh = nullptr;
	const TUK::MaterialAsset* projectileMaterial = nullptr;
};

inline TUK::f32 PlayerTankController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void PlayerTankController::SetMoveSpeed(TUK::f32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::f32 PlayerTankController::GetBoostMultiplier() const noexcept
{
	return boostMultiplier;
}

inline void PlayerTankController::SetBoostMultiplier(TUK::f32 value) noexcept
{
	boostMultiplier = value;
}

inline TUK::f32 PlayerTankController::GetRotationSpeed() const noexcept
{
	return rotationSpeed;
}

inline void PlayerTankController::SetRotationSpeed(TUK::f32 value) noexcept
{
	rotationSpeed = value;
}

inline TUK::f32 PlayerTankController::GetMouseSensitivity() const noexcept
{
	return mouseSensitivity;
}

inline void PlayerTankController::SetMouseSensitivity(TUK::f32 value) noexcept
{
	mouseSensitivity = value;
}

inline TUK::f32 PlayerTankController::GetTiltAlignSpeed() const noexcept
{
	return tiltAlignSpeed;
}

inline void PlayerTankController::SetTiltAlignSpeed(TUK::f32 value) noexcept
{
	tiltAlignSpeed = value;
}

inline TUK::f32 PlayerTankController::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

inline void PlayerTankController::SetProjectileSpeed(TUK::f32 value) noexcept
{
	projectileSpeed = value;
}

inline TUK::f32 PlayerTankController::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

inline void PlayerTankController::SetProjectileLifetime(TUK::f32 value) noexcept
{
	projectileLifetime = value;
}

inline const TUK::Vector3D<TUK::f32>& PlayerTankController::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

inline void PlayerTankController::SetMuzzleOffset(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	muzzleOffset = value;
}

inline TUK::i32 PlayerTankController::GetHealth() const noexcept
{
	return health;
}

inline void PlayerTankController::SetHealth(TUK::i32 value) noexcept
{
	health = std::max(0, value);
}

inline bool PlayerTankController::IsAlive() const noexcept
{
	return health > 0;
}

inline bool PlayerTankController::TakeDamage(TUK::i32 amount) noexcept
{
	health = std::max(0, health - amount);
	return health <= 0;
}

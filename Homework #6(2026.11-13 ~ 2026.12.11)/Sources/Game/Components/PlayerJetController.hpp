#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"

/**
 * @class PlayerJetController
 * @brief 입력 상태를 비행체 회전, 이동과 발사 동작으로 변환합니다.
 */
class PlayerJetController final : public TUK::Component
{
public:
	using Component::Component;

	void OnStart(TUK::SystemContext&) override;
	void OnUpdate(TUK::SystemContext&) override;
	void OnLateUpdate(TUK::SystemContext&) override;
	void OnDestroy(TUK::SystemContext&) override;

	[[nodiscard]] TUK::f32 GetMoveSpeed() const noexcept;
	void                   SetMoveSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetBoostMultiplier() const noexcept;
	void                   SetBoostMultiplier(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetRotationSpeed() const noexcept;
	void                   SetRotationSpeed(TUK::f32 value) noexcept;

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
	void OnMovePerformed(const TUK::InputActionContext& context);
	void Fire(const TUK::Vector3D<TUK::f32>& direction);

	static constexpr TUK::i32 DEFAULT_HEALTH = 10;

	static constexpr TUK::f32 DEFAULT_MOVE_SPEED = 20.0f;
	static constexpr TUK::f32 DEFAULT_BOOST_MULTIPLIER = 2.0f;
	static constexpr TUK::f32 DEFAULT_ROTATION_SPEED = 0.1f;

	static constexpr TUK::f32                   DEFAULT_PROJECTILE_SPEED = 160.0f;
	static constexpr TUK::f32                   DEFAULT_PROJECTILE_LIFETIME = 5.0f;
	static inline const TUK::Vector3D<TUK::f32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 0.0f, 5.5f };

	TUK::i32 health = DEFAULT_HEALTH;

	TUK::f32 moveSpeed = DEFAULT_MOVE_SPEED;
	TUK::f32 boostMultiplier = DEFAULT_BOOST_MULTIPLIER;
	TUK::f32 rotationSpeed = DEFAULT_ROTATION_SPEED;

	TUK::f32                projectileSpeed = DEFAULT_PROJECTILE_SPEED;
	TUK::f32                projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;
	TUK::Vector3D<TUK::f32> muzzleOffset = DEFAULT_MUZZLE_OFFSET;

	TUK::InputAction::ActionCallback::ListenerId moveListenerId = -1;

	const TUK::MeshAsset*     projectileMesh = nullptr;
	const TUK::MaterialAsset* projectileMaterial = nullptr;
};

inline TUK::f32 PlayerJetController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void PlayerJetController::SetMoveSpeed(TUK::f32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::f32 PlayerJetController::GetBoostMultiplier() const noexcept
{
	return boostMultiplier;
}

inline void PlayerJetController::SetBoostMultiplier(TUK::f32 value) noexcept
{
	boostMultiplier = value;
}

inline TUK::f32 PlayerJetController::GetRotationSpeed() const noexcept
{
	return rotationSpeed;
}

inline void PlayerJetController::SetRotationSpeed(TUK::f32 value) noexcept
{
	rotationSpeed = value;
}

inline TUK::f32 PlayerJetController::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

inline void PlayerJetController::SetProjectileSpeed(TUK::f32 value) noexcept
{
	projectileSpeed = value;
}

inline TUK::f32 PlayerJetController::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

inline void PlayerJetController::SetProjectileLifetime(TUK::f32 value) noexcept
{
	projectileLifetime = value;
}

inline const TUK::Vector3D<TUK::f32>& PlayerJetController::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

inline void PlayerJetController::SetMuzzleOffset(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	muzzleOffset = value;
}

inline TUK::i32 PlayerJetController::GetHealth() const noexcept
{
	return health;
}

inline void PlayerJetController::SetHealth(TUK::i32 value) noexcept
{
	health = std::max(0, value);
}

inline bool PlayerJetController::IsAlive() const noexcept
{
	return health > 0;
}

inline bool PlayerJetController::TakeDamage(TUK::i32 amount) noexcept
{
	health = std::max(0, health - amount);
	return health <= 0;
}

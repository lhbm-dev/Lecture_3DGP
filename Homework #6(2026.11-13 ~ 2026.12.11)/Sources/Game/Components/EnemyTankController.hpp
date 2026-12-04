#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Content.hpp"

/**
 * @class EnemyTankController
 * @brief 적 전차의 지형 이동, 조준 및 발사 타이밍을 제어합니다.
 */
class EnemyTankController : public TUK::Component
{
public:
	using Component::Component;

	void OnStart(TUK::SystemContext&) override;
	void OnUpdate(TUK::SystemContext&) override;
	void OnLateUpdate(TUK::SystemContext&) override;

	[[nodiscard]] TUK::f32 GetMoveSpeed() const noexcept;
	void                   SetMoveSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetTiltAlignSpeed() const noexcept;
	void                   SetTiltAlignSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetWanderInterval() const noexcept;
	void                   SetWanderInterval(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetDetectionRange() const noexcept;
	void                   SetDetectionRange(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetReleaseRange() const noexcept;
	void                   SetReleaseRange(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetAttackRange() const noexcept;
	void                   SetAttackRange(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetFireInterval() const noexcept;
	void                   SetFireInterval(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetProjectileSpeed() const noexcept;
	void                   SetProjectileSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetProjectileLifetime() const noexcept;
	void                   SetProjectileLifetime(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetBarrageAngle() const noexcept;
	void                   SetBarrageAngle(TUK::f32 value) noexcept;

	[[nodiscard]] const TUK::Vector3D<TUK::f32>& GetMuzzleOffset() const noexcept;
	void                                         SetMuzzleOffset(const TUK::Vector3D<TUK::f32>& value) noexcept;

	[[nodiscard]] const TUK::Vector3D<TUK::f32>& GetAimOffset() const noexcept;
	void                                         SetAimOffset(const TUK::Vector3D<TUK::f32>& value) noexcept;

	[[nodiscard]] TUK::Entity* GetTarget() const noexcept;
	void                       SetTarget(TUK::Entity* value) noexcept;

	[[nodiscard]] TUK::i32 GetHealth() const noexcept;
	void                   SetHealth(TUK::i32 value) noexcept;
	[[nodiscard]] bool     IsAlive() const noexcept;
	bool                   TakeDamage(TUK::i32 amount = 1) noexcept;

private:
	void ChooseWanderDirection();
	void UpdateTarget();
	void Fire(const TUK::Vector3D<TUK::f32>& direction);

	static constexpr TUK::i32 DEFAULT_HEALTH = 5;

	static constexpr TUK::f32 DEFAULT_MOVE_SPEED = 8.0f;
	static constexpr TUK::f32 DEFAULT_TILT_ALIGN_SPEED = 10.0f;
	static constexpr TUK::f32 DEFAULT_WANDER_INTERVAL = 2.0f;

	static constexpr TUK::f32 DEFAULT_DETECTION_RANGE = 20.0f;
	static constexpr TUK::f32 DEFAULT_RELEASE_RANGE = 30.0f;
	static constexpr TUK::f32 DEFAULT_ATTACK_RANGE = 15.0f;
	static constexpr TUK::f32 DEFAULT_FIRE_INTERVAL = 1.0f;
	static constexpr TUK::f32 DEFAULT_BARRAGE_ANGLE = 8.0f;

	static constexpr TUK::f32                   DEFAULT_PROJECTILE_SPEED = 120.0f;
	static constexpr TUK::f32                   DEFAULT_PROJECTILE_LIFETIME = 5.0f;
	static inline const TUK::Vector3D<TUK::f32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 2.15f, 5.18f };
	static inline const TUK::Vector3D<TUK::f32> DEFAULT_AIM_OFFSET{ 0.0f, 1.0f, 0.0f };

	TUK::i32 health = DEFAULT_HEALTH;

	TUK::f32 moveSpeed = DEFAULT_MOVE_SPEED;
	TUK::f32 tiltAlignSpeed = DEFAULT_TILT_ALIGN_SPEED;
	TUK::f32 wanderInterval = DEFAULT_WANDER_INTERVAL;

	TUK::f32 detectionRange = DEFAULT_DETECTION_RANGE;
	TUK::f32 releaseRange = DEFAULT_RELEASE_RANGE;
	TUK::f32 attackRange = DEFAULT_ATTACK_RANGE;
	TUK::f32 fireInterval = DEFAULT_FIRE_INTERVAL;
	TUK::f32 barrageAngle = DEFAULT_BARRAGE_ANGLE;

	TUK::f32                projectileSpeed = DEFAULT_PROJECTILE_SPEED;
	TUK::f32                projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;
	TUK::Vector3D<TUK::f32> muzzleOffset = DEFAULT_MUZZLE_OFFSET;
	TUK::Vector3D<TUK::f32> aimOffset = DEFAULT_AIM_OFFSET;

	TUK::f32                wanderTimeRemaining = 0.0f;
	TUK::f32                fireTimeRemaining = 0.0f;
	TUK::Vector3D<TUK::f32> wanderDirection = TUK::Vector3D<TUK::f32>::GetForward();
	TUK::Vector3D<TUK::f32> smoothedUp = TUK::Vector3D<TUK::f32>::GetUp();
	TUK::Entity*            target = nullptr;

	const TUK::MeshAsset*     projectileMesh = nullptr;
	const TUK::MaterialAsset* projectileMaterial = nullptr;
};

inline TUK::f32 EnemyTankController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void EnemyTankController::SetMoveSpeed(TUK::f32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::f32 EnemyTankController::GetTiltAlignSpeed() const noexcept
{
	return tiltAlignSpeed;
}

inline void EnemyTankController::SetTiltAlignSpeed(TUK::f32 value) noexcept
{
	tiltAlignSpeed = value;
}

inline TUK::f32 EnemyTankController::GetWanderInterval() const noexcept
{
	return wanderInterval;
}

inline void EnemyTankController::SetWanderInterval(TUK::f32 value) noexcept
{
	wanderInterval = value;
}

inline TUK::f32 EnemyTankController::GetDetectionRange() const noexcept
{
	return detectionRange;
}

inline void EnemyTankController::SetDetectionRange(TUK::f32 value) noexcept
{
	detectionRange = value;
}

inline TUK::f32 EnemyTankController::GetReleaseRange() const noexcept
{
	return releaseRange;
}

inline void EnemyTankController::SetReleaseRange(TUK::f32 value) noexcept
{
	releaseRange = value;
}

inline TUK::f32 EnemyTankController::GetAttackRange() const noexcept
{
	return attackRange;
}

inline void EnemyTankController::SetAttackRange(TUK::f32 value) noexcept
{
	attackRange = value;
}

inline TUK::f32 EnemyTankController::GetFireInterval() const noexcept
{
	return fireInterval;
}

inline void EnemyTankController::SetFireInterval(TUK::f32 value) noexcept
{
	fireInterval = value;
}

inline TUK::f32 EnemyTankController::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

inline void EnemyTankController::SetProjectileSpeed(TUK::f32 value) noexcept
{
	projectileSpeed = value;
}

inline TUK::f32 EnemyTankController::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

inline void EnemyTankController::SetProjectileLifetime(TUK::f32 value) noexcept
{
	projectileLifetime = value;
}

inline TUK::f32 EnemyTankController::GetBarrageAngle() const noexcept
{
	return barrageAngle;
}

inline void EnemyTankController::SetBarrageAngle(TUK::f32 value) noexcept
{
	barrageAngle = value;
}

inline const TUK::Vector3D<TUK::f32>& EnemyTankController::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

inline void EnemyTankController::SetMuzzleOffset(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	muzzleOffset = value;
}

inline const TUK::Vector3D<TUK::f32>& EnemyTankController::GetAimOffset() const noexcept
{
	return aimOffset;
}

inline void EnemyTankController::SetAimOffset(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	aimOffset = value;
}

inline void EnemyTankController::SetTarget(TUK::Entity* value) noexcept
{
	target = value;
}

inline TUK::i32 EnemyTankController::GetHealth() const noexcept
{
	return health;
}

inline void EnemyTankController::SetHealth(TUK::i32 value) noexcept
{
	health = std::max(0, value);
}

inline bool EnemyTankController::IsAlive() const noexcept
{
	return health > 0;
}

inline bool EnemyTankController::TakeDamage(TUK::i32 amount) noexcept
{
	health = std::max(0, health - amount);
	return health <= 0;
}

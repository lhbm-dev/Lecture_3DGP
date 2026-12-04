#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Content.hpp"

/**
 * @class EnemyJetController
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 타이밍을 제어합니다.
 */
class EnemyJetController final : public TUK::Component
{
public:
	using Component::Component;

	void OnStart(TUK::SystemContext&) override;
	void OnUpdate(TUK::SystemContext&) override;
	void OnLateUpdate(TUK::SystemContext&) override;

	[[nodiscard]] TUK::f32 GetMoveSpeed() const noexcept;
	void                   SetMoveSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetRotationSpeed() const noexcept;
	void                   SetRotationSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetDirectionChangeInterval() const noexcept;
	void                   SetDirectionChangeInterval(TUK::f32 value) noexcept;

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

	[[nodiscard]] TUK::Entity* GetTarget() const noexcept;
	void                       SetTarget(TUK::Entity* value) noexcept;

	[[nodiscard]] TUK::f32 GetMinAltitude() const noexcept;
	void                   SetMinAltitude(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::i32 GetHealth() const noexcept;
	void                   SetHealth(TUK::i32 value) noexcept;
	[[nodiscard]] bool     IsAlive() const noexcept;
	bool                   TakeDamage(TUK::i32 amount = 1) noexcept;

private:
	void SelectRandomDirection();
	void UpdateTarget();
	void Fire(const TUK::Vector3D<TUK::f32>& direction);

	static constexpr TUK::i32 DEFAULT_HEALTH = 5;

	static constexpr TUK::f32 DEFAULT_MOVE_SPEED = 14.0f;
	static constexpr TUK::f32 DEFAULT_ROTATION_SPEED = 90.0f;
	static constexpr TUK::f32 DEFAULT_DIRECTION_CHANGE_INTERVAL = 3.0f;
	static constexpr TUK::f32 DEFAULT_MIN_ALTITUDE = 25.0f;

	static constexpr TUK::f32 DEFAULT_DETECTION_RANGE = 50.0f;
	static constexpr TUK::f32 DEFAULT_RELEASE_RANGE = 70.0f;
	static constexpr TUK::f32 DEFAULT_ATTACK_RANGE = 35.0f;
	static constexpr TUK::f32 DEFAULT_FIRE_INTERVAL = 1.0f;
	static constexpr TUK::f32 DEFAULT_BARRAGE_ANGLE = 8.0f;

	static constexpr TUK::f32                   DEFAULT_PROJECTILE_SPEED = 160.0f;
	static constexpr TUK::f32                   DEFAULT_PROJECTILE_LIFETIME = 5.0f;
	static inline const TUK::Vector3D<TUK::f32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 0.0f, 5.2f };

	TUK::i32 health = DEFAULT_HEALTH;

	TUK::f32 moveSpeed = DEFAULT_MOVE_SPEED;
	TUK::f32 rotationSpeed = DEFAULT_ROTATION_SPEED;
	TUK::f32 directionChangeInterval = DEFAULT_DIRECTION_CHANGE_INTERVAL;
	TUK::f32 minAltitude = DEFAULT_MIN_ALTITUDE;

	TUK::f32 detectionRange = DEFAULT_DETECTION_RANGE;
	TUK::f32 releaseRange = DEFAULT_RELEASE_RANGE;
	TUK::f32 attackRange = DEFAULT_ATTACK_RANGE;
	TUK::f32 fireInterval = DEFAULT_FIRE_INTERVAL;
	TUK::f32 barrageAngle = DEFAULT_BARRAGE_ANGLE;

	TUK::f32                projectileSpeed = DEFAULT_PROJECTILE_SPEED;
	TUK::f32                projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;
	TUK::Vector3D<TUK::f32> muzzleOffset = DEFAULT_MUZZLE_OFFSET;

	TUK::f32                  directionChangeTimeRemaining = 0.0f;
	TUK::f32                  fireTimeRemaining = 0.0f;
	TUK::Quaternion<TUK::f32> targetRotation{};
	TUK::Entity*              target = nullptr;

	const TUK::MeshAsset*     projectileMesh = nullptr;
	const TUK::MaterialAsset* projectileMaterial = nullptr;
};

inline TUK::f32 EnemyJetController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void EnemyJetController::SetMoveSpeed(TUK::f32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::f32 EnemyJetController::GetRotationSpeed() const noexcept
{
	return rotationSpeed;
}

inline void EnemyJetController::SetRotationSpeed(TUK::f32 value) noexcept
{
	rotationSpeed = value;
}

inline TUK::f32 EnemyJetController::GetDirectionChangeInterval() const noexcept
{
	return directionChangeInterval;
}

inline void EnemyJetController::SetDirectionChangeInterval(TUK::f32 value) noexcept
{
	directionChangeInterval = value;
}

inline TUK::f32 EnemyJetController::GetDetectionRange() const noexcept
{
	return detectionRange;
}

inline void EnemyJetController::SetDetectionRange(TUK::f32 value) noexcept
{
	detectionRange = value;
}

inline TUK::f32 EnemyJetController::GetReleaseRange() const noexcept
{
	return releaseRange;
}

inline void EnemyJetController::SetReleaseRange(TUK::f32 value) noexcept
{
	releaseRange = value;
}

inline TUK::f32 EnemyJetController::GetAttackRange() const noexcept
{
	return attackRange;
}

inline void EnemyJetController::SetAttackRange(TUK::f32 value) noexcept
{
	attackRange = value;
}

inline TUK::f32 EnemyJetController::GetFireInterval() const noexcept
{
	return fireInterval;
}

inline void EnemyJetController::SetFireInterval(TUK::f32 value) noexcept
{
	fireInterval = value;
}

inline TUK::f32 EnemyJetController::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

inline void EnemyJetController::SetProjectileSpeed(TUK::f32 value) noexcept
{
	projectileSpeed = value;
}

inline TUK::f32 EnemyJetController::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

inline void EnemyJetController::SetProjectileLifetime(TUK::f32 value) noexcept
{
	projectileLifetime = value;
}

inline TUK::f32 EnemyJetController::GetBarrageAngle() const noexcept
{
	return barrageAngle;
}

inline void EnemyJetController::SetBarrageAngle(TUK::f32 value) noexcept
{
	barrageAngle = value;
}

inline const TUK::Vector3D<TUK::f32>& EnemyJetController::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

inline void EnemyJetController::SetMuzzleOffset(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	muzzleOffset = value;
}

inline void EnemyJetController::SetTarget(TUK::Entity* value) noexcept
{
	target = value;
}

inline TUK::f32 EnemyJetController::GetMinAltitude() const noexcept
{
	return minAltitude;
}

inline void EnemyJetController::SetMinAltitude(TUK::f32 value) noexcept
{
	minAltitude = std::max(0.0f, value);
}

inline TUK::i32 EnemyJetController::GetHealth() const noexcept
{
	return health;
}

inline void EnemyJetController::SetHealth(TUK::i32 value) noexcept
{
	health = std::max(0, value);
}

inline bool EnemyJetController::IsAlive() const noexcept
{
	return health > 0;
}

inline bool EnemyJetController::TakeDamage(TUK::i32 amount) noexcept
{
	health = std::max(0, health - amount);
	return health <= 0;
}

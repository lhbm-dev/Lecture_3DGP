/**
 * @file
 * @brief 적 전차의 탐색, 지형 추종과 공격 동작을 구현합니다.
 */

#include "Precompiled.hpp"

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "EnemyTankController.hpp"

#include "ProjectileController.hpp"
#include "TerrainAlignment.hpp"

#include "Framework/Graphics.hpp"
#include "Framework/Content.hpp"

using namespace TUK;

void EnemyTankController::OnStart(SystemContext& systemContext)
{
	projectileMesh = systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<MeshAsset>(
		"Content/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh");
	projectileMaterial =
		systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<MaterialAsset>("Content/Materials/Bullets_M.tukmat");

	if (Entity* owner = GetOwner())
	{
		if (Transform* transform = owner->GetComponent<Transform>())
		{
			Vector3D<f32>         position = transform->GetWorldPosition();
			const Quaternion<f32> alignedRotation =
				AlignTankToTerrain(owner->GetWorld(), position, smoothedUp, wanderDirection, 1.0f);
			transform->SetWorldPosition(position);
			transform->SetWorldRotation(alignedRotation);
		}
	}
}

void EnemyTankController::OnUpdate(SystemContext& systemContext)
{
	Entity* owner = GetOwner();
	ASSERT_FMT(owner, "EnemyTankController 컴포넌트가 부착된 게임 오브젝트를 찾을 수 없습니다.");

	Transform* transform = owner->GetComponent<Transform>();
	if (!transform)
	{
		LOG_ERROR("유효한 Transform 컴포넌트를 찾을 수 없습니다.");
		return;
	}

	UpdateTarget();

	const f32           deltaTime = systemContext.GetEngineSubsystem<TimeSubsystem>()->GetDeltaTime();
	const Vector3D<f32> position = transform->GetWorldPosition();
	Vector3D<f32>       direction = wanderDirection;
	f32                 movementDistance = moveSpeed * deltaTime;
	bool                isChasing = false;

	const Entity*    player = GetTarget();
	const Transform* playerTransform = player ? player->GetComponent<Transform>() : nullptr;
	if (playerTransform)
	{
		Vector3D<f32> offset = playerTransform->GetWorldPosition() - position;
		offset.SetY(0.0f);
		const f32 distance = offset.GetMagnitude();
		isChasing = true;
		movementDistance = std::min(movementDistance, distance);
		if (!offset.IsZero())
		{
			direction = offset / distance;
		}
	}

	if (!isChasing)
	{
		wanderTimeRemaining -= deltaTime;
		if (wanderTimeRemaining <= 0.0f)
		{
			ChooseWanderDirection();
		}

		direction = wanderDirection;
	}

	Vector3D<f32>         nextPosition = position + direction * movementDistance;
	const f32             blendFactor = ComputeTiltBlendFactor(tiltAlignSpeed, deltaTime);
	const Quaternion<f32> alignedRotation =
		AlignTankToTerrain(owner->GetWorld(), nextPosition, smoothedUp, direction, blendFactor);

	transform->SetWorldRotation(alignedRotation);
	transform->SetWorldPosition(nextPosition);
}

void EnemyTankController::OnLateUpdate(SystemContext& systemContext)
{
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	if (!transform)
	{
		return;
	}

	fireTimeRemaining =
		std::max(0.0f, fireTimeRemaining - systemContext.GetEngineSubsystem<TimeSubsystem>()->GetDeltaTime());

	const Entity*    attackTarget = GetTarget();
	const Transform* targetTransform = attackTarget ? attackTarget->GetComponent<Transform>() : nullptr;
	if (!targetTransform)
	{
		return;
	}

	const Vector3D<f32> offset = targetTransform->GetWorldPosition() - transform->GetWorldPosition();
	if (offset.GetSqrMagnitude() <= attackRange * attackRange && fireTimeRemaining <= 0.0f)
	{
		const Vector3D<f32> muzzlePosition =
			transform->GetWorldPosition() + transform->GetWorldRotation() * muzzleOffset;
		const Vector3D<f32> aimPosition = targetTransform->GetWorldPosition() + aimOffset;
		const Vector3D<f32> direction = aimPosition - muzzlePosition;
		if (!direction.IsZero())
		{
			Fire(direction.GetNormalized());
			fireTimeRemaining = fireInterval;
		}
	}
}

Entity* EnemyTankController::GetTarget() const noexcept
{
	const World* world = GetOwner()->GetWorld();
	if (target && world)
	{
		for (const Entity* entity : world->GetEntities())
		{
			if (entity == target)
			{
				return !entity->IsDestroyed() && entity->IsEnabled() && entity->CompareTag("Player") ? target : nullptr;
			}
		}
	}

	return nullptr;
}

void EnemyTankController::ChooseWanderDirection()
{
	const f32 angle = Random::RandFloat(0.0f, 360.0f);
	wanderDirection = Quaternion<f32>::Euler(0.0f, angle, 0.0f) * Vector3D<f32>::GetForward();
	wanderTimeRemaining = wanderInterval;
}

void EnemyTankController::UpdateTarget()
{
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	World*           world = GetOwner()->GetWorld();
	if (!transform || !world)
	{
		target = nullptr;
		return;
	}

	target = GetTarget();
	if (target)
	{
		const Transform* targetTransform = target->GetComponent<Transform>();
		if (!targetTransform ||
			(targetTransform->GetWorldPosition() - transform->GetWorldPosition()).GetSqrMagnitude() >
				releaseRange * releaseRange)
		{
			target = nullptr;
		}
	}

	if (!target)
	{
		Entity*          player = world->FindEntityByTag("Player");
		const Transform* playerTransform = player ? player->GetComponent<Transform>() : nullptr;
		if (playerTransform && player->IsEnabled() &&
			(playerTransform->GetWorldPosition() - transform->GetWorldPosition()).GetSqrMagnitude() <=
				detectionRange * detectionRange)
		{
			target = player;
		}
	}
}

void EnemyTankController::Fire(const Vector3D<f32>& direction)
{
	World*           world = GetOwner()->GetWorld();
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	if (!world || !transform || !projectileMesh || !projectileMaterial)
	{
		return;
	}

	const Vector3D<f32>   position = transform->GetWorldPosition() + transform->GetWorldRotation() * muzzleOffset;
	const Vector3D<f32>   up = Vector3D<f32>::GetUp();
	const Vector3D<f32>   shotUp = std::abs(direction.Dot(up)) > 0.99f ? Vector3D<f32>::GetForward() : up;
	const Quaternion<f32> aimRotation = Quaternion<f32>::LookRotation(direction, shotUp);

	for (i32 index = -1; index <= 1; ++index)
	{
		const Quaternion<f32> rotation =
			aimRotation * Quaternion<f32>::Euler(0.0f, static_cast<f32>(index) * barrageAngle, 0.0f);
		const Vector3D<f32>   shotDirection = rotation * Vector3D<f32>::GetForward();
		const Quaternion<f32> projectileRotation = Quaternion<f32>::Euler(90.0f, 0.0f, 0.0f) * rotation;

		Entity* projectile = world->Instantiate(position, projectileRotation);
		projectile->SetName("Enemy Projectile");
		projectile->SetTag("EnemyProjectile");
		projectile->GetComponent<Transform>()->SetLocalScale(Vector3D<f32>(5.0f, 5.0f, 5.0f));

		MeshRenderer* renderer = projectile->AddComponent<MeshRenderer>();
		renderer->SetMesh(projectileMesh);
		renderer->SetMaterial(projectileMaterial);
		renderer->SetColor(ColorRGBA<f32>(1.0f, 0.3f, 0.2f, 1.0f));

		ProjectileController* controller = projectile->AddComponent<ProjectileController>();
		controller->SetLaunchPosition(position);
		controller->SetLaunchDirection(shotDirection);
		controller->SetMoveSpeed(projectileSpeed);
		controller->SetLifetime(projectileLifetime);
		controller->SetTargetTag("Player");
	}
}

/**
 * @file
 * @brief 광원의 활성 상태를 월드에 반영하고 조명에 사용할 방향을 계산합니다.
 */

#include "Precompiled.hpp"
#include "DirectionalLight.hpp"

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"

#include "../Objects/Entity.hpp"
#include "../Objects/Transform.hpp"
#include "../Objects/World.hpp"

namespace TUK
{
	void DirectionalLight::OnEnable([[maybe_unused]] SystemContext& systemContext)
	{
		if (Entity* owner = GetOwner())
		{
			if (World* world = owner->GetWorld())
			{
				world->AddDirectionalLight(this);
			}
		}
	}

	void DirectionalLight::OnDisable([[maybe_unused]] SystemContext& systemContext)
	{
		if (Entity* owner = GetOwner())
		{
			if (World* world = owner->GetWorld())
			{
				world->RemoveDirectionalLight(this);
			}
		}
	}

	Vector3D<f32> DirectionalLight::GetDirection() const noexcept
	{
		if (useTransformRotation)
		{
			const Entity* owner = GetOwner();
			if (owner)
			{
				const Transform* transform = owner->GetComponent<Transform>();
				if (transform)
				{
					const Quaternion<f32> rotation = transform->GetWorldRotation();
					const Vector3D<f32>   rotatedDirection = rotation * direction;
					if (!rotatedDirection.IsZero())
					{
						return rotatedDirection.GetNormalized();
					}
				}
			}
		}

		if (!direction.IsZero())
		{
			return direction.GetNormalized();
		}

		return Vector3D<f32>::GetDown();
	}

	DirectionalLightConstants DirectionalLight::GetConstants() const noexcept
	{
		return DirectionalLightConstants{ .direction = GetDirection(),
										  .intensity = intensity,
										  .color = GetEffectiveColor(),
										  .ambientColor = GetEffectiveAmbientColor() };
	}
}

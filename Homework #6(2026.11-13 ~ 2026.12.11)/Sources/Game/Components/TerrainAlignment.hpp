/**
 * @file
 * @brief 지형 높이와 법선을 캐릭터의 위치 및 회전에 반영하는 함수들을 정의합니다.
 */

#pragma once

#include <string_view>

#include "Framework/Math.hpp"
#include "Framework/Objects.hpp"

[[nodiscard]] inline const TUK::Terrain* FindTerrainByTag(
	const TUK::World* world,
	std::string_view  tag = "Terrain") noexcept
{
	if (!world)
	{
		return nullptr;
	}

	const TUK::Entity* terrainObject = world->FindEntityByTag(tag);
	if (!terrainObject)
	{
		return nullptr;
	}

	const TUK::Terrain* terrain = terrainObject->GetComponent<TUK::Terrain>();
	return (terrain && terrain->IsValid()) ? terrain : nullptr;
}

[[nodiscard]] inline TUK::Quaternion<TUK::f32> ExtractHorizontalYawRotation(
	const TUK::Quaternion<TUK::f32>& rotation) noexcept
{
	TUK::Vector3D<TUK::f32> horizontalForward = rotation * TUK::Vector3D<TUK::f32>::GetForward();
	horizontalForward.SetY(0.0f);
	if (horizontalForward.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		return TUK::Quaternion<TUK::f32>::GetIdentity();
	}

	horizontalForward.Normalize();
	return TUK::Quaternion<TUK::f32>::LookRotation(horizontalForward, TUK::Vector3D<TUK::f32>::GetUp());
}

[[nodiscard]] inline TUK::f32 ComputeTiltBlendFactor(TUK::f32 alignSpeed, TUK::f32 deltaTime) noexcept
{
	if (alignSpeed <= 0.0f)
	{
		return 1.0f;
	}

	return TUK::Mathf::Clamp(alignSpeed * deltaTime, 0.0f, 1.0f);
}

[[nodiscard]] inline TUK::Quaternion<TUK::f32> ComputeSlopeAlignedRotation(
	const TUK::Vector3D<TUK::f32>& forwardDirection,
	const TUK::Vector3D<TUK::f32>& surfaceNormal) noexcept
{
	TUK::Vector3D<TUK::f32> up = surfaceNormal;
	if (up.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		up = TUK::Vector3D<TUK::f32>::GetUp();
	}
	else
	{
		up.Normalize();
	}

	TUK::Vector3D<TUK::f32> alignedForward = TUK::Vector3D<TUK::f32>::ProjectOnPlane(forwardDirection, up);
	if (alignedForward.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		alignedForward = forwardDirection;
	}

	if (alignedForward.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		alignedForward = TUK::Vector3D<TUK::f32>::GetForward();
	}
	else
	{
		alignedForward.Normalize();
	}

	return TUK::Quaternion<TUK::f32>::LookRotation(alignedForward, up);
}

[[nodiscard]] inline TUK::Quaternion<TUK::f32> AlignTankToTerrain(
	const TUK::World*              world,
	TUK::Vector3D<TUK::f32>&       worldPosition,
	TUK::Vector3D<TUK::f32>&       smoothedUp,
	const TUK::Vector3D<TUK::f32>& forwardDirection,
	TUK::f32                       blendFactor) noexcept
{
	TUK::Vector3D<TUK::f32> targetUp = TUK::Vector3D<TUK::f32>::GetUp();
	if (const TUK::Terrain* terrain = FindTerrainByTag(world))
	{
		worldPosition.SetY(terrain->SampleHeightAtWorldPosition(worldPosition));
		targetUp = terrain->SampleNormalAtWorldPosition(worldPosition);
	}

	const TUK::f32 clampedBlend = TUK::Mathf::Clamp(blendFactor, 0.0f, 1.0f);
	if (smoothedUp.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		smoothedUp = targetUp;
	}
	else
	{
		smoothedUp = TUK::Vector3D<TUK::f32>::Slerp(smoothedUp, targetUp, clampedBlend);
	}

	if (smoothedUp.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		smoothedUp = TUK::Vector3D<TUK::f32>::GetUp();
	}
	else
	{
		smoothedUp.Normalize();
	}

	return ComputeSlopeAlignedRotation(forwardDirection, smoothedUp);
}

#pragma once

#include <string>
#include <string_view>

#include "Framework/Objects.hpp"

/**
 * @class ProjectileController
 * @brief 발사체 이동과 명중 판정을 처리하고 피격 효과와 대상 파괴를 연결합니다.
 */
class ProjectileController final : public TUK::Component
{
public:
	using Component::Component;

	void OnStart(TUK::SystemContext&) override;
	void OnUpdate(TUK::SystemContext&) override;

	[[nodiscard]] const TUK::Vector3D<TUK::f32>& GetLaunchPosition() const noexcept;
	void                                         SetLaunchPosition(const TUK::Vector3D<TUK::f32>& value) noexcept;

	[[nodiscard]] const TUK::Vector3D<TUK::f32>& GetLaunchDirection() const noexcept;
	void                                         SetLaunchDirection(const TUK::Vector3D<TUK::f32>& value) noexcept;

	[[nodiscard]] TUK::f32 GetMoveSpeed() const noexcept;
	void                   SetMoveSpeed(TUK::f32 value) noexcept;

	[[nodiscard]] TUK::f32 GetLifetime() const noexcept;
	void                   SetLifetime(TUK::f32 value) noexcept;

	[[nodiscard]] std::string_view GetTargetTag() const noexcept;
	void                           SetTargetTag(std::string_view value) noexcept;

	[[nodiscard]] TUK::f32 GetElapsedTime() const noexcept;
	void                   SetElapsedTime(TUK::f32 value) noexcept;

private:
	static void DestroyHierarchy(TUK::Entity* entity) noexcept;

	TUK::Vector3D<TUK::f32> launchPosition = TUK::Vector3D<TUK::f32>::GetZero();
	TUK::Vector3D<TUK::f32> launchDirection = TUK::Vector3D<TUK::f32>::GetForward();
	TUK::f32                moveSpeed = 0.0f;
	TUK::f32                lifetime = 0.0f;
	std::string             targetTag;

	TUK::f32 elapsedTime = 0.0f;
};

inline const TUK::Vector3D<TUK::f32>& ProjectileController::GetLaunchPosition() const noexcept
{
	return launchPosition;
}

inline void ProjectileController::SetLaunchPosition(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	launchPosition = value;
	if (TUK::Entity* owner = GetOwner())
	{
		if (TUK::Transform* transform = owner->GetComponent<TUK::Transform>())
		{
			transform->SetWorldPosition(value);
		}
	}
}

inline const TUK::Vector3D<TUK::f32>& ProjectileController::GetLaunchDirection() const noexcept
{
	return launchDirection;
}

inline void ProjectileController::SetLaunchDirection(const TUK::Vector3D<TUK::f32>& value) noexcept
{
	launchDirection = value.IsZero() ? TUK::Vector3D<TUK::f32>::GetForward() : value.GetNormalized();
}

inline TUK::f32 ProjectileController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void ProjectileController::SetMoveSpeed(TUK::f32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::f32 ProjectileController::GetLifetime() const noexcept
{
	return lifetime;
}

inline void ProjectileController::SetLifetime(TUK::f32 value) noexcept
{
	lifetime = value;
}

inline std::string_view ProjectileController::GetTargetTag() const noexcept
{
	return targetTag;
}

inline void ProjectileController::SetTargetTag(std::string_view value) noexcept
{
	targetTag = value;
}

inline TUK::f32 ProjectileController::GetElapsedTime() const noexcept
{
	return elapsedTime;
}

inline void ProjectileController::SetElapsedTime(TUK::f32 value) noexcept
{
	elapsedTime = value;
}

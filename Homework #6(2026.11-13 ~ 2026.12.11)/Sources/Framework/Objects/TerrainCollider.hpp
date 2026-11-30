#pragma once

#include "Collider.hpp"

namespace TUK
{
	class TerrainContent;

	class TerrainCollider final : public Collider
	{
	public:
		using Collider::Collider;
		using Collider::Intersects;

#ifdef _DEBUG
		void OnAwake(SystemContext&) override;
		void OnDrawGizmos(SystemContext&, GPUCommandBuffer& commandBuffer) override;
#endif

		[[nodiscard]] const TerrainContent* GetTerrain() const noexcept;
		void SetTerrain(const TerrainContent* value) noexcept;

		[[nodiscard]] bool IsValid() const noexcept override;

		[[nodiscard]] BoundingBox GetWorldBounds() const noexcept override;

		[[nodiscard]] bool Intersects(const BoundingSphere& sphere) const noexcept override;
		[[nodiscard]] bool Intersects(const BoundingOrientedBox& box) const noexcept override;

		[[nodiscard]] bool Raycast(
			const Vector3D<f32>& origin,
			const Vector3D<f32>& direction,
			f32& distance,
			f32 maxDistance = std::numeric_limits<f32>::max()) const noexcept override;

	private:
		const TerrainContent* content = nullptr;
	};
}

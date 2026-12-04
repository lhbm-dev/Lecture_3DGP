#pragma once

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;

	/**
	 * @class MeshRenderer
	 * @brief 월드 변환과 머티리얼을 사용해 메시의 그리기 명령을 기록합니다.
	 */
	class MeshRenderer final : public Component
	{
	public:
		using Component::Component;

		void OnRender(SystemContext&, GPUCommandBuffer& commandBuffer) override;

		[[nodiscard]] const MeshAsset* GetMesh() const noexcept;
		void                           SetMesh(const MeshAsset* value) noexcept;

		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;
		void                               SetMaterial(const MaterialAsset* value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetColor() const noexcept;
		void                                SetColor(const ColorRGBA<f32>& value) noexcept;

	private:
		ColorRGBA<f32>       color = ColorRGBA<f32>::GetWhite();
		const MeshAsset*     mesh = nullptr;
		const MaterialAsset* material = nullptr;
	};

	inline const MeshAsset* MeshRenderer::GetMesh() const noexcept
	{
		return mesh;
	}

	inline void MeshRenderer::SetMesh(const MeshAsset* value) noexcept
	{
		mesh = value;
	}

	inline const MaterialAsset* MeshRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	inline void MeshRenderer::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<f32>& MeshRenderer::GetColor() const noexcept
	{
		return color;
	}

	inline void MeshRenderer::SetColor(const ColorRGBA<f32>& value) noexcept
	{
		color = value;
	}
}

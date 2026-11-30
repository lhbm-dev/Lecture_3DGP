#pragma once

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class MaterialContent;
	class MeshContent;

	class MeshRenderer final : public Component
	{
	public:
		using Component::Component;

		void OnRender(SystemContext&, GPUCommandBuffer& commandBuffer) override;

		[[nodiscard]] const MeshContent* GetMesh() const noexcept;
		void SetMesh(const MeshContent* value) noexcept;

		[[nodiscard]] const MaterialContent* GetMaterial() const noexcept;
		void SetMaterial(const MaterialContent* value) noexcept;

		[[nodiscard]] const ColorRGBA<f32>& GetColor() const noexcept;
		void SetColor(const ColorRGBA<f32>& value) noexcept;

	private:
		ColorRGBA<f32> color = ColorRGBA<f32>::GetWhite();
		const MeshContent* mesh = nullptr;
		const MaterialContent* material = nullptr;
	};

	inline const MeshContent* MeshRenderer::GetMesh() const noexcept
	{
		return mesh;
	}

	inline void MeshRenderer::SetMesh(const MeshContent* value) noexcept
	{
		mesh = value;
	}

	inline const MaterialContent* MeshRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	inline void MeshRenderer::SetMaterial(const MaterialContent* value) noexcept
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

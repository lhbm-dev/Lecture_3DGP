#pragma once

#include "../Core/Common.hpp"

#include "../Graphics/GPUMesh.hpp"
#include "../Graphics/MeshVertex.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"

#include "Content.hpp"

namespace TUK
{
	class MeshContent final : public Content
	{
	public:
		explicit MeshContent(std::filesystem::path path, GPUMesh&& gpuMesh) noexcept;

		[[nodiscard]] const Vector3D<f32>& GetBoundsCenter() const noexcept;
		void SetBoundsCenter(const Vector3D<f32>& value) noexcept;

		[[nodiscard]] const Vector3D<f32>& GetBoundsExtents() const noexcept;
		void SetBoundsExtents(const Vector3D<f32>& value) noexcept;

		[[nodiscard]] std::span<const Vector3D<f32>> GetPositions() const noexcept;
		void SetPositions(std::vector<Vector3D<f32>>&& value) noexcept;

		[[nodiscard]] std::span<const ColorRGBA<f32>> GetColors() const noexcept;
		void SetColors(std::vector<ColorRGBA<f32>>&& value) noexcept;

		[[nodiscard]] std::span<const Vector3D<f32>> GetNormals() const noexcept;
		void SetNormals(std::vector<Vector3D<f32>>&& value) noexcept;

		[[nodiscard]] std::span<const Vector2D<f32>> GetTextureCoords() const noexcept;
		void SetTextureCoords(std::vector<Vector2D<f32>>&& value) noexcept;

		[[nodiscard]] std::span<const MeshVertex> GetVertices() const noexcept;
		void SetVertices(std::vector<MeshVertex>&& value) noexcept;

		[[nodiscard]] std::span<const u32> GetIndices() const noexcept;
		void SetIndices(std::vector<u32>&& value) noexcept;

		[[nodiscard]] const GPUMesh& GetGPUMesh() const noexcept;

	private:
		Vector3D<f32> boundsCenter{};
		Vector3D<f32> boundsExtents{};
		std::vector<Vector3D<f32>> positions;
		std::vector<ColorRGBA<f32>> colors;
		std::vector<Vector3D<f32>> normals;
		std::vector<Vector2D<f32>> textureCoords;
		std::vector<MeshVertex> vertices;
		std::vector<u32> indices;
		GPUMesh gpuMesh;
	};

	inline MeshContent::MeshContent(std::filesystem::path path, GPUMesh&& gpuMesh) noexcept
		: Content(std::move(path))
		, gpuMesh(std::move(gpuMesh))
	{
	}

	inline const Vector3D<f32>& MeshContent::GetBoundsCenter() const noexcept
	{
		return boundsCenter;
	}

	inline void MeshContent::SetBoundsCenter(const Vector3D<f32>& value) noexcept
	{
		boundsCenter = value;
	}

	inline const Vector3D<f32>& MeshContent::GetBoundsExtents() const noexcept
	{
		return boundsExtents;
	}

	inline void MeshContent::SetBoundsExtents(const Vector3D<f32>& value) noexcept
	{
		boundsExtents = value;
	}

	inline std::span<const Vector3D<f32>> MeshContent::GetPositions() const noexcept
	{
		return positions;
	}

	inline void MeshContent::SetPositions(std::vector<Vector3D<f32>>&& value) noexcept
	{
		positions = std::move(value);
	}

	inline std::span<const ColorRGBA<f32>> MeshContent::GetColors() const noexcept
	{
		return colors;
	}

	inline void MeshContent::SetColors(std::vector<ColorRGBA<f32>>&& value) noexcept
	{
		colors = std::move(value);
	}

	inline std::span<const Vector3D<f32>> MeshContent::GetNormals() const noexcept
	{
		return normals;
	}

	inline void MeshContent::SetNormals(std::vector<Vector3D<f32>>&& value) noexcept
	{
		normals = std::move(value);
	}

	inline std::span<const Vector2D<f32>> MeshContent::GetTextureCoords() const noexcept
	{
		return textureCoords;
	}

	inline void MeshContent::SetTextureCoords(std::vector<Vector2D<f32>>&& value) noexcept
	{
		textureCoords = std::move(value);
	}

	inline std::span<const MeshVertex> MeshContent::GetVertices() const noexcept
	{
		return vertices;
	}

	inline void MeshContent::SetVertices(std::vector<MeshVertex>&& value) noexcept
	{
		vertices = std::move(value);
	}

	inline std::span<const u32> MeshContent::GetIndices() const noexcept
	{
		return indices;
	}

	inline void MeshContent::SetIndices(std::vector<u32>&& value) noexcept
	{
		indices = std::move(value);
	}

	inline const GPUMesh& MeshContent::GetGPUMesh() const noexcept
	{
		return gpuMesh;
	}
}

#pragma once

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "Content.hpp"

namespace TUK
{
	class MaterialContent;
	class MeshContent;

	struct Submodel final
	{
		i32 parentIndex = -1;
		std::string name;

		Vector3D<f32> localPosition{ 0.0f, 0.0f, 0.0f };
		Quaternion<f32> localRotation{ 0.0f, 0.0f, 0.0f, 1.0f };
		Vector3D<f32> localScale{ 1.0f, 1.0f, 1.0f };

		const MeshContent* mesh = nullptr;
		const MaterialContent* material = nullptr;
	};

	class ModelContent final : public Content
	{
	public:
		explicit ModelContent(
			std::filesystem::path path,
			std::vector<Submodel>&& submodels) noexcept;

		[[nodiscard]] std::span<const Submodel> GetSubmodels() const noexcept;

	private:
		std::vector<Submodel> submodels;
	};

	inline ModelContent::ModelContent(
		std::filesystem::path path,
		std::vector<Submodel>&& submodels) noexcept
		: Content(std::move(path))
		, submodels(std::move(submodels))
	{
	}

	inline std::span<const Submodel> ModelContent::GetSubmodels() const noexcept
	{
		return submodels;
	}
}

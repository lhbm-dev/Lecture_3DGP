#pragma once

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "Asset.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;

	/**
	 * @struct Submodel
	 * @brief 모델 계층의 로컬 변환과 메시 및 머티리얼 참조를 정의합니다.
	 */
	struct Submodel final
	{
		i32         parentIndex = -1;
		std::string name;

		Vector3D<f32>   localPosition{ 0.0f, 0.0f, 0.0f };
		Quaternion<f32> localRotation{ 0.0f, 0.0f, 0.0f, 1.0f };
		Vector3D<f32>   localScale{ 1.0f, 1.0f, 1.0f };

		const MeshAsset*     mesh = nullptr;
		const MaterialAsset* material = nullptr;
	};

	/**
	 * @class ModelAsset
	 * @brief 여러 서브모델을 포함한 모델의 계층과 시각적 구성을 제공합니다.
	 */
	class ModelAsset final : public Asset
	{
	public:
		explicit ModelAsset(std::filesystem::path path, std::vector<Submodel>&& modelParts) noexcept;

		[[nodiscard]] std::span<const Submodel> GetSubmodels() const noexcept;

	private:
		std::vector<Submodel> submodels;
	};

	inline ModelAsset::ModelAsset(std::filesystem::path path, std::vector<Submodel>&& modelParts) noexcept
		: Asset(std::move(path))
		, submodels(std::move(modelParts))
	{
	}

	inline std::span<const Submodel> ModelAsset::GetSubmodels() const noexcept
	{
		return submodels;
	}
}

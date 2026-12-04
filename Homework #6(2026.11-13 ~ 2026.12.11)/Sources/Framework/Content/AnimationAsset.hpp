#pragma once

#include "../Core/Common.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @struct AnimationFrame
	 * @brief 키 프레임의 시각과 위치, 회전 및 크기 값을 정의합니다.
	 */
	struct AnimationFrame final
	{
		f32                time = 0.0f;
		std::array<f32, 3> position{};
		std::array<f32, 4> rotation{};
		std::array<f32, 3> scale{};
	};

	/**
	 * @struct AnimationTransform
	 * @brief 대상 노드 경로와 해당 노드의 키 프레임 목록을 정의합니다.
	 */
	struct AnimationTransform final
	{
		std::string                 path;
		std::vector<AnimationFrame> frames;
	};

	/**
	 * @class AnimationAsset
	 * @brief 프레임과 변환 트랙을 보관하고 재생에 필요한 타이밍을 제공합니다.
	 */
	class AnimationAsset final : public Asset
	{
	public:
		explicit AnimationAsset(
			std::filesystem::path             path,
			std::string                       animationName,
			f32                               duration,
			f32                               sampleRate,
			std::vector<AnimationTransform>&& animationTransforms) noexcept;

		[[nodiscard]] const std::string&                  GetName() const noexcept;
		[[nodiscard]] f32                                 GetLength() const noexcept;
		[[nodiscard]] f32                                 GetFrameRate() const noexcept;
		[[nodiscard]] std::span<const AnimationTransform> GetTransforms() const noexcept;

	private:
		std::string                     name;
		f32                             length = 0.0f;
		f32                             frameRate = 0.0f;
		std::vector<AnimationTransform> transforms;
	};

	inline AnimationAsset::AnimationAsset(
		std::filesystem::path             path,
		std::string                       animationName,
		f32                               duration,
		f32                               sampleRate,
		std::vector<AnimationTransform>&& animationTransforms) noexcept
		: Asset(std::move(path))
		, name(std::move(animationName))
		, length(duration)
		, frameRate(sampleRate)
		, transforms(std::move(animationTransforms))
	{
	}

	inline const std::string& AnimationAsset::GetName() const noexcept
	{
		return name;
	}

	inline f32 AnimationAsset::GetLength() const noexcept
	{
		return length;
	}

	inline f32 AnimationAsset::GetFrameRate() const noexcept
	{
		return frameRate;
	}

	inline std::span<const AnimationTransform> AnimationAsset::GetTransforms() const noexcept
	{
		return transforms;
	}
}

#pragma once

#include "Framework/Resources.hpp"

namespace Assets
{
	void Initialize(TUK::AssetSubsystem* subsystem) noexcept;
	void Release() noexcept;

	[[nodiscard]] TUK::AssetSubsystem* GetSubsystem() noexcept;

	template <std::derived_from<TUK::Asset> TAsset>
	[[nodiscard]] const TAsset* LoadAsset(const std::filesystem::path& path);

	void UnloadAsset(const std::filesystem::path& path);
	void UnloadAllAssets() noexcept;
}

template <std::derived_from<TUK::Asset> TAsset>
inline const TAsset* Assets::LoadAsset(const std::filesystem::path& path)
{
	TUK::AssetSubsystem* subsystem = GetSubsystem();
	return subsystem ? subsystem->LoadAsset<TAsset>(path) : nullptr;
}

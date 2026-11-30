#pragma once

#include "Framework/Content.hpp"

namespace Contents
{
	void Initialize(TUK::ContentSubsystem* subsystem) noexcept;
	void Release() noexcept;

	[[nodiscard]] TUK::ContentSubsystem* GetSubsystem() noexcept;

	template <std::derived_from<TUK::Content> TContent>
	[[nodiscard]] const TContent* LoadContent(const std::filesystem::path& path);

	void UnloadContent(const std::filesystem::path& path);
	void UnloadAllContent() noexcept;
}

template <std::derived_from<TUK::Content> TContent>
inline const TContent* Contents::LoadContent(const std::filesystem::path& path)
{
	TUK::ContentSubsystem* subsystem = GetSubsystem();
	return subsystem ? subsystem->LoadContent<TContent>(path) : nullptr;
}

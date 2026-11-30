#include "Precompiled.hpp"
#include "Contents.hpp"

using namespace TUK;

namespace
{
	ContentSubsystem* contentSubsystem = nullptr;
}

namespace Contents
{
	void Initialize(ContentSubsystem* subsystem) noexcept
	{
		contentSubsystem = subsystem;
	}

	void Release() noexcept
	{
		contentSubsystem = nullptr;
	}

	ContentSubsystem* GetSubsystem() noexcept
	{
		return contentSubsystem;
	}

	void UnloadContent(const std::filesystem::path& path)
	{
		if (contentSubsystem)
		{
			contentSubsystem->UnloadContent(path);
		}
	}

	void UnloadAllContent() noexcept
	{
		if (contentSubsystem)
		{
			contentSubsystem->UnloadAllContent();
		}
	}
}

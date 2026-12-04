/**
 * @file
 * @brief 등록된 이름을 월드로 해석하고 전환 객체를 통해 교체를 요청합니다.
 */

#include "Precompiled.hpp"
#include "WorldManager.hpp"

using namespace TUK;

WorldTransition* WorldManager::GetOrCreateTransition(World* world)
{
	if (!world)
	{
		return nullptr;
	}

	if (Entity* transitionObject = world->FindEntityByName("Scene Transition"))
	{
		if (WorldTransition* transition = transitionObject->GetComponent<WorldTransition>())
		{
			return transition;
		}
	}

	Entity* transitionObject = world->Instantiate();
	transitionObject->SetName("Scene Transition");
	transitionObject->SetDontDestroyOnLoad(true);

	return transitionObject->AddComponent<WorldTransition>();
}

void WorldManager::Initialize(WorldSubsystem* subsystem) noexcept
{
	ASSERT_FMT(subsystem, "월드 서브시스템이 nullptr입니다.");

	worldSubsystem = subsystem;
	if (World* currentWorld = worldSubsystem->GetCurrentWorld(); currentWorld && currentWorld->IsEntered())
	{
		[[maybe_unused]] WorldTransition* created = GetOrCreateTransition(currentWorld);
	}
	else
	{
		enterWorldListenerId = worldSubsystem->OnEnterWorld().AddListener([this](World* enteredWorld)
		{
			[[maybe_unused]] WorldTransition* created = GetOrCreateTransition(enteredWorld);
		});
	}
}

void WorldManager::Release() noexcept
{
	if (worldSubsystem && enterWorldListenerId != 0)
	{
		worldSubsystem->OnEnterWorld().RemoveListener(enterWorldListenerId);
		enterWorldListenerId = 0;
	}

	worldsByName.clear();
	worldSubsystem = nullptr;
}

World* WorldManager::AddWorld(std::string_view name, std::unique_ptr<World> world)
{
	if (!worldSubsystem)
	{
		return nullptr;
	}

	World* addedWorld = worldSubsystem->AddWorld(std::move(world));
	if (addedWorld && !name.empty())
	{
		worldsByName.insert_or_assign(std::string(name), addedWorld);
	}

	return addedWorld;
}

World* WorldManager::FindWorldByName(std::string_view name) noexcept
{
	const auto result = worldsByName.find(std::string(name));
	return result != worldsByName.end() ? result->second : nullptr;
}

bool WorldManager::LoadWorld(World* targetWorld, f32 duration)
{
	if (!worldSubsystem)
	{
		return false;
	}

	if (duration <= 0.0f)
	{
		return worldSubsystem->RequestWorldChange(targetWorld);
	}

	WorldTransition* transition = GetOrCreateTransition(worldSubsystem->GetCurrentWorld());
	return transition && transition->Go(targetWorld, duration);
}

bool WorldManager::LoadWorld(std::string_view name, f32 duration)
{
	World* targetWorld = FindWorldByName(name);
	if (!targetWorld)
	{
		LOG_ERROR("등록되지 않은 씬입니다: {}", name);
		return false;
	}

	return LoadWorld(targetWorld, duration);
}

/**
 * @file
 * @brief 현재 월드의 갱신과 전환 사이에서 유지해야 할 엔티티의 이동을 처리합니다.
 */

#include "Precompiled.hpp"
#include "WorldSubsystem.hpp"

#include "../Core/Common.hpp"

#include "Entity.hpp"
#include "World.hpp"

namespace TUK
{
	WorldSubsystem::~WorldSubsystem() noexcept
	{
		worlds.clear();
	}

	World* WorldSubsystem::AddWorld(std::unique_ptr<World> world)
	{
		ASSERT_FMT(world, "world이 nullptr입니다.");
		ASSERT_FMT(!currentWorld, "currentWorld가 이미 설정되어 있습니다.");

		World* result = world.get();
		worlds.push_back(std::move(world));
		return result;
	}

	bool WorldSubsystem::RequestWorldChange(World* targetWorld) noexcept
	{
		if (!targetWorld || targetWorld == currentWorld)
		{
			return false;
		}

		const bool isRegistered = std::ranges::any_of(
			worlds,
			[targetWorld](const std::unique_ptr<World>& world)
		{
			return world.get() == targetWorld;
		});
		if (!isRegistered)
		{
			return false;
		}

		nextWorld = targetWorld;
		return true;
	}

	void WorldSubsystem::ExitWorld()
	{
		nextWorld = nullptr;
		ExitCurrentWorld();
		nextWorld = nullptr;
	}

	void WorldSubsystem::PreRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		if (currentWorld)
		{
			currentWorld->PreRender(systemContext, commandBuffer);
		}
	}

	void WorldSubsystem::Render(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		if (currentWorld)
		{
			currentWorld->Render(systemContext, commandBuffer);
		}
	}

	void WorldSubsystem::PostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		if (currentWorld)
		{
			currentWorld->PostRender(systemContext, commandBuffer);
		}
	}

	SystemStatus WorldSubsystem::OnStartup([[maybe_unused]] SystemContext& systemContext)
	{
		if (worlds.empty())
		{
			return SystemStatus::FAILURE;
		}

		currentWorld = worlds.front().get();
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnEarlyUpdate(SystemContext& systemContext)
	{
		std::vector<std::unique_ptr<Entity>> persistentEntities;
		if (nextWorld)
		{
			if (nextWorld != currentWorld)
			{
				if (currentWorld)
				{
					persistentEntities = currentWorld->ExtractPersistentEntities();
				}
				ExitCurrentWorld();
			}
			currentWorld = std::exchange(nextWorld, nullptr);
		}

		if (!currentWorld)
		{
			return SystemStatus::SUCCESS;
		}

		if (!currentWorld->IsEntered())
		{
			World* enteringWorld = currentWorld;
			enteringWorld->Enter(systemContext);
			if (currentWorld == enteringWorld && !persistentEntities.empty())
			{
				enteringWorld->AdoptEntities(std::move(persistentEntities));
			}
			if (currentWorld == enteringWorld)
			{
				onEnterWorld.Broadcast(enteringWorld);
				NotifyIfWorldExited(enteringWorld);
			}
		}
		else if (!persistentEntities.empty())
		{
			currentWorld->AdoptEntities(std::move(persistentEntities));
		}

		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->EarlyUpdate();
			NotifyIfWorldExited(updatingWorld);
		}
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnFixedUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->FixedUpdate();
			NotifyIfWorldExited(updatingWorld);
		}
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->Update();
			NotifyIfWorldExited(updatingWorld);
		}
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnLateUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->LateUpdate();
			NotifyIfWorldExited(updatingWorld);
		}
		return currentWorld || nextWorld ? SystemStatus::CONTINUE : SystemStatus::SUCCESS;
	}

	void WorldSubsystem::OnShutdown([[maybe_unused]] SystemContext& systemContext)
	{
		ExitWorld();
		onEnterWorld.Clear();
		onExitWorld.Clear();
		worlds.clear();
	}

	void WorldSubsystem::ExitCurrentWorld()
	{
		World* exitingWorld = std::exchange(currentWorld, nullptr);
		if (exitingWorld && exitingWorld->IsEntered())
		{
			exitingWorld->Exit();
			onExitWorld.Broadcast(exitingWorld);
		}
	}

	void WorldSubsystem::NotifyIfWorldExited(World* world)
	{
		if (currentWorld == world && !world->IsEntered())
		{
			currentWorld = nullptr;
			onExitWorld.Broadcast(world);
		}
	}
}

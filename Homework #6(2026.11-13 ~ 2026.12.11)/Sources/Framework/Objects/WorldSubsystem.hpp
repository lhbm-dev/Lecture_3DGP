#pragma once

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

namespace TUK
{
	class GPUCommandBuffer;
	class World;

	/**
	 * @class WorldSubsystem
	 * @brief 월드 등록과 전환을 관리하고 현재 월드의 프레임을 진행합니다.
	 */
	class WorldSubsystem : public AppSubsystem
	{
	public:
		WorldSubsystem() noexcept;
		~WorldSubsystem() noexcept override;

		World* AddWorld(std::unique_ptr<World> world);
		void   ExitWorld();

		/**
		 * @brief 등록된 대상 월드로의 교체를 다음 갱신 단계에 예약합니다.
		 * @param[in] targetWorld 전환할 등록 월드의 비소유 포인터
		 * @return 전환 요청이 등록됐는지 여부
		 */
		[[nodiscard]] bool RequestWorldChange(World* targetWorld) noexcept;

		[[nodiscard]] Delegate<World*>& OnEnterWorld() noexcept;
		[[nodiscard]] Delegate<World*>& OnExitWorld() noexcept;

		[[nodiscard]] World*       GetCurrentWorld() noexcept;
		[[nodiscard]] const World* GetCurrentWorld() const noexcept;

		void PreRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void Render(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void PostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) override;
		void         OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

	private:
		void ExitCurrentWorld();
		void NotifyIfWorldExited(World* world);

		std::vector<std::unique_ptr<World>> worlds;
		World*                              currentWorld = nullptr;
		World*                              nextWorld = nullptr;

		Delegate<World*> onEnterWorld;
		Delegate<World*> onExitWorld;
	};

	inline WorldSubsystem::WorldSubsystem() noexcept
		: AppSubsystem(20)
		, worlds()
	{
	}

	inline Delegate<World*>& WorldSubsystem::OnEnterWorld() noexcept
	{
		return onEnterWorld;
	}

	inline Delegate<World*>& WorldSubsystem::OnExitWorld() noexcept
	{
		return onExitWorld;
	}

	inline World* WorldSubsystem::GetCurrentWorld() noexcept
	{
		return currentWorld;
	}

	inline const World* WorldSubsystem::GetCurrentWorld() const noexcept
	{
		return currentWorld;
	}
}

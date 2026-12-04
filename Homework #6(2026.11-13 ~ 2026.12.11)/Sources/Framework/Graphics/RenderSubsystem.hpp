#pragma once

#include "../Core/Common.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "../Platform/Display.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUDevice.hpp"
#include "GPUFence.hpp"
#include "GPUSwapChain.hpp"

namespace TUK
{
	struct DisplayCreateEvent;
	struct DisplayCloseEvent;

	class RenderSubsystem : public EngineSubsystem
	{
	public:
		RenderSubsystem() noexcept;

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnPreTick([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnTick([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnPostTick([[maybe_unused]] SystemContext& systemContext) override;
		void         OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

		[[nodiscard]] Delegate<SystemContext&, GPUCommandBuffer&>& OnRender() noexcept;

		void OnDisplayCreate(const DisplayCreateEvent& event);
		void OnDisplayClose(const DisplayCloseEvent& event);

		[[nodiscard]] GPUDevice&       GetDevice() noexcept;
		[[nodiscard]] const GPUDevice& GetDevice() const noexcept;

	private:
		[[nodiscard]] std::expected<GPUDevice, std::string> CreateDevice() const;

		std::optional<GPUDevice>                      device;
		std::optional<GPUCommandBuffer>               commandBuffer;
		std::unordered_map<Display::ID, GPUSwapChain> swapChains;
		std::optional<GPUFence>                       fence;

		Delegate<SystemContext&, GPUCommandBuffer&> onRender;
	};

	inline RenderSubsystem::RenderSubsystem() noexcept
		: EngineSubsystem(20)
	{
	}

	inline Delegate<SystemContext&, GPUCommandBuffer&>& RenderSubsystem::OnRender() noexcept
	{
		return onRender;
	}

	inline GPUDevice& RenderSubsystem::GetDevice() noexcept
	{
		return *device;
	}

	inline const GPUDevice& RenderSubsystem::GetDevice() const noexcept
	{
		return *device;
	}
}

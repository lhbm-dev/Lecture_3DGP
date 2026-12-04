/**
 * @file
 * @brief 전환 화면을 그리며 월드 변경 요청이 실행되는 시점을 제어합니다.
 */

#include "Precompiled.hpp"
#include "WorldTransition.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"

using namespace TUK;

void WorldTransition::OnAwake(SystemContext& systemContext)
{
	Transition::OnAwake(systemContext);

	worlds = systemContext.GetAppSubsystem<WorldSubsystem>();
	input = systemContext.GetAppSubsystem<InputSubsystem>();

	if (worlds && exitWorldListenerId == 0)
	{
		exitWorldListenerId = worlds->OnExitWorld().AddListener([this]([[maybe_unused]] World* exitedWorld)
		{
			material = nullptr;
		});
	}

	if (!material && !materialPath.empty())
	{
		material = systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<MaterialAsset>(materialPath);
	}
}

void WorldTransition::OnPostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
{
	const f32 opacity = GetProgress();
	if (opacity <= 0.0f)
	{
		return;
	}

	if (!material && !materialPath.empty())
	{
		material = systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<MaterialAsset>(materialPath);
	}

	if (!material)
	{
		return;
	}

	const D3D12_RECT&      bounds = commandBuffer.GetActiveTargetBounds();
	const CD3DX12_VIEWPORT viewport(
		static_cast<f32>(bounds.left),
		static_cast<f32>(bounds.top),
		static_cast<f32>(bounds.right - bounds.left),
		static_cast<f32>(bounds.bottom - bounds.top));
	commandBuffer.SetViewport(viewport);
	commandBuffer.SetScissorRect(bounds);

	const ColorRGBA<f32> color{ fadeColor.GetR(), fadeColor.GetG(), fadeColor.GetB(), fadeColor.GetA() * opacity };
	commandBuffer.SetGraphicsRootConstants(GPUCommandBuffer::ROOT_CONSTANT_SLOT, std::as_bytes(std::span(&color, 1)));

	commandBuffer.SetGPUGraphicsPipeline(material->GetGraphicsPipeline());
	commandBuffer.SetPrimitiveTopology(material->GetPrimitive());
	constexpr u32 FULLSCREEN_VERTEX_COUNT = 3;
	commandBuffer.Draw(FULLSCREEN_VERTEX_COUNT);
}

void WorldTransition::OnDestroy([[maybe_unused]] SystemContext& systemContext)
{
	if (IsActive() && input)
	{
		input->SetInputEnabled(wasInputEnabled);
	}

	if (worlds && exitWorldListenerId != 0)
	{
		worlds->OnExitWorld().RemoveListener(exitWorldListenerId);
		exitWorldListenerId = 0;
	}

	Reset();
	material = nullptr;
	worlds = nullptr;
	input = nullptr;
}

void WorldTransition::Reset() noexcept
{
	Transition::Reset();
	targetWorld = nullptr;
}

void WorldTransition::OpenComplete()
{
	if (GetState() == TransitionState::OPEN_COMPLETE)
	{
		return;
	}

	Transition::OpenComplete();
	NextWorld();
}

void WorldTransition::CloseComplete()
{
	if (GetState() == TransitionState::CLOSE_COMPLETE)
	{
		return;
	}

	Transition::CloseComplete();
	if (input)
	{
		input->SetInputEnabled(wasInputEnabled);
	}

	targetWorld = nullptr;
	Stop();
}

bool WorldTransition::Go(World* world, f32 duration)
{
	if (!worlds || IsActive() || !world || world == worlds->GetCurrentWorld())
	{
		return false;
	}

	if (!std::isfinite(duration) || duration <= 0.0f)
	{
		return false;
	}

	targetWorld = world;
	SetDuration(duration);
	if (input)
	{
		wasInputEnabled = input->IsInputEnabled();
		input->SetInputEnabled(false);
	}

	Open();
	return true;
}

void WorldTransition::NextWorld()
{
	Close();

	if (worlds && targetWorld)
	{
		if (!worlds->RequestWorldChange(targetWorld))
		{
			LOG_ERROR("페이드 후 월드 전환을 예약하지 못했습니다.");
		}
	}

	onNextWorld.Broadcast();
}

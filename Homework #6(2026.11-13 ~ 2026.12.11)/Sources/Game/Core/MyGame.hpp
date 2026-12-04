#pragma once

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Content.hpp"

#include "WorldManager.hpp"

/**
 * @class MyGame
 * @brief 입력, 에셋 및 월드 서브시스템과 게임 전환을 구성합니다.
 */
class MyGame : public TUK::App
{
public:
	using App::App;

	TUK::SystemStatus Startup(TUK::SystemContext& systemContext) override;
	TUK::SystemStatus Routine(TUK::SystemContext& systemContext) override;
	void              Shutdown(TUK::SystemContext& systemContext) override;

	[[nodiscard]] WorldManager& GetWorldManager() noexcept;

private:
	WorldManager                                                           worldManager;
	TUK::EventSubsystem::ListenerId                                        inputActivationListenerId = 0;
	TUK::EventSubsystem::ListenerId                                        inputDisplayCreateListenerId = 0;
	TUK::EventSubsystem::ListenerId                                        inputDisplayCloseListenerId = 0;
	TUK::EventSubsystem::ListenerId                                        inputDisplayFocusListenerId = 0;
	TUK::Delegate<TUK::SystemContext&, TUK::GPUCommandBuffer&>::ListenerId renderWorldListenerId = 0;

	void OnInputSubsystemAdded(TUK::InputSubsystem* subsystem);
	void OnInputSubsystemRemoved(TUK::InputSubsystem* subsystem);
	void OnWorldSubsystemAdded(TUK::WorldSubsystem* subsystem);
	void OnWorldSubsystemRemoved(TUK::WorldSubsystem* subsystem);
	void OnAssetSubsystemAdded(TUK::AssetSubsystem* subsystem);

	TUK::EventSubsystem*   eventSubsystem = nullptr;
	TUK::DisplaySubsystem* displaySubsystem = nullptr;
	TUK::RenderSubsystem*  renderSubsystem = nullptr;
	TUK::WorldSubsystem*   worldSubsystem = nullptr;
	TUK::InputSubsystem*   inputSubsystem = nullptr;
	TUK::AssetSubsystem*   assetSubsystem = nullptr;
};

inline WorldManager& MyGame::GetWorldManager() noexcept
{
	return worldManager;
}

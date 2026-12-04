/**
 * @file
 * @brief 창 생성, 게임 에셋 임포터 등록과 월드·이벤트 연결을 수행합니다.
 */

#include "Precompiled.hpp"
#include "MyGame.hpp"

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"

#include "../Worlds/World_LevelJet.hpp"
#include "../Worlds/World_LevelClear.hpp"
#include "../Worlds/World_LevelFail.hpp"
#include "../Worlds/World_LevelTank.hpp"
#include "../Worlds/World_Title.hpp"

#include "WorldManager.hpp"

using namespace TUK;

SystemStatus MyGame::Startup(SystemContext& systemContext)
{
	eventSubsystem = systemContext.GetEngineSubsystem<EventSubsystem>();
	if (!eventSubsystem)
	{
		LOG_ERROR("이벤트 서브시스템을 가져오지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	displaySubsystem = systemContext.GetEngineSubsystem<DisplaySubsystem>();
	if (!displaySubsystem)
	{
		LOG_ERROR("디스플레이 서브시스템을 가져오지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	renderSubsystem = systemContext.GetEngineSubsystem<RenderSubsystem>();
	if (!renderSubsystem)
	{
		LOG_ERROR("렌더 서브시스템을 가져오지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	OnSubsystemAdded<InputSubsystem>(this, &MyGame::OnInputSubsystemAdded);
	OnSubsystemRemoved<InputSubsystem>(this, &MyGame::OnInputSubsystemRemoved);

	inputSubsystem = AddSubsystem<InputSubsystem>();
	if (!inputSubsystem)
	{
		LOG_ERROR("입력 서브시스템을 가져오지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	OnSubsystemAdded<WorldSubsystem>(this, &MyGame::OnWorldSubsystemAdded);
	OnSubsystemRemoved<WorldSubsystem>(this, &MyGame::OnWorldSubsystemRemoved);

	worldSubsystem = AddSubsystem<WorldSubsystem>();
	if (!worldSubsystem)
	{
		LOG_ERROR("월드 서브시스템을 가져오지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	OnSubsystemAdded<AssetSubsystem>(this, &MyGame::OnAssetSubsystemAdded);

	assetSubsystem = AddSubsystem<AssetSubsystem>();
	if (!assetSubsystem)
	{
		LOG_ERROR("에셋 서브시스템을 가져오지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	TCHAR caption[256]{};
	LoadString(GetModuleHandle(nullptr), IDS_WNDCAPTION, caption, 256);

	DisplayOptions options{};
	options.caption = caption;
	options.position = Vector2D(100, 100);
	options.size = Vector2D(800, 600);
	options.style = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
	options.styleEx = WS_EX_APPWINDOW;
	options.show = SW_SHOW;

	auto result = displaySubsystem->CreateDisplay(systemContext, options);
	if (!result)
	{
		LOG_ERROR("디스플레이 생성에 실패했습니다: {}", result.error());
		return SystemStatus::FAILURE;
	}

	result.value()->SetClientSize(options.size);

	return App::Startup(systemContext);
}

SystemStatus MyGame::Routine(SystemContext& systemContext)
{
	return App::Routine(systemContext);
}

void MyGame::Shutdown(SystemContext& systemContext)
{
	App::Shutdown(systemContext);
}

void MyGame::OnInputSubsystemAdded(InputSubsystem* subsystem)
{
	ASSERT_FMT(eventSubsystem, "이벤트 서브시스템이 nullptr입니다.");

	inputActivationListenerId =
		eventSubsystem->AddListener<InputActivationEvent>(subsystem, &InputSubsystem::OnInputActivation);
	inputDisplayCreateListenerId =
		eventSubsystem->AddListener<DisplayCreateEvent>(subsystem, &InputSubsystem::OnDisplayCreate);
	inputDisplayCloseListenerId =
		eventSubsystem->AddListener<DisplayCloseEvent>(subsystem, &InputSubsystem::OnDisplayClose);
	inputDisplayFocusListenerId =
		eventSubsystem->AddListener<DisplayFocusEvent>(subsystem, &InputSubsystem::OnDisplayFocus);

	if (InputAction* moveAction = subsystem->AddAction("Move"))
	{
		moveAction->AddVector2DBinding(KeyCode::UP, KeyCode::DOWN, KeyCode::LEFT, KeyCode::RIGHT);
		moveAction->AddVector2DBinding(KeyCode::W, KeyCode::S, KeyCode::A, KeyCode::D);
	}

	if (InputAction* cancelAction = subsystem->AddAction("Cancel"))
	{
		cancelAction->AddButtonBinding(KeyCode::ESCAPE);
	}
}

void MyGame::OnInputSubsystemRemoved([[maybe_unused]] InputSubsystem* subsystem)
{
	if (eventSubsystem)
	{
		eventSubsystem->RemoveListener<InputActivationEvent>(inputActivationListenerId);
		eventSubsystem->RemoveListener<DisplayCreateEvent>(inputDisplayCreateListenerId);
		eventSubsystem->RemoveListener<DisplayCloseEvent>(inputDisplayCloseListenerId);
		eventSubsystem->RemoveListener<DisplayFocusEvent>(inputDisplayFocusListenerId);
	}
}

void MyGame::OnWorldSubsystemAdded(WorldSubsystem* subsystem)
{
	ASSERT_FMT(renderSubsystem, "렌더 서브시스템이 nullptr입니다.");

	renderWorldListenerId = renderSubsystem->OnRender().AddListener(
		[subsystem](SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		subsystem->PreRender(systemContext, commandBuffer);
		subsystem->Render(systemContext, commandBuffer);
		subsystem->PostRender(systemContext, commandBuffer);
	});

	worldManager.Initialize(subsystem);

	worldManager.AddWorld("Title", std::make_unique<World_Title>());
	worldManager.AddWorld("Stage Jet", std::make_unique<World_LevelJet>());
	worldManager.AddWorld("Stage Tank", std::make_unique<World_LevelTank>());
	worldManager.AddWorld("Game Over", std::make_unique<World_LevelFail>());
	worldManager.AddWorld("Game Clear", std::make_unique<World_LevelClear>());
}

void MyGame::OnWorldSubsystemRemoved([[maybe_unused]] WorldSubsystem* subsystem)
{
	if (renderSubsystem && renderWorldListenerId != 0)
	{
		renderSubsystem->OnRender().RemoveListener(renderWorldListenerId);
		renderWorldListenerId = 0;
	}
	worldManager.Release();
}

void MyGame::OnAssetSubsystemAdded(AssetSubsystem* subsystem)
{
	ASSERT_FMT(worldSubsystem, "월드 서브시스템이 nullptr입니다.");
	ASSERT_FMT(renderSubsystem, "렌더 서브시스템이 nullptr입니다.");

	worldSubsystem->OnEnterWorld() += std::bind_front(&AssetSubsystem::OnWorldEntered, subsystem);
	worldSubsystem->OnExitWorld() += std::bind_front(&AssetSubsystem::OnWorldExited, subsystem);

	const GPUDevice& device = renderSubsystem->GetDevice();
	subsystem->AddImporter<ModelAssetImporter>();
	subsystem->AddImporter<MeshAssetImporter>(device);
	subsystem->AddImporter<TextureAssetImporter>(device);
	subsystem->AddImporter<CubemapAssetImporter>(device);
	subsystem->AddImporter<MaterialAssetImporter>(device);
	subsystem->AddImporter<ShaderAssetImporter>();
	subsystem->AddImporter<BitmapFontAssetImporter>();
	subsystem->AddImporter<AnimationAssetImporter>();
	subsystem->AddImporter<TerrainAssetImporter>(device);
}

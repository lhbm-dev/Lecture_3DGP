#include "Precompiled.hpp"
#include "MyGame.hpp"

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"

#include "../Scenes/Scene_LevelJet.hpp"
#include "../Scenes/Scene_LevelClear.hpp"
#include "../Scenes/Scene_LevelFail.hpp"
#include "../Scenes/Scene_LevelTank.hpp"
#include "../Scenes/Scene_Title.hpp"

#include "SceneManager.hpp"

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

	OnSubsystemAdded<SceneSubsystem>(this, &MyGame::OnSceneSubsystemAdded);
	OnSubsystemRemoved<SceneSubsystem>(this, &MyGame::OnSceneSubsystemRemoved);

	sceneSubsystem = AddSubsystem<SceneSubsystem>();
	if (!sceneSubsystem)
	{
		LOG_ERROR("월드 서브시스템을 가져오지 못했습니다.");
		return SystemStatus::FAILURE;
	}

	OnSubsystemAdded<ContentSubsystem>(this, &MyGame::OnContentSubsystemAdded);

	contentSubsystem = AddSubsystem<ContentSubsystem>();
	if (!contentSubsystem)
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

void MyGame::OnSceneSubsystemAdded(SceneSubsystem* subsystem)
{
	ASSERT_FMT(renderSubsystem, "렌더 서브시스템이 nullptr입니다.");

	renderSceneListenerId = renderSubsystem->OnRender().AddListener(
		[subsystem](SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		subsystem->PreRender(systemContext, commandBuffer);
		subsystem->Render(systemContext, commandBuffer);
		subsystem->PostRender(systemContext, commandBuffer);
	});

	sceneManager.Initialize(subsystem);

	sceneManager.AddScene("Title", std::make_unique<Scene_Title>());
	sceneManager.AddScene("Stage Jet", std::make_unique<Scene_LevelJet>());
	sceneManager.AddScene("Stage Tank", std::make_unique<Scene_LevelTank>());
	sceneManager.AddScene("Game Over", std::make_unique<Scene_LevelFail>());
	sceneManager.AddScene("Game Clear", std::make_unique<Scene_LevelClear>());
}

void MyGame::OnSceneSubsystemRemoved([[maybe_unused]] SceneSubsystem* subsystem)
{
	if (renderSubsystem && renderSceneListenerId != 0)
	{
		renderSubsystem->OnRender().RemoveListener(renderSceneListenerId);
		renderSceneListenerId = 0;
	}
	sceneManager.Release();
}

void MyGame::OnContentSubsystemAdded(ContentSubsystem* subsystem)
{
	ASSERT_FMT(sceneSubsystem, "월드 서브시스템이 nullptr입니다.");
	ASSERT_FMT(renderSubsystem, "렌더 서브시스템이 nullptr입니다.");

	sceneSubsystem->OnEnterScene() += std::bind_front(&ContentSubsystem::OnSceneEntered, subsystem);
	sceneSubsystem->OnExitScene() += std::bind_front(&ContentSubsystem::OnSceneExited, subsystem);

	const GPUDevice& device = renderSubsystem->GetDevice();
	subsystem->AddImporter<ModelContentImporter>();
	subsystem->AddImporter<MeshContentImporter>(device);
	subsystem->AddImporter<TextureContentImporter>(device);
	subsystem->AddImporter<CubemapContentImporter>(device);
	subsystem->AddImporter<MaterialContentImporter>(device);
	subsystem->AddImporter<ShaderContentImporter>();
	subsystem->AddImporter<BitmapFontContentImporter>();
	subsystem->AddImporter<AnimationContentImporter>();
	subsystem->AddImporter<TerrainContentImporter>(device);
}

/**
 * @file
 * @brief 클리어 결과 화면과 타이틀 복귀 동작을 구현합니다.
 */

#include "Precompiled.hpp"

#include "../Core/MyGame.hpp"
#include "World_LevelClear.hpp"

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"
#include "Framework/UI.hpp"

using namespace TUK;

void World_LevelClear::OnEnter(SystemContext& systemContext)
{
	{
		Entity* cameraEntity = Instantiate();
		cameraEntity->SetName("Camera");
		cameraEntity->SetTag("Main Camera");

		Transform* cameraTransform = cameraEntity->AddComponent<Transform>();
		cameraTransform->SetLocalRotation(Quaternion<f32>{});
		cameraTransform->SetLocalPosition(Vector3D<f32>(0.0f, 0.0f, -10.0f));

		const DisplaySubsystem* displays = systemContext.GetEngineSubsystem<DisplaySubsystem>();
		ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

		const Display* display = displays->GetDisplay(0);
		ASSERT_FMT(display, "게임 클리어 화면을 표시할 디스플레이가 없습니다.");

		const Vector2D<i32> clientSize = display->GetClientSize();
		Camera*             camera = cameraEntity->AddComponent<Camera>();
		camera->SetViewport(
			CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<f32>(clientSize.GetX()), static_cast<f32>(clientSize.GetY())));
		camera->SetScissorRect(CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY()));
		camera->SetClearColor(ColorRGBA<f32>::GetBlack());
	}

	{
		Entity* titleEntity = Instantiate();
		titleEntity->SetName("Game Clear Text");

		Transform* titleTransform = titleEntity->AddComponent<Transform>();
		titleTransform->SetLocalPosition({ 0.0f, -48.0f, 0.0f });
		titleTransform->SetLocalRotation(Quaternion<f32>{});
		titleTransform->SetLocalScale({ 400.0f, 72.0f, 1.0f });

		TextView* titleText = titleEntity->AddComponent<TextView>();
		titleText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
		titleText->SetTexture(systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<TextureAsset>(
			"Content/Fonts/BMDOHYEON_ttf_0.dds"));
		titleText->SetFont(systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<BitmapFontAsset>(
			"Content/Fonts/BMDOHYEON_ttf.tukfont"));
		titleText->SetMaterial(systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<MaterialAsset>(
			"Content/Materials/TextUI.tukmat"));
		titleText->SetText("GAME CLEAR");
		titleText->SetFontSize(60.0f);
		titleText->SetColor(ColorRGBA<f32>::GetWhite());
	}

	{
		Entity* returnEntity = Instantiate();
		returnEntity->SetName("Return To Title Button");

		Transform* returnTransform = returnEntity->AddComponent<Transform>();
		returnTransform->SetLocalPosition({ 0.0f, 56.0f, 0.0f });
		returnTransform->SetLocalRotation(Quaternion<f32>{});
		returnTransform->SetLocalScale({ 400.0f, 56.0f, 1.0f });

		TextView* returnText = returnEntity->AddComponent<TextView>();
		returnText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
		returnText->SetTexture(systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<TextureAsset>(
			"Content/Fonts/BMDOHYEON_ttf_0.dds"));
		returnText->SetFont(systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<BitmapFontAsset>(
			"Content/Fonts/BMDOHYEON_ttf.tukfont"));
		returnText->SetMaterial(systemContext.GetAppSubsystem<AssetSubsystem>()->LoadAsset<MaterialAsset>(
			"Content/Materials/TextUI.tukmat"));
		returnText->SetText("RETURN TO TITLE");
		returnText->SetFontSize(36.0f);
		returnText->SetColor(ColorRGBA<f32>::GetWhite());

		ButtonUI* returnButton = returnEntity->AddComponent<ButtonUI>();
		returnButton->OnEnter() += [returnText]()
		{
			returnText->SetColor(ColorRGBA<f32>::GetYellow());
		};
		returnButton->OnExit() += [returnText]()
		{
			returnText->SetColor(ColorRGBA<f32>::GetWhite());
		};
		returnButton->OnClick() += [this]()
		{
			static_cast<MyGame&>(GetSystemContext().GetApp()).GetWorldManager().LoadWorld("Title");
		};
	}

	if (InputAction* cancelAction = systemContext.GetAppSubsystem<InputSubsystem>()->GetAction("Cancel"))
	{
		returnListenerId = cancelAction->OnStarted().AddListener([this](const InputActionContext&)
		{
			static_cast<MyGame&>(GetSystemContext().GetApp()).GetWorldManager().LoadWorld("Title");
		});
	}
}

void World_LevelClear::OnExit(SystemContext& systemContext)
{
	if (returnListenerId != -1)
	{
		if (InputAction* cancelAction = systemContext.GetAppSubsystem<InputSubsystem>()->GetAction("Cancel"))
		{
			cancelAction->OnStarted().RemoveListener(returnListenerId);
		}

		returnListenerId = -1;
	}
}

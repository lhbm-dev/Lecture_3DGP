#include "Precompiled.hpp"

#include "../Core/MyGame.hpp"
#include "Scene_Title.hpp"

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Content.hpp"
#include "Framework/UI.hpp"

#include "../Components/TitleAnimationSequence.hpp"

using namespace TUK;

void Scene_Title::OnEnter(SystemContext& systemContext)
{
	TitleAnimationSequence* sequence = nullptr;

	{
		GameObject* cameraGameObject = Instantiate();
		cameraGameObject->SetName("Camera");
		cameraGameObject->SetTag("Main Camera");

		Transform* cameraTransform = cameraGameObject->AddComponent<Transform>();
		cameraTransform->SetLocalRotation(Quaternion<f32>{});
		cameraTransform->SetLocalPosition(Vector3D<f32>(0.0f, 0.0f, -10.0f));

		const DisplaySubsystem* displays = systemContext.GetEngineSubsystem<DisplaySubsystem>();
		ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

		const Display* display = displays->GetDisplay(0);
		ASSERT_FMT(display, "타이틀 화면을 표시할 디스플레이가 없습니다.");

		const Vector2D<i32> clientSize = display->GetClientSize();

		Camera* camera = cameraGameObject->AddComponent<Camera>();
		camera->SetViewport(
			CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<f32>(clientSize.GetX()), static_cast<f32>(clientSize.GetY())));
		camera->SetScissorRect(CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY()));
		camera->SetClearColor(ColorRGBA<f32>::GetBlue());

		GameObject* cameraTarget = Instantiate(Vector3D<f32>::GetZero());
		cameraTarget->SetName("Title Camera Target");

		sequence = cameraGameObject->AddComponent<TitleAnimationSequence>();
		sequence->SetTarget(cameraTarget);
	}

	{
		{
			GameObject* skybox = Instantiate();
			skybox->SetName("Skybox Day");
			skybox->SetTag("Skybox");

			SkyboxRenderer* skyboxRenderer = skybox->AddComponent<SkyboxRenderer>();
			skyboxRenderer->SetCubemap(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<CubemapContent>(
				"Content/Cubemaps/Polyverse Skies - Blue Sky/Polyverse Skies - Blue Sky.dds"));
			skyboxRenderer->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
				"Content/Materials/Skybox.tukmat"));
		}

		{
			GameObject* skybox = Instantiate();
			skybox->SetName("Skybox Night");
			skybox->SetTag("Skybox");

			SkyboxRenderer* nightSkybox = skybox->AddComponent<SkyboxRenderer>();
			nightSkybox->SetCubemap(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<CubemapContent>(
				"Content/Cubemaps/Polyverse Skies - Night Sky/Polyverse Skies - Night Sky.dds"));
			nightSkybox->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
				"Content/Materials/Skybox.tukmat"));
			sequence->SetNightSkybox(nightSkybox);
		}
	}

	{
		GameObject* lightGameObject = Instantiate();
		lightGameObject->SetName("Directional Light");
		lightGameObject->SetTag("Light");

		Transform* lightTransform = lightGameObject->AddComponent<Transform>();
		lightTransform->SetLocalPosition(Vector3D<f32>(0.0f, 50.0f, 0.0f));
		lightTransform->SetLocalRotation(Quaternion<f32>::Euler(50.0f, -30.0f, 0.0f));

		DirectionalLight* light = lightGameObject->AddComponent<DirectionalLight>();
		light->SetColor(ColorRGBA<f32>::GetWhite());
		light->SetIntensity(1.0f);
		light->SetAmbientColor(ColorRGBA<f32>(0.20f, 0.20f, 0.25f, 1.0f));
	}

	{
		{
			GameObject* logoGameObject = Instantiate();
			logoGameObject->SetName("Title Logo");

			Transform* logoTransform = logoGameObject->AddComponent<Transform>();
			logoTransform->SetLocalPosition({ 0.0f, -145.0f, 0.0f });
			logoTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
			logoTransform->SetLocalScale({ 588.0f, 60.0f, 1.0f });

			TextView* titleText = logoGameObject->AddComponent<TextView>();
			titleText->SetTexture(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<TextureContent>(
				"Content/Fonts/BMDOHYEON_ttf_0.dds"));
			titleText->SetFont(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<BitmapFontContent>(
				"Content/Fonts/BMDOHYEON_ttf.tukfont"));
			titleText->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
				"Content/Materials/TextUI.tukmat"));
			titleText->SetText("3D GAME PROGRAMMING");
			titleText->SetFontSize(48.0f);
		}

		{
			GameObject* subtitleGameObject = Instantiate();
			subtitleGameObject->SetName("Title Subtitle");

			Transform* subtitleTransform = subtitleGameObject->AddComponent<Transform>();
			subtitleTransform->SetLocalPosition({ 219.0f, -90.0f, 0.0f });
			subtitleTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
			subtitleTransform->SetLocalScale({ 150.0f, 25.0f, 1.0f });

			TextView* subtitleText = subtitleGameObject->AddComponent<TextView>();
			subtitleText->SetTexture(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<TextureContent>(
				"Content/Fonts/BMDOHYEON_ttf_0.dds"));
			subtitleText->SetFont(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<BitmapFontContent>(
				"Content/Fonts/BMDOHYEON_ttf.tukfont"));
			subtitleText->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
				"Content/Materials/TextUI.tukmat"));
			subtitleText->SetText("2nd Homework");
			subtitleText->SetFontSize(20.0f);
		}
	}

	{
		GameObject* tankGameObject = Instantiate();
		tankGameObject->SetName("Play Tank Button");

		Transform* tankTransform = tankGameObject->AddComponent<Transform>();
		tankTransform->SetLocalPosition({ 0.0f, 40.0f, 0.0f });
		tankTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
		tankTransform->SetLocalScale({ 304.0f, 44.8f, 1.0f });

		TextView* tankText = tankGameObject->AddComponent<TextView>();
		tankText->SetTexture(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<TextureContent>(
			"Content/Fonts/BMDOHYEON_ttf_0.dds"));
		tankText->SetFont(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<BitmapFontContent>(
			"Content/Fonts/BMDOHYEON_ttf.tukfont"));
		tankText->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
			"Content/Materials/TextUI.tukmat"));
		tankText->SetText("PLAY WITH TANK");
		tankText->SetFontSize(32.0f);
		tankText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);

		ButtonUI* tankButton = tankGameObject->AddComponent<ButtonUI>();
#ifdef _DEBUG
		tankButton->SetDebugMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
			"Content/Materials/DebugUI.tukmat"));
#endif
		tankButton->OnEnter() += [tankText]()
		{
			tankText->SetColor(ColorRGBA<f32>::GetYellow());
		};
		tankButton->OnExit() += [tankText]()
		{
			tankText->SetColor(ColorRGBA<f32>::GetWhite());
		};
		tankButton->OnClick() += [this]()
		{
			static_cast<MyGame&>(GetSystemContext().GetApp()).GetSceneManager().LoadScene("Stage Tank");
		};
	}

	{
		GameObject* jetGameObject = Instantiate();
		jetGameObject->SetName("Play Jet Button");

		Transform* jetTransform = jetGameObject->AddComponent<Transform>();
		jetTransform->SetLocalPosition({ 0.0f, 120.0f, 0.0f });
		jetTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
		jetTransform->SetLocalScale({ 304.0f, 44.8f, 1.0f });

		TextView* jetText = jetGameObject->AddComponent<TextView>();
		jetText->SetTexture(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<TextureContent>(
			"Content/Fonts/BMDOHYEON_ttf_0.dds"));
		jetText->SetFont(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<BitmapFontContent>(
			"Content/Fonts/BMDOHYEON_ttf.tukfont"));
		jetText->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
			"Content/Materials/TextUI.tukmat"));
		jetText->SetText("PLAY WITH JET");
		jetText->SetFontSize(32.0f);
		jetText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);

		ButtonUI* jetButton = jetGameObject->AddComponent<ButtonUI>();
#ifdef _DEBUG
		jetButton->SetDebugMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
			"Content/Materials/DebugUI.tukmat"));
#endif
		jetButton->OnEnter() += [jetText]()
		{
			jetText->SetColor(ColorRGBA<f32>::GetYellow());
		};
		jetButton->OnExit() += [jetText]()
		{
			jetText->SetColor(ColorRGBA<f32>::GetWhite());
		};
		jetButton->OnClick() += [this]()
		{
			static_cast<MyGame&>(GetSystemContext().GetApp()).GetSceneManager().LoadScene("Stage Jet");
		};
	}

	{
		GameObject* exitGameObject = Instantiate();
		exitGameObject->SetName("Exit Button");

		Transform* exitTransform = exitGameObject->AddComponent<Transform>();
		exitTransform->SetLocalPosition({ 0.0f, 200.0f, 0.0f });
		exitTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
		exitTransform->SetLocalScale({ 73.6f, 44.8f, 1.0f });

		TextView* exitText = exitGameObject->AddComponent<TextView>();
		exitText->SetTexture(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<TextureContent>(
			"Content/Fonts/BMDOHYEON_ttf_0.dds"));
		exitText->SetFont(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<BitmapFontContent>(
			"Content/Fonts/BMDOHYEON_ttf.tukfont"));
		exitText->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
			"Content/Materials/TextUI.tukmat"));
		exitText->SetText("EXIT");
		exitText->SetFontSize(32.0f);

		ButtonUI* exitButton = exitGameObject->AddComponent<ButtonUI>();
#ifdef _DEBUG
		exitButton->SetDebugMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
			"Content/Materials/DebugUI.tukmat"));
#endif
		exitButton->OnEnter() += [exitText]()
		{
			exitText->SetColor(ColorRGBA<f32>::GetYellow());
		};
		exitButton->OnExit() += [exitText]()
		{
			exitText->SetColor(ColorRGBA<f32>::GetWhite());
		};
		exitButton->OnClick() += [this]()
		{
			GetSystemContext().GetAppSubsystem<SceneSubsystem>()->ExitScene();
		};
	}

	{
		GameObject* studentInfoGameObject = Instantiate();
		studentInfoGameObject->SetName("Student Info");

		Transform* studentInfoTransform = studentInfoGameObject->AddComponent<Transform>();
		studentInfoTransform->SetLocalPosition({ -190.0f, 275.0f, 0.0f });
		studentInfoTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
		studentInfoTransform->SetLocalScale({ 400.0f, 30.0f, 1.0f });

		TextView* studentInfoText = studentInfoGameObject->AddComponent<TextView>();
		studentInfoText->SetTexture(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<TextureContent>(
			"Content/Fonts/BMDOHYEON_ttf_0.dds"));
		studentInfoText->SetFont(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<BitmapFontContent>(
			"Content/Fonts/BMDOHYEON_ttf.tukfont"));
		studentInfoText->SetMaterial(systemContext.GetAppSubsystem<ContentSubsystem>()->LoadContent<MaterialContent>(
			"Content/Materials/TextUI.tukmat"));
		studentInfoText->SetText("2023180030 LEE HYEOUN BEOM");
		studentInfoText->SetFontSize(20.0f);
	}
}

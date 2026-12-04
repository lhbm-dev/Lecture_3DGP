#include "Precompiled.hpp"
#include "World_Stage.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <format>
#include <iostream>

#include "Framework/Core/App.hpp"

#include "Framework/Entities/Entity.hpp"
#include "Framework/Entities/Transform.hpp"
#include "Framework/Entities/WorldSubsystem.hpp"

#include "Framework/Graphics/Camera.hpp"
#include "Framework/Graphics/MeshRenderer.hpp"

#include "Framework/Math/Quaternion.hpp"

#include "Framework/Platform/InputSubsystem.hpp"

#include "Framework/Resources/AssetSubsystem.hpp"
#include "Framework/Resources/MaterialAsset.hpp"
#include "Framework/Resources/ModelAsset.hpp"

using namespace TUK::Framework;

namespace TUK::Game
{
	namespace
	{
		constexpr float       VIEW_WIDTH = 1280.0f;
		constexpr float       VIEW_HEIGHT = 960.0f;
		constexpr float       TITLE_VIEW_HEIGHT = 10.0f;
		constexpr std::size_t NO_ENEMY = static_cast<std::size_t>(-1);

		[[nodiscard]] Vector2D<float> GetOrthographicPointer(const InputProvider& input, float width, float height)
		{
			const auto mouse = input.GetMousePosition();
			return { (static_cast<float>(mouse.GetX()) / width - 0.5f) * (TITLE_VIEW_HEIGHT * width / height),
					 (0.5f - static_cast<float>(mouse.GetY()) / height) * TITLE_VIEW_HEIGHT };
		}
	}

	World_Stage::World_Stage(Stage stage) noexcept
		: stage(stage)
	{
	}

	void World_Stage::OnEnter()
	{
		App& app = App::GetInstance();
		assets = app.GetSubsystem<AssetSubsystem>();
		input = app.GetSubsystem<InputSubsystem>();
		if (!assets)
		{
			std::cerr << "Could not find the asset subsystem." << std::endl;
			return;
		}

		Entity& observer = Instantiate("Camera", "MainCamera");
		camera = observer.AddComponent<Transform>();
		Camera*             lens = observer.AddComponent<Camera>();
		const Vector2D<i32> clientSize = input ? input->GetClientSize() : Vector2D<i32>{};
		viewWidth = clientSize.GetX() > 0 ? static_cast<float>(clientSize.GetX()) : VIEW_WIDTH;
		viewHeight = clientSize.GetY() > 0 ? static_cast<float>(clientSize.GetY()) : VIEW_HEIGHT;
		lens->SetViewport(CD3DX12_VIEWPORT(0.0f, 0.0f, viewWidth, viewHeight));
		lens->SetScissorRect(CD3DX12_RECT(0, 0, static_cast<LONG>(viewWidth), static_cast<LONG>(viewHeight)));
		if (stage == Stage::Title || stage == Stage::Menu)
		{
			lens->SetProjectionType(CameraProjectionType::Orthographic);
			camera->SetWorldPosition(Point(0.0f, 0.0f, -8.0f));
		}

		switch (stage)
		{
			case Stage::Title: EnterTitle(); break;
			default: EnterMenu(); break;
		}
		lastUpdate = std::chrono::steady_clock::now();
	}

	void World_Stage::EnterTitle()
	{
		title = SpawnModel("TitleText", Point(0.0f, 1.25f, 0.0f), Point(9.0f, 1.0f, 1.0f));
		name = SpawnModel("NameText", Point(0.0f, -1.1f, 0.0f), Point(6.5f, 0.7f, 1.0f));
	}

	void World_Stage::EnterMenu()
	{
		const auto choice = [this](std::string_view asset, float x, float y, Stage destination, bool exits = false)
		{
			constexpr float WIDTH = 3.1f;
			constexpr float HEIGHT = 0.65f;
			AddLabel(asset, x, y, WIDTH, HEIGHT);
			choices.push_back({ x - WIDTH * 0.5f, x + WIDTH * 0.5f, y - 0.5f, y + 0.5f, destination, exits });
		};
		choice("EndText", 2.4f, -1.6f, Stage::Menu, true);
	}

	void World_Stage::OnUpdate()
	{
		const auto  now = std::chrono::steady_clock::now();
		const float seconds = std::clamp(std::chrono::duration<float>(now - lastUpdate).count(), 0.0f, 0.05f);
		lastUpdate = now;
		time += seconds;
		const InputProvider* provider = input ? input->GetProvider() : nullptr;

		if (stage == Stage::Title)
		{
			UpdateTitle(provider, seconds);
		}
		else if (provider && stage == Stage::Menu)
		{
			UpdateMenu(*provider);
		}
	}

	void World_Stage::UpdateTitle(const InputProvider* provider, float seconds)
	{
		const float angle = 22.0f * std::sin(time * 1.3f);
		if (title)
		{
			title->GetComponent<Transform>()->SetLocalRotation(Quaternion<float>::Euler(0.0f, angle, 0.0f));
		}
		if (name)
		{
			name->GetComponent<Transform>()->SetLocalRotation(Quaternion<float>::Euler(0.0f, -angle, 0.0f));
		}
		if (explosionTime >= 0.0f)
		{
			UpdateEffects(seconds);
			explosionTime += seconds;
			if (explosionTime >= 0.6f)
			{
				RequestStage(Stage::Menu);
			}
			return;
		}

		if (!provider || !provider->IsMouseButtonPressed(ButtonCode::LEFT))
		{
			return;
		}
		const auto pointer = GetOrthographicPointer(*provider, viewWidth, viewHeight);
		if (std::abs(pointer.GetX()) < 3.35f && std::abs(pointer.GetY() + 1.1f) < 0.55f)
		{
			if (name)
			{
				name->SetEnabled(false);
			}
			SpawnBurst(Point(0.0f, -1.1f, 0.0f), true);
			explosionTime = 0.0f;
		}
	}

	void World_Stage::UpdateMenu(const InputProvider& provider)
	{
		if (!provider.IsMouseButtonPressed(ButtonCode::LEFT))
		{
			return;
		}
		const auto pointer = GetOrthographicPointer(provider, viewWidth, viewHeight);
		for (const auto& choice : choices)
		{
			if (pointer.GetX() < choice.left || pointer.GetX() > choice.right || pointer.GetY() < choice.bottom ||
				pointer.GetY() > choice.top)
			{
				continue;
			}
			if (choice.exits)
			{
				RequestExit();
			}
			else
			{
				RequestStage(choice.destination);
			}
			return;
		}
	}

	void World_Stage::UpdateEffects(float seconds)
	{
		for (auto& bit : effects)
		{
			bit.timeLeft -= seconds;
			if (bit.timeLeft <= 0.0f)
			{
				bit.entity->Destroy();
				bit.entity = nullptr;
				continue;
			}
			Transform* transform = bit.entity->GetComponent<Transform>();
			transform->SetWorldPosition(transform->GetWorldPosition() + bit.velocity * seconds);
			bit.velocity -= Point(0.0f, 5.0f, 0.0f) * seconds;
			if (stage != Stage::Title)
			{
				const float size = bit.timeLeft * 0.55f;
				transform->SetLocalScale(Point(size, size, size));
			}
		}
		std::erase_if(
			effects,
			[](const MovingObject& item)
		{
			return !item.entity;
		});
	}

	void World_Stage::SpawnBurst(const Point& position, bool isTitle)
	{
		if (isTitle)
		{
			const Quaternion<float> rotation =
				name ? name->GetComponent<Transform>()->GetWorldRotation() : Quaternion<float>::Euler(0.0f, 0.0f, 0.0f);
			for (int i = 0; i < 8; ++i)
			{
				if (Entity* shard = SpawnModel(std::format("NameShard{}", i), position, Point(6.5f, 0.7f, 1.0f)))
				{
					shard->GetComponent<Transform>()->SetLocalRotation(rotation);
					const Point velocity(
						(i - 3.5f) * 1.4f,
						2.7f + static_cast<float>(i % 3),
						(i % 2 == 0) ? 2.0f : -2.0f);
					effects.push_back({ shard, velocity, 0.8f, false });
				}
			}
			return;
		}
	}

	void World_Stage::RequestStage(Stage destination)
	{
		if (auto* worlds = App::GetInstance().GetSubsystem<WorldSubsystem>())
		{
			worlds->RequestWorld(static_cast<std::size_t>(destination));
		}
	}

	void World_Stage::RequestExit()
	{
		if (auto* worlds = App::GetInstance().GetSubsystem<WorldSubsystem>())
		{
			worlds->RequestExit();
		}
	}

	Entity* World_Stage::SpawnModel(std::string_view asset, const Point& position, const Point& scale)
	{
		const ModelAsset* model = assets->LoadAsset<ModelAsset>(std::format("Resources/Models/{}.bin", asset));
		if (!model)
		{
			std::cerr << "Could not load model: " << asset << std::endl;
			return nullptr;
		}
		Entity&    entity = Instantiate(asset, "Stage");
		Transform* transform = entity.AddComponent<Transform>();
		transform->SetLocalPosition(position);
		transform->SetLocalScale(scale);
		entity.AddComponent<MeshRenderer>()->SetModel(*model);
		return &entity;
	}

	void World_Stage::AddLabel(std::string_view asset, float x, float y, float width, float height)
	{
		(void)SpawnModel(asset, Point(x, y, 0.0f), Point(width, height, 1.0f));
	}

	void World_Stage::OnExit()
	{
		choices.clear();
		enemies.clear();
		obstacles.clear();
		projectiles.clear();
		effects.clear();

		assets = nullptr;
		input = nullptr;
		camera = nullptr;
		name = nullptr;
		title = nullptr;
		player = nullptr;
		playerRenderer = nullptr;
		shieldMaterial = nullptr;

		selectedEnemy = NO_ENEMY;
		time = 0.0f;
		explosionTime = -1.0f;
		yaw = 0.0f;
		altitude = 7.0f;
		fireCooldown = 0.0f;
		playerHealth = 5;
		autoFire = true;
		shield = false;
		firstPerson = false;
		won = false;
	}
}

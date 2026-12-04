#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <string_view>
#include <vector>

#include "Framework/Entities/World.hpp"
#include "Framework/Math/Vector3D.hpp"

namespace TUK::Framework
{
	class AssetSubsystem;
	class Entity;
	class InputProvider;
	class InputSubsystem;
	class MaterialAsset;
	class MeshRenderer;
	class Transform;
}

namespace TUK::Game
{
	/** @enum Stage
	 * @brief 시작 화면, 메뉴, 튜토리얼 및 레벨의 등록 순서를 정의합니다.
	 */
	enum class Stage
	{
		Title,
		Menu,
		Tutorial,
		Level1,
		Level2,
		Level3
	};

	/** @class World_Stage
	 * @brief 과제의 텍스처 없는 3D 씬과 게임 규칙을 제공합니다.
	 */
	class World_Stage final : public Framework::World
	{
	public:
		explicit World_Stage(Stage stage) noexcept;
		void OnEnter() override;
		void OnUpdate() override;
		void OnExit() override;

	private:
		using Point = Framework::Vector3D<float>;

		enum class MenuAction
		{
			Select,
			Start,
			Exit
		};

		struct MenuChoice
		{
			Framework::Entity* entity;
			Point              halfExtents;
			MenuAction         action;
			Stage              destination;
		};

		struct Enemy
		{
			Framework::Entity* entity;
			Point              position;
			float              cooldown;
		};

		struct MovingObject
		{
			Framework::Entity* entity;
			Point              velocity;
			float              timeLeft;
			bool               targetsPlayer;
		};

		void EnterTitle();
		void EnterMenu();
		void EnterLevel();
		void UpdateTitle(const Framework::InputProvider* input, float seconds);
		void UpdateMenu(const Framework::InputProvider* input, float seconds);
		void UpdateLevel(const Framework::InputProvider& input, float seconds);
		void UpdateProjectiles(float seconds);
		void UpdateEffects(float seconds);
		void UpdateCamera();
		void UpdateShield();
		void SpawnBurst(const Point& position, bool title);
		void ShowWin();
		void Fire(const Point& origin, const Point& direction, bool targetsPlayer);
		void RequestStage(Stage destination);
		void RequestExit();
		[[nodiscard]] Framework::Entity* SpawnModel(std::string_view asset, const Point& position, const Point& scale);
		[[nodiscard]] std::optional<std::size_t> PickMenuChoice(const Framework::InputProvider& input) const;
		[[nodiscard]] std::size_t PickEnemy(const Framework::InputProvider& input) const;
		[[nodiscard]] float GroundAt(float x, float z) const noexcept;
		[[nodiscard]] bool IsGroundBlocked(const Point& point) const noexcept;
		[[nodiscard]] bool IsTankLevel() const noexcept;

		const Stage                     stage;
		Framework::AssetSubsystem*      assets = nullptr;
		Framework::InputSubsystem*      input = nullptr;
		Framework::Transform*           camera = nullptr;
		Framework::Entity*              name = nullptr;
		Framework::Entity*              title = nullptr;
		Framework::Entity*              player = nullptr;
		Framework::MeshRenderer*        playerRenderer = nullptr;
		const Framework::MaterialAsset* shieldMaterial = nullptr;

		std::vector<MenuChoice>   choices;
		std::vector<Enemy>        enemies;
		std::vector<Point>        obstacles;
		std::vector<MovingObject> projectiles;
		std::vector<MovingObject> effects;

		std::optional<std::size_t>            selectedChoice;
		std::chrono::steady_clock::time_point lastUpdate{};
		std::size_t                           selectedEnemy = static_cast<std::size_t>(-1);
		float       viewWidth = 1280.0f;
		float       viewHeight = 960.0f;
		float                                 time = 0.0f;
		float                                 explosionTime = -1.0f;
		float                                 menuRotation = 0.0f;
		float                                 yaw = 0.0f;
		float                                 altitude = 7.0f;
		float                                 fireCooldown = 0.0f;
		int                                   playerHealth = 5;
		bool                                  autoFire = true;
		bool                                  shield = false;
		bool                                  firstPerson = false;
		bool                                  won = false;
	};
}

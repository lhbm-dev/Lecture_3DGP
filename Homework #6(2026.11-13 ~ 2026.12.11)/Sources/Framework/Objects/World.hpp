#pragma once

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#define TUK_FRAMEWORK_WORLD using World::World

namespace TUK
{
	class Camera;
	class DirectionalLight;
	class Entity;
	class GPUCommandBuffer;
	class ModelAsset;
	class Transform;
	class SystemContext;

	/**
	 * @class World
	 * @brief 엔티티, 활성 카메라와 광원을 보관하며 월드의 갱신 및 렌더링 순서를 관리합니다.
	 */
	class World
	{
	public:
		World() noexcept = default;
		virtual ~World() noexcept = default;

		World(const World&) = delete;
		World& operator=(const World&) = delete;

		World(World&&) = delete;
		World& operator=(World&&) = delete;

		void Enter(SystemContext& systemContext);
		void EarlyUpdate();
		void FixedUpdate();
		void Update();
		void LateUpdate();
		void PreRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void Render(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void PostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void Exit();

		Entity* Instantiate();
		Entity* Instantiate(const Vector3D<f32>& position, const Quaternion<f32>& rotation);
		Entity* Instantiate(const Vector3D<f32>& position);
		Entity* Instantiate(const Quaternion<f32>& rotation);
		Entity* Instantiate(Transform* parent);
		Entity* Instantiate(const Vector3D<f32>& position, const Quaternion<f32>& rotation, Transform* parent);

		Entity* Instantiate(const ModelAsset* model);
		Entity* Instantiate(const ModelAsset* model, const Vector3D<f32>& position, const Quaternion<f32>& rotation);
		Entity* Instantiate(const ModelAsset* model, const Vector3D<f32>& position);
		Entity* Instantiate(const ModelAsset* model, const Quaternion<f32>& rotation);
		Entity* Instantiate(const ModelAsset* model, Transform* parent);
		Entity* Instantiate(
			const ModelAsset*      model,
			const Vector3D<f32>&   position,
			const Quaternion<f32>& rotation,
			Transform*             parent);

		void Destroy(Entity* entity) noexcept;

		void AddCamera(Camera* camera);
		void RemoveCamera(const Camera* camera);

		void AddDirectionalLight(DirectionalLight* light);
		void RemoveDirectionalLight(const DirectionalLight* light);

		[[nodiscard]] DirectionalLight*       GetMainLight() noexcept;
		[[nodiscard]] const DirectionalLight* GetMainLight() const noexcept;

		[[nodiscard]] std::vector<std::unique_ptr<Entity>> ExtractPersistentEntities();
		void AdoptEntities(std::vector<std::unique_ptr<Entity>>&& adopted);

		[[nodiscard]] bool IsEntered() const noexcept;

		[[nodiscard]] Entity*                    FindEntityByName(std::string_view name) noexcept;
		[[nodiscard]] const Entity*              FindEntityByName(std::string_view name) const noexcept;
		[[nodiscard]] std::vector<Entity*>       FindEntitiesByName(std::string_view name);
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByName(std::string_view name) const;

		[[nodiscard]] Entity*                    FindEntityByTag(std::string_view tag) noexcept;
		[[nodiscard]] const Entity*              FindEntityByTag(std::string_view tag) const noexcept;
		[[nodiscard]] std::vector<Entity*>       FindEntitiesByTag(std::string_view tag);
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByTag(std::string_view tag) const;

		[[nodiscard]] auto GetEntities() noexcept;
		[[nodiscard]] auto GetEntities() const noexcept;

		[[nodiscard]] std::span<Camera* const>       GetCameras() noexcept;
		[[nodiscard]] std::span<const Camera* const> GetCameras() const noexcept;

		[[nodiscard]] std::span<DirectionalLight* const>       GetDirectionalLights() noexcept;
		[[nodiscard]] std::span<const DirectionalLight* const> GetDirectionalLights() const noexcept;

	protected:
		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

		virtual void OnEnter(SystemContext&);
		virtual void OnExit(SystemContext&);

		virtual void OnFixedUpdate(SystemContext&);
		virtual void OnUpdate(SystemContext&);
		virtual void OnLateUpdate(SystemContext&);

	private:
		friend class Entity;

		using WorldCallback = void (World::*)(SystemContext&);
		using EntityCallback = void (Entity::*)();
		using RenderCallback = void (Entity::*)(SystemContext&, GPUCommandBuffer&);

		template <class TCallback>
		void RunPhase(TCallback callback);

		template <class TCallback>
		void ForEachEntity(TCallback callback);

		void UpdateEntities(WorldCallback worldCallback, EntityCallback entityCallback);
		void RenderEntities(RenderCallback callback, SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void DestroyEntities();
		void ClearEntities();

		SystemContext* context = nullptr;
		bool           isEntered = false;
		bool           isRunningPhase = false;

		std::vector<std::unique_ptr<Entity>> objects{};
		std::vector<Camera*>                 activeCameras{};
		std::vector<DirectionalLight*>       activeDirectionalLights{};
	};

	inline bool World::IsEntered() const noexcept
	{
		return isEntered;
	}

	inline auto World::GetEntities() noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<Entity>& entityPtr) -> Entity*
		{
			return entityPtr.get();
		});
	}

	inline auto World::GetEntities() const noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<Entity>& entityPtr) -> const Entity*
		{
			return entityPtr.get();
		});
	}

	inline std::span<Camera* const> World::GetCameras() noexcept
	{
		return activeCameras;
	}

	inline std::span<const Camera* const> World::GetCameras() const noexcept
	{
		return activeCameras;
	}

	inline std::span<DirectionalLight* const> World::GetDirectionalLights() noexcept
	{
		return activeDirectionalLights;
	}

	inline std::span<const DirectionalLight* const> World::GetDirectionalLights() const noexcept
	{
		return activeDirectionalLights;
	}

	inline void World::OnEnter(SystemContext&)
	{
	}

	inline void World::OnExit(SystemContext&)
	{
	}

	inline void World::OnFixedUpdate(SystemContext&)
	{
	}

	inline void World::OnUpdate(SystemContext&)
	{
	}

	inline void World::OnLateUpdate(SystemContext&)
	{
	}
}

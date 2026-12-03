#pragma once

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#define TUK_FRAMEWORK_SCENE using Scene::Scene

namespace TUK
{
	class Camera;
	class DirectionalLight;
	class Entity;
	class GPUCommandBuffer;
	class ModelContent;
	class Transform;
	class SystemContext;

	class Scene
	{
	public:
		Scene() noexcept = default;
		virtual ~Scene() noexcept = default;

		Scene(const Scene&) = delete;
		Scene& operator=(const Scene&) = delete;

		Scene(Scene&&) = delete;
		Scene& operator=(Scene&&) = delete;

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

		Entity* Instantiate(const ModelContent* model);
		Entity* Instantiate(
			const ModelContent* model,
			const Vector3D<f32>& position,
			const Quaternion<f32>& rotation);
		Entity* Instantiate(const ModelContent* model, const Vector3D<f32>& position);
		Entity* Instantiate(const ModelContent* model, const Quaternion<f32>& rotation);
		Entity* Instantiate(const ModelContent* model, Transform* parent);
		Entity* Instantiate(
			const ModelContent* model,
			const Vector3D<f32>& position,
			const Quaternion<f32>& rotation,
			Transform* parent);

		void Destroy(Entity* entity) noexcept;

		void AddCamera(Camera* camera);
		void RemoveCamera(const Camera* camera);

		void AddDirectionalLight(DirectionalLight* light);
		void RemoveDirectionalLight(const DirectionalLight* light);

		[[nodiscard]] DirectionalLight* GetMainLight() noexcept;
		[[nodiscard]] const DirectionalLight* GetMainLight() const noexcept;

		[[nodiscard]] std::vector<std::unique_ptr<Entity>> ExtractPersistentEntities();
		void AdoptEntities(std::vector<std::unique_ptr<Entity>>&& adopted);

		[[nodiscard]] bool IsEntered() const noexcept;

		[[nodiscard]] Entity* FindEntityByName(std::string_view name) noexcept;
		[[nodiscard]] const Entity* FindEntityByName(std::string_view name) const noexcept;
		[[nodiscard]] std::vector<Entity*> FindEntitiesByName(std::string_view name);
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByName(std::string_view name) const;

		[[nodiscard]] Entity* FindEntityByTag(std::string_view tag) noexcept;
		[[nodiscard]] const Entity* FindEntityByTag(std::string_view tag) const noexcept;
		[[nodiscard]] std::vector<Entity*> FindEntitiesByTag(std::string_view tag);
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByTag(std::string_view tag) const;

		[[nodiscard]] auto GetEntities() noexcept;
		[[nodiscard]] auto GetEntities() const noexcept;

		[[nodiscard]] std::span<Camera* const> GetCameras() noexcept;
		[[nodiscard]] std::span<const Camera* const> GetCameras() const noexcept;

		[[nodiscard]] std::span<DirectionalLight* const> GetDirectionalLights() noexcept;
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

		using SceneCallback = void (Scene::*)(SystemContext&);
		using EntityCallback = void (Entity::*)();
		using RenderCallback = void (Entity::*)(SystemContext&, GPUCommandBuffer&);

		template <class TCallback>
		void RunPhase(TCallback callback);

		template <class TCallback>
		void ForEachEntity(TCallback callback);

		void UpdateEntities(SceneCallback sceneCallback, EntityCallback entityCallback);
		void RenderEntities(RenderCallback callback, SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void DestroyEntities();
		void ClearEntities();

		SystemContext* context = nullptr;
		bool isEntered = false;
		bool isRunningPhase = false;

		std::vector<std::unique_ptr<Entity>> objects{};
		std::vector<Camera*> activeCameras{};
		std::vector<DirectionalLight*> activeDirectionalLights{};
	};

	inline bool Scene::IsEntered() const noexcept
	{
		return isEntered;
	}

	inline auto Scene::GetEntities() noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<Entity>& entityPtr) -> Entity*
		{
			return entityPtr.get();
		});
	}

	inline auto Scene::GetEntities() const noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<Entity>& entityPtr) -> const Entity*
		{
			return entityPtr.get();
		});
	}

	inline std::span<Camera* const> Scene::GetCameras() noexcept
	{
		return activeCameras;
	}

	inline std::span<const Camera* const> Scene::GetCameras() const noexcept
	{
		return activeCameras;
	}

	inline std::span<DirectionalLight* const> Scene::GetDirectionalLights() noexcept
	{
		return activeDirectionalLights;
	}

	inline std::span<const DirectionalLight* const> Scene::GetDirectionalLights() const noexcept
	{
		return activeDirectionalLights;
	}

	inline void Scene::OnEnter(SystemContext&)
	{
	}

	inline void Scene::OnExit(SystemContext&)
	{
	}

	inline void Scene::OnFixedUpdate(SystemContext&)
	{
	}

	inline void Scene::OnUpdate(SystemContext&)
	{
	}

	inline void Scene::OnLateUpdate(SystemContext&)
	{
	}
}

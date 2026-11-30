#pragma once

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#define TUK_FRAMEWORK_SCENE using Scene::Scene

namespace TUK
{
	class Camera;
	class DirectionalLight;
	class GameObject;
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

		GameObject* Instantiate();
		GameObject* Instantiate(const Vector3D<f32>& position, const Quaternion<f32>& rotation);
		GameObject* Instantiate(const Vector3D<f32>& position);
		GameObject* Instantiate(const Quaternion<f32>& rotation);
		GameObject* Instantiate(Transform* parent);
		GameObject* Instantiate(const Vector3D<f32>& position, const Quaternion<f32>& rotation, Transform* parent);

		GameObject* Instantiate(const ModelContent* model);
		GameObject* Instantiate(
			const ModelContent* model,
			const Vector3D<f32>& position,
			const Quaternion<f32>& rotation);
		GameObject* Instantiate(const ModelContent* model, const Vector3D<f32>& position);
		GameObject* Instantiate(const ModelContent* model, const Quaternion<f32>& rotation);
		GameObject* Instantiate(const ModelContent* model, Transform* parent);
		GameObject* Instantiate(
			const ModelContent* model,
			const Vector3D<f32>& position,
			const Quaternion<f32>& rotation,
			Transform* parent);

		void Destroy(GameObject* gameObject) noexcept;

		void AddCamera(Camera* camera);
		void RemoveCamera(const Camera* camera);

		void AddDirectionalLight(DirectionalLight* light);
		void RemoveDirectionalLight(const DirectionalLight* light);

		[[nodiscard]] DirectionalLight* GetMainLight() noexcept;
		[[nodiscard]] const DirectionalLight* GetMainLight() const noexcept;

		[[nodiscard]] std::vector<std::unique_ptr<GameObject>> ExtractPersistentObjects();
		void AdoptObjects(std::vector<std::unique_ptr<GameObject>>&& adopted);

		[[nodiscard]] bool IsEntered() const noexcept;

		[[nodiscard]] GameObject* FindGameObjectByName(std::string_view name) noexcept;
		[[nodiscard]] const GameObject* FindGameObjectByName(std::string_view name) const noexcept;
		[[nodiscard]] std::vector<GameObject*> FindObjectsByName(std::string_view name);
		[[nodiscard]] std::vector<const GameObject*> FindObjectsByName(std::string_view name) const;

		[[nodiscard]] GameObject* FindGameObjectByTag(std::string_view tag) noexcept;
		[[nodiscard]] const GameObject* FindGameObjectByTag(std::string_view tag) const noexcept;
		[[nodiscard]] std::vector<GameObject*> FindObjectsByTag(std::string_view tag);
		[[nodiscard]] std::vector<const GameObject*> FindObjectsByTag(std::string_view tag) const;

		[[nodiscard]] auto GetObjects() noexcept;
		[[nodiscard]] auto GetObjects() const noexcept;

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
		friend class GameObject;

		using SceneCallback = void (Scene::*)(SystemContext&);
		using GameObjectCallback = void (GameObject::*)();
		using RenderCallback = void (GameObject::*)(SystemContext&, GPUCommandBuffer&);

		template <class TCallback>
		void RunPhase(TCallback callback);

		template <class TCallback>
		void ForEachGameObject(TCallback callback);

		void UpdateObjects(SceneCallback sceneCallback, GameObjectCallback gameObjectCallback);
		void RenderObjects(RenderCallback callback, SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void DestroyObjects();
		void ClearObjects();

		SystemContext* context = nullptr;
		bool isEntered = false;
		bool isRunningPhase = false;

		std::vector<std::unique_ptr<GameObject>> objects{};
		std::vector<Camera*> activeCameras{};
		std::vector<DirectionalLight*> activeDirectionalLights{};
	};

	inline bool Scene::IsEntered() const noexcept
	{
		return isEntered;
	}

	inline auto Scene::GetObjects() noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<GameObject>& gameObjectPtr) -> GameObject*
		{
			return gameObjectPtr.get();
		});
	}

	inline auto Scene::GetObjects() const noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<GameObject>& gameObjectPtr) -> const GameObject*
		{
			return gameObjectPtr.get();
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

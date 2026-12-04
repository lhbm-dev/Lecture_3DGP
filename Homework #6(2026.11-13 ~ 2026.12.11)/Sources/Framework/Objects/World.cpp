/**
 * @file
 * @brief 카메라별 그리기, 엔티티 갱신과 월드 객체 수명 관리를 구현합니다.
 */

#include "Precompiled.hpp"
#include "World.hpp"

#include "../Core/Common.hpp"

#include "../Graphics/Camera.hpp"
#include "../Graphics/DirectionalLight.hpp"
#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/GPUConstants.hpp"
#include "../Graphics/GPUTarget.hpp"
#include "../Graphics/MeshRenderer.hpp"

#include "../Content/ModelAsset.hpp"

#include "Entity.hpp"
#include "Transform.hpp"

namespace TUK
{
	template <class TCallback>
	void World::RunPhase(TCallback callback)
	{
		if (isRunningPhase)
		{
			return;
		}

		isRunningPhase = true;
		callback();

		if (!isEntered)
		{
			ClearEntities();
		}
		isRunningPhase = false;
	}

	template <class TCallback>
	void World::ForEachEntity(TCallback callback)
	{
		const usize count = objects.size();
		for (usize index = 0; index < count && isEntered; ++index)
		{
			Entity& entity = *objects[index];
			if (!entity.IsDestroyed())
			{
				callback(entity);
			}
		}
	}

	void World::Enter(SystemContext& systemContext)
	{
		if (isEntered)
		{
			return;
		}

		context = &systemContext;
		RunPhase([this]()
		{
			isEntered = true;
			OnEnter(GetSystemContext());
		});
	}

	SystemContext& World::GetSystemContext() const noexcept
	{
		ASSERT_FMT(context, "World has no system context.");
		return *context;
	}

	void World::EarlyUpdate()
	{
		if (isEntered)
		{
			RunPhase([this]()
			{
				DestroyEntities();
			});
		}
	}

	void World::FixedUpdate()
	{
		UpdateEntities(&World::OnFixedUpdate, &Entity::FixedUpdate);
	}

	void World::Update()
	{
		UpdateEntities(&World::OnUpdate, &Entity::Update);
	}

	void World::LateUpdate()
	{
		UpdateEntities(&World::OnLateUpdate, &Entity::LateUpdate);
	}

	void World::PreRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		if (isEntered)
		{
			RunPhase([this, &systemContext, &commandBuffer]()
			{
				RenderEntities(&Entity::PreRender, systemContext, commandBuffer);
			});
		}
	}

	void World::Render(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		if (!isEntered)
		{
			return;
		}

		RunPhase([this, &systemContext, &commandBuffer]()
		{
			for (const Camera* activeCamera : activeCameras)
			{
				ASSERT_FMT(activeCamera, "활성화된 카메라가 nullptr입니다.");

				if (!isEntered)
				{
					break;
				}

				if (!activeCamera->IsEnabled() || activeCamera->IsDestroyed())
				{
					continue;
				}

				const Entity* owner = activeCamera->GetOwner();
				ASSERT_FMT(owner, "활성화된 카메라의 소유자가 nullptr입니다.");

				if (!owner->IsEnabled() || owner->IsDestroyed())
				{
					continue;
				}

				if (commandBuffer.GetActiveTargetFormat() == DXGI_FORMAT_UNKNOWN)
				{
					LOG_ERROR("카메라를 적용하기 전에 렌더 타깃을 설정해야 합니다.");
					continue;
				}

				const auto& viewport = activeCamera->GetViewport();
				const auto& scissor = activeCamera->GetScissorRect();
				const auto& bounds = commandBuffer.GetActiveTargetBounds();
				if (viewport.Width <= 0.0f || viewport.Height <= 0.0f)
				{
					continue;
				}

				const f32        targetWidth = static_cast<f32>(bounds.right);
				const f32        targetHeight = static_cast<f32>(bounds.bottom);
				const D3D12_RECT clearRect{
					std::max(
						scissor.left,
						static_cast<LONG>(std::floor(std::clamp(viewport.TopLeftX, 0.0f, targetWidth)))),
					std::max(
						scissor.top,
						static_cast<LONG>(std::floor(std::clamp(viewport.TopLeftY, 0.0f, targetHeight)))),
					std::min(
						scissor.right,
						static_cast<LONG>(
							std::ceil(std::clamp(viewport.TopLeftX + viewport.Width, 0.0f, targetWidth)))),
					std::min(
						scissor.bottom,
						static_cast<LONG>(
							std::ceil(std::clamp(viewport.TopLeftY + viewport.Height, 0.0f, targetHeight))))
				};
				if (clearRect.left >= clearRect.right || clearRect.top >= clearRect.bottom)
				{
					continue;
				}

				Vector3D<f32>  lightDir{ -0.5f, -1.0f, 0.5f };
				f32            lightIntensity = 1.0f;
				ColorRGBA<f32> lightColor = ColorRGBA<f32>::GetWhite();
				ColorRGBA<f32> ambientColor{ 0.15f, 0.15f, 0.15f, 1.0f };

				if (const DirectionalLight* mainLight = GetMainLight())
				{
					lightDir = mainLight->GetDirection();
					lightIntensity = mainLight->GetIntensity();
					lightColor = mainLight->GetColor();
					ambientColor = mainLight->GetAmbientColor();
				}

				const CameraConstants constants{ .view = activeCamera->GetViewMatrix(),
												 .projection = activeCamera->GetProjectionMatrix(),
												 .lightDirection = lightDir,
												 .lightIntensity = lightIntensity,
												 .lightColor = lightColor,
												 .ambientLightColor = ambientColor };
				if (auto uploaded = commandBuffer.SetGraphicsConstants(constants); !uploaded)
				{
					LOG_ERROR("월드의 카메라 상수 설정에 실패했습니다: {}", uploaded.error());
					continue;
				}

				commandBuffer.SetViewport(viewport);
				commandBuffer.SetScissorRect(scissor);
				const auto& clearColor = activeCamera->GetClearColor();
				const f32   color[]{ clearColor.GetR(), clearColor.GetG(), clearColor.GetB(), clearColor.GetA() };
				commandBuffer.ClearRenderTarget(color, clearRect);
				commandBuffer.ClearDepthStencil(GPUTarget::DEPTH_CLEAR_VALUE, clearRect);

				RenderEntities(&Entity::Render, systemContext, commandBuffer);
#ifdef _DEBUG
				RenderEntities(&Entity::DrawGizmos, systemContext, commandBuffer);
#endif
			}
		});
	}

	void World::PostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		if (isEntered)
		{
			RunPhase([this, &systemContext, &commandBuffer]()
			{
				RenderEntities(&Entity::PostRender, systemContext, commandBuffer);
			});
		}
	}

	void World::Exit()
	{
		const auto exit = [this]()
		{
			if (isEntered)
			{
				isEntered = false;
				OnExit(GetSystemContext());
			}
		};

		if (isRunningPhase)
		{
			exit();
		}
		else
		{
			RunPhase(exit);
		}
	}

	void World::UpdateEntities(WorldCallback worldCallback, EntityCallback entityCallback)
	{
		ASSERT_FMT(worldCallback, "worldCallback이 nullptr입니다.");
		ASSERT_FMT(entityCallback, "entityCallback이 nullptr입니다.");

		if (!isEntered)
		{
			return;
		}

		RunPhase([this, worldCallback, entityCallback]()
		{
			DestroyEntities();
			if (!isEntered)
			{
				return;
			}
			(this->*worldCallback)(GetSystemContext());
			ForEachEntity([entityCallback](Entity& entity)
			{
				(entity.*entityCallback)();
			});
		});
	}

	void World::RenderEntities(RenderCallback callback, SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");

		ForEachEntity([callback, &systemContext, &commandBuffer](Entity& entity)
		{
			(entity.*callback)(systemContext, commandBuffer);
		});
	}

	Entity* World::Instantiate()
	{
		auto    entity = std::make_unique<Entity>(this);
		Entity* result = entity.get();
		objects.push_back(std::move(entity));
		return result;
	}

	Entity* World::Instantiate(const Vector3D<f32>& position, const Quaternion<f32>& rotation)
	{
		return Instantiate(position, rotation, nullptr);
	}

	Entity* World::Instantiate(const Vector3D<f32>& position)
	{
		Entity* entity = Instantiate(static_cast<Transform*>(nullptr));
		entity->GetComponent<Transform>()->SetLocalPosition(position);
		return entity;
	}

	Entity* World::Instantiate(const Quaternion<f32>& rotation)
	{
		Entity* entity = Instantiate(static_cast<Transform*>(nullptr));
		entity->GetComponent<Transform>()->SetLocalRotation(rotation);
		return entity;
	}

	Entity* World::Instantiate(Transform* parent)
	{
		Entity* entity = Instantiate();
		entity->AddComponent<Transform>()->SetParent(parent);
		return entity;
	}

	Entity* World::Instantiate(const Vector3D<f32>& position, const Quaternion<f32>& rotation, Transform* parent)
	{
		Entity*    entity = Instantiate(parent);
		Transform* transform = entity->GetComponent<Transform>();
		transform->SetLocalPosition(position);
		transform->SetLocalRotation(rotation);
		return entity;
	}

	Entity* World::Instantiate(const ModelAsset* model)
	{
		return Instantiate(model, static_cast<Transform*>(nullptr));
	}

	Entity* World::Instantiate(const ModelAsset* model, const Vector3D<f32>& position, const Quaternion<f32>& rotation)
	{
		return Instantiate(model, position, rotation, nullptr);
	}

	Entity* World::Instantiate(const ModelAsset* model, const Vector3D<f32>& position)
	{
		Entity* entity = Instantiate(model);
		if (entity)
		{
			entity->GetComponent<Transform>()->SetLocalPosition(position);
		}
		return entity;
	}

	Entity* World::Instantiate(const ModelAsset* model, const Quaternion<f32>& rotation)
	{
		Entity* entity = Instantiate(model);
		if (entity)
		{
			entity->GetComponent<Transform>()->SetLocalRotation(rotation);
		}
		return entity;
	}

	Entity* World::Instantiate(const ModelAsset* modelAsset, Transform* parent)
	{
		ASSERT_FMT(modelAsset, "인스턴스화할 모델이 nullptr입니다.");

		const ModelAsset& model = *modelAsset;

		const std::span<const Submodel> submodels = model.GetSubmodels();
		if (submodels.empty())
		{
			LOG_ERROR("모델에 서브모델이 없습니다: {}", model.GetName());
			return nullptr;
		}

		for (const Submodel& submodel : submodels)
		{
			if ((submodel.mesh != nullptr) != (submodel.material != nullptr))
			{
				LOG_ERROR("모델 노드의 메시와 머티리얼은 함께 지정해야 합니다: {}", submodel.name);
				return nullptr;
			}
		}

		std::vector<Entity*>    nodeObjects(submodels.size(), nullptr);
		std::vector<Transform*> nodeTransforms(submodels.size(), nullptr);
		for (usize index = 0; index < submodels.size(); ++index)
		{
			const Submodel& node = submodels[index];

			Entity* entity = Instantiate();
			entity->SetName(model.GetName());

			Transform* transform = entity->AddComponent<Transform>();
			if (node.parentIndex >= 0 && static_cast<usize>(node.parentIndex) < index)
			{
				transform->SetParent(nodeTransforms[static_cast<usize>(node.parentIndex)]);
			}
			else if (parent)
			{
				transform->SetParent(parent);
			}

			transform->SetLocalPosition(node.localPosition);
			transform->SetLocalRotation(node.localRotation);
			transform->SetLocalScale(node.localScale);

			if (node.mesh && node.material)
			{
				MeshRenderer* renderer = entity->AddComponent<MeshRenderer>();
				renderer->SetMesh(node.mesh);
				renderer->SetMaterial(node.material);
			}

			nodeObjects[index] = entity;
			nodeTransforms[index] = transform;
		}
		return nodeObjects.front();
	}

	Entity* World::Instantiate(
		const ModelAsset*      model,
		const Vector3D<f32>&   position,
		const Quaternion<f32>& rotation,
		Transform*             parent)
	{
		Entity* entity = Instantiate(model, parent);
		if (entity)
		{
			Transform* transform = entity->GetComponent<Transform>();
			transform->SetLocalPosition(position);
			transform->SetLocalRotation(rotation);
		}
		return entity;
	}

	void World::Destroy(Entity* entity) noexcept
	{
		ASSERT_FMT(entity, "삭제할 엔티티가 nullptr입니다.");

		if (entity)
		{
			entity->Destroy();
		}
	}

	void World::DestroyEntities()
	{
		if (!isEntered)
		{
			return;
		}

		const auto destroyedCount = std::ranges::count_if(
			objects,
			[](const auto& entity)
		{
			return entity->IsDestroyed();
		});
		if (destroyedCount == 0)
		{
			return;
		}

		std::vector<std::unique_ptr<Entity>> destroyed;
		destroyed.reserve(static_cast<usize>(destroyedCount));

		usize remainingCount = 0;
		for (usize index = 0; index < objects.size(); ++index)
		{
			if (objects[index]->IsDestroyed())
			{
				destroyed.push_back(std::move(objects[index]));
			}
			else
			{
				if (remainingCount != index)
				{
					objects[remainingCount] = std::move(objects[index]);
				}
				++remainingCount;
			}
		}
		objects.resize(remainingCount);
	}

	void World::ClearEntities()
	{
		if (objects.empty())
		{
			activeCameras.clear();
			activeDirectionalLights.clear();
			return;
		}

		std::vector<std::unique_ptr<Entity>> removing = std::move(objects);
		objects.clear();

		for (std::unique_ptr<Entity>& entity : removing | std::views::reverse)
		{
			entity->Destroy();
			entity.reset();
		}

		activeCameras.clear();
		activeDirectionalLights.clear();
	}

	void World::AddCamera(Camera* camera)
	{
		ASSERT_FMT(camera, "등록할 카메라가 nullptr입니다.");

		if (camera && std::ranges::find(activeCameras, camera) == activeCameras.end())
		{
			activeCameras.push_back(camera);
		}
	}

	void World::RemoveCamera(const Camera* camera)
	{
		ASSERT_FMT(camera, "등록 해제할 카메라가 nullptr입니다.");

		std::erase(activeCameras, camera);
	}

	void World::AddDirectionalLight(DirectionalLight* light)
	{
		ASSERT_FMT(light, "등록할 라이트가 nullptr입니다.");

		if (light && std::ranges::find(activeDirectionalLights, light) == activeDirectionalLights.end())
		{
			activeDirectionalLights.push_back(light);
		}
	}

	void World::RemoveDirectionalLight(const DirectionalLight* light)
	{
		ASSERT_FMT(light, "등록 해제할 라이트가 nullptr입니다.");

		std::erase(activeDirectionalLights, light);
	}

	DirectionalLight* World::GetMainLight() noexcept
	{
		for (DirectionalLight* light : activeDirectionalLights)
		{
			if (light && light->IsEnabled() && !light->IsDestroyed())
			{
				const Entity* owner = light->GetOwner();
				if (owner && owner->IsEnabled() && !owner->IsDestroyed())
				{
					return light;
				}
			}
		}

		return nullptr;
	}

	const DirectionalLight* World::GetMainLight() const noexcept
	{
		for (const DirectionalLight* light : activeDirectionalLights)
		{
			if (light && light->IsEnabled() && !light->IsDestroyed())
			{
				const Entity* owner = light->GetOwner();
				if (owner && owner->IsEnabled() && !owner->IsDestroyed())
				{
					return light;
				}
			}
		}

		return nullptr;
	}

	std::vector<std::unique_ptr<Entity>> World::ExtractPersistentEntities()
	{
		std::vector<std::unique_ptr<Entity>> extracted;
		for (auto object = objects.begin(); object != objects.end();)
		{
			Entity* entity = object->get();
			if (entity->ShouldDontDestoryOnLoad() && !entity->IsDestroyed())
			{
				if (Camera* camera = entity->GetComponent<Camera>())
				{
					RemoveCamera(camera);
				}

				extracted.push_back(std::move(*object));
				object = objects.erase(object);
			}
			else
			{
				++object;
			}
		}

		return extracted;
	}

	void World::AdoptEntities(std::vector<std::unique_ptr<Entity>>&& adopted)
	{
		for (std::unique_ptr<Entity>& entity : adopted)
		{
			if (!entity)
			{
				continue;
			}

			entity->world = this;
			if (Camera* camera = entity->GetComponent<Camera>())
			{
				AddCamera(camera);
			}

			objects.push_back(std::move(entity));
		}
	}

	Entity* World::FindEntityByName(std::string_view name) noexcept
	{
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	const Entity* World::FindEntityByName(std::string_view name) const noexcept
	{
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	std::vector<Entity*> World::FindEntitiesByName(std::string_view name)
	{
		std::vector<Entity*> result;
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}

	std::vector<const Entity*> World::FindEntitiesByName(std::string_view name) const
	{
		std::vector<const Entity*> result;
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}

	Entity* World::FindEntityByTag(std::string_view tag) noexcept
	{
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	const Entity* World::FindEntityByTag(std::string_view tag) const noexcept
	{
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	std::vector<Entity*> World::FindEntitiesByTag(std::string_view tag)
	{
		std::vector<Entity*> result;
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}

	std::vector<const Entity*> World::FindEntitiesByTag(std::string_view tag) const
	{
		std::vector<const Entity*> result;
		for (const std::unique_ptr<Entity>& entity : objects)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}
}

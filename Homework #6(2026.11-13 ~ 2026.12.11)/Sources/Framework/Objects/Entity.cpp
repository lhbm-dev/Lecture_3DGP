/**
 * @file
 * @brief 컴포넌트의 갱신, 렌더링과 파괴 콜백 순서를 구현합니다.
 */

#include "Precompiled.hpp"
#include "Entity.hpp"

#include "../Core/Common.hpp"

#include "World.hpp"

namespace TUK
{
	Entity::~Entity() noexcept
	{
		DestroyAllComponents();
	}

	SystemContext& Entity::GetSystemContext() const noexcept
	{
		ASSERT_FMT(world, "Entity has no world.");
		return world->GetSystemContext();
	}

	SystemContext& Component::GetSystemContext() const noexcept
	{
		ASSERT_FMT(owner, "Component has no owner.");
		return owner->GetSystemContext();
	}

	void Entity::FixedUpdate()
	{
		UpdateComponents(&Component::OnFixedUpdate);
	}

	void Entity::Update()
	{
		UpdateComponents(&Component::OnUpdate);
	}

	void Entity::LateUpdate()
	{
		UpdateComponents(&Component::OnLateUpdate);
	}

	void Entity::PreRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		RenderComponents(&Component::OnPreRender, systemContext, commandBuffer);
	}

	void Entity::Render(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		RenderComponents(&Component::OnRender, systemContext, commandBuffer);
	}

	void Entity::PostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		RenderComponents(&Component::OnPostRender, systemContext, commandBuffer);
	}

#ifdef _DEBUG
	void Entity::DrawGizmos(SystemContext& systemContext, GPUCommandBuffer& commandBuffer)
	{
		RenderComponents(&Component::OnDrawGizmos, systemContext, commandBuffer);
	}
#endif

	void Entity::UpdateComponents(ComponentCallback callback)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");

		if (!world || !world->IsEntered() || isDestroyed)
		{
			return;
		}

		DestroyComponents();

		const usize count = components.size();
		for (usize index = 0; index < count && world->IsEntered() && isEnabled && !isDestroyed; ++index)
		{
			Component* component = components[index].get();
			if (!component->IsEnabled() || component->IsDestroyed())
			{
				continue;
			}

			if (!component->IsStarted())
			{
				component->SetStarted(true);
				component->OnStart(GetSystemContext());
				if (!world->IsEntered() || !isEnabled || isDestroyed || !component->IsEnabled() ||
					component->IsDestroyed())
				{
					continue;
				}
			}

			(component->*callback)(GetSystemContext());
		}
	}

	void Entity::RenderComponents(
		RenderCallback    callback,
		SystemContext&    systemContext,
		GPUCommandBuffer& commandBuffer)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");

		const usize count = components.size();
		for (usize index = 0; index < count && world->IsEntered() && isEnabled && !isDestroyed; ++index)
		{
			Component* component = components[index].get();
			if (component->IsStarted() && component->IsEnabled() && !component->IsDestroyed())
			{
				(component->*callback)(systemContext, commandBuffer);
			}
		}
	}

	void Entity::DestroyComponents()
	{
		const auto destroyedCount = std::ranges::count_if(
			components,
			[](const auto& component)
		{
			return component->IsDestroyed();
		});
		if (destroyedCount == 0)
		{
			return;
		}

		std::vector<std::unique_ptr<Component>> destroyed;
		destroyed.reserve(static_cast<usize>(destroyedCount));
		std::erase_if(
			componentsByType,
			[](const auto& entry)
		{
			return entry.second->IsDestroyed();
		});

		usize remainingCount = 0;
		for (usize index = 0; index < components.size(); ++index)
		{
			if (components[index]->IsDestroyed())
			{
				destroyed.push_back(std::move(components[index]));
			}
			else
			{
				if (remainingCount != index)
				{
					components[remainingCount] = std::move(components[index]);
				}
				++remainingCount;
			}
		}
		components.resize(remainingCount);

		for (const auto& component : components)
		{
			componentsByType[std::type_index(typeid(*component))] = component.get();
		}

		for (const auto& component : destroyed)
		{
			if (component->IsEnabled())
			{
				component->OnDisable(GetSystemContext());
			}
			component->OnDestroy(GetSystemContext());
		}
	}

	void Entity::DestroyAllComponents()
	{
		if (components.empty())
		{
			return;
		}

		componentsByType.clear();
		std::vector<std::unique_ptr<Component>> removing = std::move(components);
		components.clear();

		for (const auto& component : removing | std::views::reverse)
		{
			const bool wasEnabled = component->IsEnabled();
			component->Destroy();
			if (wasEnabled)
			{
				component->OnDisable(GetSystemContext());
			}
			component->OnDestroy(GetSystemContext());
		}
	}
}

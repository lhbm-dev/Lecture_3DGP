#pragma once

#include "../Core/Common.hpp"

#include "Component.hpp"

namespace TUK
{
	class World;

	/**
	 * @class Entity
	 * @brief 월드 안에서 컴포넌트를 소유하고 갱신과 제거를 조정합니다.
	 */
	class Entity
	{
	public:
		explicit Entity(World* owningWorld) noexcept;
		explicit Entity(World* owningWorld, std::string_view entityName) noexcept;
		explicit Entity(World* owningWorld, std::string_view entityName, std::string_view entityTag) noexcept;
		virtual ~Entity() noexcept;

		Entity(const Entity&) = delete;
		Entity& operator=(const Entity&) = delete;

		Entity(Entity&&) noexcept = default;
		Entity& operator=(Entity&&) noexcept = default;

		void FixedUpdate();
		void Update();
		void LateUpdate();
		void PreRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void Render(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void PostRender(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
#ifdef _DEBUG
		void DrawGizmos(SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
#endif

		[[nodiscard]] const std::string& GetName() const noexcept;
		void                             SetName(std::string_view value) noexcept;

		[[nodiscard]] const std::string& GetTag() const noexcept;
		void                             SetTag(std::string_view value) noexcept;

		[[nodiscard]] bool CompareTag(std::string_view value) const noexcept;

		[[nodiscard]] const World* GetWorld() const noexcept;
		[[nodiscard]] World*       GetWorld() noexcept;

		[[nodiscard]] bool IsEnabled() const noexcept;
		void               SetEnabled(bool value) noexcept;

		[[nodiscard]] bool ShouldDontDestoryOnLoad() const noexcept;
		void               SetDontDestroyOnLoad(bool value) noexcept;

		[[nodiscard]] bool IsDestroyed() const noexcept;
		void               Destroy() noexcept;

		/**
		 * @brief 컴포넌트를 엔티티에 부착한 뒤 초기화 콜백을 즉시 실행합니다.
		 * @tparam TComponent 생성할 컴포넌트 타입
		 * @return 엔티티가 소유하는 컴포넌트의 비소유 포인터
		 */
		template <std::derived_from<Component> TComponent>
		TComponent* AddComponent();

		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponent() noexcept;

		template <std::derived_from<Component> TComponent>
		[[nodiscard]] const TComponent* GetComponent() const noexcept;

		template <std::derived_from<Component> TComponent>
		[[nodiscard]] bool HasComponent() const noexcept;

		template <std::derived_from<Component> TComponent>
		bool RemoveComponent() noexcept;

		[[nodiscard]] auto GetComponents() noexcept;
		[[nodiscard]] auto GetComponents() const noexcept;

	private:
		friend class World;
		friend class Component;

		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

		using ComponentCallback = void (Component::*)(SystemContext&);
		using RenderCallback = void (Component::*)(SystemContext&, GPUCommandBuffer&);

		void UpdateComponents(ComponentCallback callback);
		void RenderComponents(RenderCallback callback, SystemContext& systemContext, GPUCommandBuffer& commandBuffer);
		void DestroyComponents();
		void DestroyAllComponents();

		std::string name{ "New GameObject" };
		std::string tag{ "Untagged" };

		std::vector<std::unique_ptr<Component>>         components;
		std::unordered_map<std::type_index, Component*> componentsByType;

		World* world = nullptr;

		bool isEnabled = true;
		bool dontDestroyOnLoad = false;
		bool isDestroyed = false;
	};

	inline Entity::Entity(World* owningWorld) noexcept
		: world(owningWorld)
	{
		ASSERT_FMT(owningWorld, "엔티티의 월드가 nullptr입니다.");
	}

	inline Entity::Entity(World* owningWorld, std::string_view entityName) noexcept
		: name(entityName)
		, world(owningWorld)
	{
		ASSERT_FMT(owningWorld, "엔티티의 월드가 nullptr입니다.");
	}

	inline Entity::Entity(World* owningWorld, std::string_view entityName, std::string_view entityTag) noexcept
		: name(entityName)
		, tag(entityTag)
		, world(owningWorld)
	{
		ASSERT_FMT(owningWorld, "엔티티의 월드가 nullptr입니다.");
	}

	inline const std::string& Entity::GetName() const noexcept
	{
		return name;
	}

	inline void Entity::SetName(std::string_view value) noexcept
	{
		name = value;
	}

	inline const std::string& Entity::GetTag() const noexcept
	{
		return tag;
	}

	inline void Entity::SetTag(std::string_view value) noexcept
	{
		tag = value;
	}

	inline bool Entity::CompareTag(std::string_view value) const noexcept
	{
		return std::string_view(tag) == value;
	}

	inline const World* Entity::GetWorld() const noexcept
	{
		return world;
	}

	inline World* Entity::GetWorld() noexcept
	{
		return world;
	}

	inline bool Entity::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void Entity::SetEnabled(bool value) noexcept
	{
		isEnabled = value;
	}

	inline bool Entity::ShouldDontDestoryOnLoad() const noexcept
	{
		return dontDestroyOnLoad;
	}

	inline void Entity::SetDontDestroyOnLoad(bool value) noexcept
	{
		dontDestroyOnLoad = value;
	}

	inline bool Entity::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	inline void Entity::Destroy() noexcept
	{
		isDestroyed = true;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Entity::AddComponent()
	{
		auto        component = std::make_unique<TComponent>(this);
		TComponent* componentPtr = component.get();

		components.push_back(std::move(component));
		componentsByType[std::type_index(typeid(TComponent))] = componentPtr;

		Component& addedComponent = *componentPtr;
		addedComponent.OnAwake(GetSystemContext());
		if (addedComponent.IsEnabled() && !addedComponent.IsDestroyed())
		{
			addedComponent.OnEnable(GetSystemContext());
		}

		return componentPtr;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Entity::GetComponent() noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* Entity::GetComponent() const noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<const TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Entity::HasComponent() const noexcept
	{
		return GetComponent<TComponent>() != nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Entity::RemoveComponent() noexcept
	{
		TComponent* component = GetComponent<TComponent>();
		if (!component)
		{
			return false;
		}

		component->Destroy();
		return true;
	}

	inline auto Entity::GetComponents() noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<Component>& componentPtr) -> Component*
		{
			return componentPtr.get();
		});
	}

	inline auto Entity::GetComponents() const noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<Component>& componentPtr) -> const Component*
		{
			return componentPtr.get();
		});
	}
}

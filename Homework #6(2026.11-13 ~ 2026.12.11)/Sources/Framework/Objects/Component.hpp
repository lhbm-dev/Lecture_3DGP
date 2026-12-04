#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	class SystemContext;

	class Entity;
	class GPUCommandBuffer;

	class Component
	{
	public:
		explicit Component(Entity* owningEntity) noexcept;
		virtual ~Component() noexcept = default;

		Component(const Component&) = delete;
		Component& operator=(const Component&) = delete;

		Component(Component&&) noexcept = default;
		Component& operator=(Component&&) noexcept = default;

		virtual void OnAwake(SystemContext&);
		virtual void OnStart(SystemContext&);

		virtual void OnEnable(SystemContext&);
		virtual void OnDisable(SystemContext&);

		virtual void OnFixedUpdate(SystemContext&);
		virtual void OnUpdate(SystemContext&);
		virtual void OnLateUpdate(SystemContext&);

		virtual void OnPreRender(SystemContext&, GPUCommandBuffer& commandBuffer);
		virtual void OnRender(SystemContext&, GPUCommandBuffer& commandBuffer);
		virtual void OnPostRender(SystemContext&, GPUCommandBuffer& commandBuffer);
#ifdef _DEBUG
		virtual void OnDrawGizmos(SystemContext&, GPUCommandBuffer& commandBuffer);
#endif

		virtual void OnDestroy(SystemContext&);

		[[nodiscard]] const Entity* GetOwner() const noexcept;
		[[nodiscard]] Entity*       GetOwner() noexcept;

		[[nodiscard]] bool IsStarted() const noexcept;
		void               SetStarted(bool value) noexcept;

		[[nodiscard]] bool IsEnabled() const noexcept;
		void               SetEnabled(bool value) noexcept;

		[[nodiscard]] bool IsDestroyed() const noexcept;
		void               Destroy() noexcept;

	protected:
		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

	private:
		Entity* owner = nullptr;

		bool isStarted = false;
		bool isEnabled = true;
		bool isDestroyed = false;
	};

	inline Component::Component(Entity* owningEntity) noexcept
		: owner(owningEntity)
	{
		ASSERT_FMT(owningEntity, "컴포넌트 소유자가 nullptr입니다.");
	}

	inline void Component::OnAwake(SystemContext&)
	{
	}

	inline void Component::OnStart(SystemContext&)
	{
	}

	inline void Component::OnEnable(SystemContext&)
	{
	}

	inline void Component::OnDisable(SystemContext&)
	{
	}

	inline void Component::OnFixedUpdate(SystemContext&)
	{
	}

	inline void Component::OnUpdate(SystemContext&)
	{
	}

	inline void Component::OnLateUpdate(SystemContext&)
	{
	}

	inline void Component::OnPreRender(SystemContext&, GPUCommandBuffer&)
	{
	}

	inline void Component::OnRender(SystemContext&, GPUCommandBuffer&)
	{
	}

	inline void Component::OnPostRender(SystemContext&, GPUCommandBuffer&)
	{
	}

#ifdef _DEBUG
	inline void Component::OnDrawGizmos(SystemContext&, GPUCommandBuffer&)
	{
	}
#endif

	inline void Component::OnDestroy(SystemContext&)
	{
	}

	inline const Entity* Component::GetOwner() const noexcept
	{
		return owner;
	}

	inline Entity* Component::GetOwner() noexcept
	{
		return owner;
	}

	inline bool Component::IsStarted() const noexcept
	{
		return isStarted;
	}

	inline void Component::SetStarted(bool value) noexcept
	{
		isStarted = value;
	}

	inline bool Component::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void Component::SetEnabled(bool value) noexcept
	{
		if (isDestroyed || isEnabled == value)
		{
			return;
		}

		isEnabled = value;
		if (isEnabled)
		{
			OnEnable(GetSystemContext());
		}
		else
		{
			OnDisable(GetSystemContext());
		}
	}

	inline bool Component::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	inline void Component::Destroy() noexcept
	{
		isDestroyed = true;
	}
}

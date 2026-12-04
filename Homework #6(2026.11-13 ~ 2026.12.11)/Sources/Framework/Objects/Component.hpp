#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	class SystemContext;

	class Entity;
	class GPUCommandBuffer;

	/**
	 * @class Component
	 * @brief 엔티티에 부착되는 동작의 생명주기와 렌더링 콜백을 정의합니다.
	 */
	class Component
	{
	public:
		explicit Component(Entity* owningEntity) noexcept;
		virtual ~Component() noexcept = default;

		Component(const Component&) = delete;
		Component& operator=(const Component&) = delete;

		Component(Component&&) noexcept = default;
		Component& operator=(Component&&) noexcept = default;

		/**
		 * @brief 엔티티에 부착된 직후 컴포넌트 초기화를 수행하는 콜백입니다.
		 */
		virtual void OnAwake(SystemContext&);
		/**
		 * @brief 활성 컴포넌트가 처음 갱신되기 직전에 호출됩니다.
		 */
		virtual void OnStart(SystemContext&);

		/**
		 * @brief 컴포넌트가 활성 상태로 바뀔 때 호출됩니다.
		 */
		virtual void OnEnable(SystemContext&);
		/**
		 * @brief 컴포넌트가 비활성화되거나 활성 상태에서 제거되기 직전에 호출됩니다.
		 */
		virtual void OnDisable(SystemContext&);

		/**
		 * @brief 고정 시간 간격의 갱신 단계에서 호출됩니다.
		 */
		virtual void OnFixedUpdate(SystemContext&);
		/**
		 * @brief 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate(SystemContext&);
		/**
		 * @brief 일반 갱신이 끝난 뒤 프레임을 마무리하는 단계에서 호출됩니다.
		 */
		virtual void OnLateUpdate(SystemContext&);

		/**
		 * @brief 월드의 카메라별 그리기 단계 전에 렌더링 준비 명령을 기록합니다.
		 * @param[in,out] commandBuffer 현재 프레임에 GPU 명령을 기록할 버퍼
		 */
		virtual void OnPreRender(SystemContext&, GPUCommandBuffer& commandBuffer);
		/**
		 * @brief 활성 카메라의 타깃에 그리기 명령을 기록합니다.
		 * @param[in,out] commandBuffer 현재 프레임에 GPU 명령을 기록할 버퍼
		 */
		virtual void OnRender(SystemContext&, GPUCommandBuffer& commandBuffer);
		/**
		 * @brief 카메라별 월드 그리기 이후 화면 오버레이 등에 필요한 명령을 기록합니다.
		 * @param[in,out] commandBuffer 현재 프레임에 GPU 명령을 기록할 버퍼
		 */
		virtual void OnPostRender(SystemContext&, GPUCommandBuffer& commandBuffer);
#ifdef _DEBUG
		/**
		 * @brief 디버그 구성에서 시각적 점검용 그리기 명령을 기록합니다.
		 * @param[in,out] commandBuffer 현재 프레임에 GPU 명령을 기록할 버퍼
		 */
		virtual void OnDrawGizmos(SystemContext&, GPUCommandBuffer& commandBuffer);
#endif

		/**
		 * @brief 엔티티가 컴포넌트를 제거할 때 해제 작업을 수행하는 콜백입니다.
		 */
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

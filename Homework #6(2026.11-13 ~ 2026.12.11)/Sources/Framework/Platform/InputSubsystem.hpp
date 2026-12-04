#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

#include "DisplayEvents.hpp"
#include "InputAction.hpp"
#include "InputEvents.hpp"
#include "InputProvider.hpp"

namespace TUK
{
	class Display;

	/**
	 * @class InputSubsystem
	 * @brief 플랫폼 입력을 수집하고 포커스, 입력 액션 및 커서 상태를 관리합니다.
	 */
	class InputSubsystem : public AppSubsystem
	{
	public:
		InputSubsystem() noexcept;

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) override;
		void         OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

		[[nodiscard]] bool IsInputEnabled() const noexcept;
		void               SetInputEnabled(bool value) noexcept;

		InputAction*                     AddAction(std::string_view name);
		void                             RemoveAction(std::string_view name) noexcept;
		[[nodiscard]] InputAction*       GetAction(std::string_view name) noexcept;
		[[nodiscard]] const InputAction* GetAction(std::string_view name) const noexcept;

		void OnDisplayCreate(const DisplayCreateEvent& event);
		void OnDisplayClose(const DisplayCloseEvent& event);
		void OnDisplayFocus(const DisplayFocusEvent& event);
		void OnInputActivation(const InputActivationEvent& event);

		[[nodiscard]] const Display*       GetActiveDisplay() const noexcept;
		[[nodiscard]] const InputProvider* GetProvider() const noexcept;

		[[nodiscard]] bool          IsKeyPressed(KeyCode keyCode) const noexcept;
		[[nodiscard]] bool          IsKeyHeld(KeyCode keyCode) const noexcept;
		[[nodiscard]] bool          IsMouseButtonPressed(ButtonCode button) const noexcept;
		[[nodiscard]] Vector2D<i32> GetMousePositionDelta() const noexcept;

		void EnableCursorBlock(SystemContext& systemContext, bool enabled) noexcept;
		void SetCursorBoundary(SystemContext& systemContext, const D3D12_RECT& boundary) noexcept;
		void UpdateCursorClip(SystemContext& systemContext) noexcept;

	private:
		void SetCursorVisible(bool visible) noexcept;

		bool       cursorClipped = false;
		bool       cursorBlockEnabled = false;
		D3D12_RECT cursorBoundary{};
		i32        cursorHideCalls = 0;
		void       PollKeyboard(InputProvider& targetProvider) noexcept;
		void       PollMouse(InputProvider& targetProvider) noexcept;
		void       ResetInputState() noexcept;

		Microsoft::WRL::ComPtr<GameInput::v3::IGameInput> gameInput;

		const Display*                                                activeDisplay = nullptr;
		InputProvider                                                 provider{};
		std::unordered_map<std::string, std::unique_ptr<InputAction>> actions;

		bool          isInputEnabled = true;
		bool          needsInputSync = false;
		bool          hasMouseHistory = false;
		Vector2D<i32> lastMousePosition{};
		Vector2D<i32> lastMouseWheel{};
	};

	inline InputSubsystem::InputSubsystem() noexcept
		: AppSubsystem(0)
	{
	}

	inline bool InputSubsystem::IsInputEnabled() const noexcept
	{
		return isInputEnabled;
	}

	inline const Display* InputSubsystem::GetActiveDisplay() const noexcept
	{
		return activeDisplay;
	}

	inline const InputProvider* InputSubsystem::GetProvider() const noexcept
	{
		return activeDisplay ? &provider : nullptr;
	}
}

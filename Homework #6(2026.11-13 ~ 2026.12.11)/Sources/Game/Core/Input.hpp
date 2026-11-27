#pragma once

#include "Framework/Platform.hpp"

namespace Input
{
	void Initialize(TUK::InputSubsystem* newSubsystem) noexcept;
	void Release() noexcept;
	void EnableCursorBlock(bool enabled) noexcept;
	void SetCursorBoundary(const D3D12_RECT& boundary) noexcept;
	void UpdateCursorClip() noexcept;
	void SetCursorVisible(bool visible) noexcept;

	[[nodiscard]] TUK::InputAction* AddAction(std::string_view name);
	void RemoveAction(std::string_view name) noexcept;

	[[nodiscard]] TUK::InputAction* GetAction(std::string_view name) noexcept;

	[[nodiscard]] bool IsKeyPressed(TUK::KeyCode keyCode) noexcept;
	[[nodiscard]] bool IsKeyHeld(TUK::KeyCode keyCode) noexcept;
	[[nodiscard]] bool IsKeyReleased(TUK::KeyCode keyCode) noexcept;

	[[nodiscard]] bool IsMouseButtonPressed(TUK::ButtonCode button) noexcept;
	[[nodiscard]] bool IsMouseButtonHeld(TUK::ButtonCode button) noexcept;
	[[nodiscard]] bool IsMouseButtonReleased(TUK::ButtonCode button) noexcept;

	[[nodiscard]] TUK::f32 GetHorizontal(TUK::KeyCode left, TUK::KeyCode right) noexcept;
	[[nodiscard]] TUK::f32 GetVertical(TUK::KeyCode up, TUK::KeyCode down) noexcept;

	[[nodiscard]] TUK::Vector2D<TUK::i32> GetMousePosition() noexcept;
	[[nodiscard]] TUK::Vector2D<TUK::i32> GetMousePositionDelta() noexcept;
}

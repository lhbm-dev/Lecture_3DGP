#pragma once

#include "../Core/Common.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "Display.hpp"
#include "DisplayOptions.hpp"

namespace TUK
{
	LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	/**
	 * @class DisplaySubsystem
	 * @brief Win32 창 클래스 등록, 창 생성 및 정리를 담당합니다.
	 */
	class DisplaySubsystem : public EngineSubsystem
	{
	public:
		DisplaySubsystem() noexcept;

		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnPreTick([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnTick([[maybe_unused]] SystemContext& systemContext) override;
		SystemStatus OnPostTick([[maybe_unused]] SystemContext& systemContext) override;
		void         OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

		[[nodiscard]] std::expected<Display*, std::string> CreateDisplay(
			SystemContext&        systemContext,
			const DisplayOptions& options) noexcept;
		void DestroyDisplay(Display* display) noexcept;

		[[nodiscard]] auto GetDisplays() noexcept;
		[[nodiscard]] auto GetDisplays() const noexcept;

		[[nodiscard]] usize GetDisplayCount() const noexcept;

		[[nodiscard]] Display*       GetDisplay(usize index) noexcept;
		[[nodiscard]] const Display* GetDisplay(usize index) const noexcept;

		[[nodiscard]] Display*       FindDisplayByHWND(HWND hWnd) noexcept;
		[[nodiscard]] const Display* FindDisplayByHWND(HWND hWnd) const noexcept;

		/**
		 * @brief 창 클래스 내부가 관리하는 ID로 디스플레이를 조회합니다.
		 * @param[in] id 조회할 디스플레이 식별자
		 * @return 관리 중인 디스플레이의 비소유 포인터
		 * @retval nullptr 일치하는 디스플레이가 없는 경우
		 */
		[[nodiscard]] Display*       FindDisplayByID(Display::ID id) noexcept;
		[[nodiscard]] const Display* FindDisplayByID(Display::ID id) const noexcept;

		[[nodiscard]] bool IsDisplayValid(const Display* display) const noexcept;
		[[nodiscard]] bool IsDisplayValid(HWND hWnd) const noexcept;
		[[nodiscard]] bool IsDisplayValid(Display::ID id) const noexcept;

	private:
		static constexpr usize WNDCLASS_NAME_LENGTH = 256;

		HINSTANCE instance;

		TCHAR wndClassName[WNDCLASS_NAME_LENGTH];
		ATOM  wndClass;

		std::vector<std::unique_ptr<Display>> displays;
	};

	inline DisplaySubsystem::DisplaySubsystem() noexcept
		: EngineSubsystem(10)
		, instance(GetModuleHandle(nullptr))
		, wndClassName{}
		, wndClass{}
	{
	}

	inline auto DisplaySubsystem::GetDisplays() noexcept
	{
		return displays | std::views::transform(
							  [](const std::unique_ptr<Display>& displayPtr) -> Display*
		{
			return displayPtr.get();
		});
	}

	inline auto DisplaySubsystem::GetDisplays() const noexcept
	{
		return displays | std::views::transform(
							  [](const std::unique_ptr<Display>& displayPtr) -> const Display*
		{
			return displayPtr.get();
		});
	}
}

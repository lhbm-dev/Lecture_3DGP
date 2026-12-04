#pragma once

#include "BaseTransition.hpp"

/**
 * @class Transition
 * @brief 경과 시간으로 화면 전환 진행률을 계산하고 구간별 이벤트를 보냅니다.
 */
class Transition : public BaseTransition
{
public:
	using BaseTransition::BaseTransition;

	void OnPlayingUpdate(TUK::SystemContext& systemContext) override;
	void Reset() noexcept override;

	void Open() override;
	void OpenComplete() override;
	void Close() override;
	void CloseComplete() override;

	void Play() override;
	void Pause() override;
	void Stop() override;

	void SetProgress(TUK::f32 value) noexcept override;

	[[nodiscard]] TUK::f32 GetOpenDuration() const noexcept;
	void                   SetOpenDuration(TUK::f32 duration) noexcept;

	[[nodiscard]] TUK::f32 GetCloseDuration() const noexcept;
	void                   SetCloseDuration(TUK::f32 duration) noexcept;

	void SetDuration(TUK::f32 duration) noexcept;

	[[nodiscard]] TUK::Delegate<>&         OnOpenBegin() noexcept;
	[[nodiscard]] TUK::Delegate<>&         OnOpenComplete() noexcept;
	[[nodiscard]] TUK::Delegate<>&         OnCloseBegin() noexcept;
	[[nodiscard]] TUK::Delegate<>&         OnCloseComplete() noexcept;
	[[nodiscard]] TUK::Delegate<>&         OnPlay() noexcept;
	[[nodiscard]] TUK::Delegate<>&         OnPause() noexcept;
	[[nodiscard]] TUK::Delegate<>&         OnStop() noexcept;
	[[nodiscard]] TUK::Delegate<TUK::f32>& OnProgressChanged() noexcept;

private:
	static constexpr TUK::f32 MAX_DELTA_TIME = 1.0f / 30.0f;

	TUK::f32 openDuration = 0.35f;
	TUK::f32 closeDuration = 0.35f;

	TUK::Delegate<>         onOpenBegin;
	TUK::Delegate<>         onOpenComplete;
	TUK::Delegate<>         onCloseBegin;
	TUK::Delegate<>         onCloseComplete;
	TUK::Delegate<>         onPlay;
	TUK::Delegate<>         onPause;
	TUK::Delegate<>         onStop;
	TUK::Delegate<TUK::f32> onProgressChanged;
};

inline TUK::f32 Transition::GetOpenDuration() const noexcept
{
	return openDuration;
}

inline void Transition::SetOpenDuration(TUK::f32 duration) noexcept
{
	if (std::isfinite(duration) && duration >= 0.0f)
	{
		openDuration = duration;
	}
}

inline TUK::f32 Transition::GetCloseDuration() const noexcept
{
	return closeDuration;
}

inline void Transition::SetCloseDuration(TUK::f32 duration) noexcept
{
	if (std::isfinite(duration) && duration >= 0.0f)
	{
		closeDuration = duration;
	}
}

inline void Transition::SetDuration(TUK::f32 duration) noexcept
{
	SetOpenDuration(duration);
	SetCloseDuration(duration);
}

inline TUK::Delegate<>& Transition::OnOpenBegin() noexcept
{
	return onOpenBegin;
}

inline TUK::Delegate<>& Transition::OnOpenComplete() noexcept
{
	return onOpenComplete;
}

inline TUK::Delegate<>& Transition::OnCloseBegin() noexcept
{
	return onCloseBegin;
}

inline TUK::Delegate<>& Transition::OnCloseComplete() noexcept
{
	return onCloseComplete;
}

inline TUK::Delegate<>& Transition::OnPlay() noexcept
{
	return onPlay;
}

inline TUK::Delegate<>& Transition::OnPause() noexcept
{
	return onPause;
}

inline TUK::Delegate<>& Transition::OnStop() noexcept
{
	return onStop;
}

inline TUK::Delegate<TUK::f32>& Transition::OnProgressChanged() noexcept
{
	return onProgressChanged;
}

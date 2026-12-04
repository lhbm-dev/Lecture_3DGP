/**
 * @file
 * @brief 시간을 기준으로 전환 진행률을 갱신하고 완료 이벤트를 전달합니다.
 */

#include "Precompiled.hpp"

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "Transition.hpp"

using namespace TUK;

void Transition::OnPlayingUpdate(SystemContext& systemContext)
{
	BaseTransition::OnPlayingUpdate(systemContext);

	const f32 rawDeltaTime = systemContext.GetEngineSubsystem<TimeSubsystem>()->GetUnscaledDeltaTime();
	if (!std::isfinite(rawDeltaTime) || rawDeltaTime < 0.0f)
	{
		return;
	}

	const f32 deltaTime = std::min(rawDeltaTime, MAX_DELTA_TIME);
	switch (GetState())
	{
		case TransitionState::OPEN:
		{
			if (openDuration <= 0.0f)
			{
				OpenComplete();
				break;
			}

			SetProgress(GetProgress() + (deltaTime / openDuration));
			if (GetProgress() >= 1.0f)
			{
				OpenComplete();
			}
			break;
		}
		case TransitionState::CLOSE:
		{
			if (closeDuration <= 0.0f)
			{
				CloseComplete();
				break;
			}

			SetProgress(GetProgress() - (deltaTime / closeDuration));
			if (GetProgress() <= 0.0f)
			{
				CloseComplete();
			}
			break;
		}
		default:
		{
			break;
		}
	}
}

void Transition::Reset() noexcept
{
	BaseTransition::Reset();
}

void Transition::Open()
{
	if (GetState() != TransitionState::CLOSE)
	{
		SetProgress(0.0f);
	}

	BaseTransition::Open();
	onOpenBegin.Broadcast();
}

void Transition::OpenComplete()
{
	if (GetState() == TransitionState::OPEN_COMPLETE)
	{
		return;
	}

	SetProgress(1.0f);
	onOpenComplete.Broadcast();
	BaseTransition::OpenComplete();
}

void Transition::Close()
{
	if (GetState() == TransitionState::IDLE)
	{
		return;
	}

	if (GetState() != TransitionState::OPEN)
	{
		SetProgress(1.0f);
	}

	BaseTransition::Close();
	onCloseBegin.Broadcast();
}

void Transition::CloseComplete()
{
	if (GetState() == TransitionState::CLOSE_COMPLETE)
	{
		return;
	}

	BaseTransition::CloseComplete();
	onCloseComplete.Broadcast();
}

void Transition::Play()
{
	if (IsPlaying())
	{
		return;
	}

	BaseTransition::Play();
	onPlay.Broadcast();
}

void Transition::Pause()
{
	if (!IsPlaying())
	{
		return;
	}

	BaseTransition::Pause();
	onPause.Broadcast();
}

void Transition::Stop()
{
	if (GetState() == TransitionState::IDLE)
	{
		return;
	}

	BaseTransition::Stop();
	onStop.Broadcast();
}

void Transition::SetProgress(f32 value) noexcept
{
	const f32 previous = GetProgress();
	BaseTransition::SetProgress(value);
	if (GetProgress() != previous)
	{
		onProgressChanged.Broadcast(GetProgress());
	}
}

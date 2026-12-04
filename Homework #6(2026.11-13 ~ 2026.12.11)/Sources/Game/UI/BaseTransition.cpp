/**
 * @file
 * @brief 전환을 열고 닫는 동안의 재생 상태와 진행률 변경을 구현합니다.
 */

#include "Precompiled.hpp"
#include "BaseTransition.hpp"

using namespace TUK;

void BaseTransition::OnAwake([[maybe_unused]] SystemContext& systemContext)
{
	Reset();
}

void BaseTransition::OnUpdate(SystemContext& systemContext)
{
	if (isPlaying)
	{
		OnPlayingUpdate(systemContext);
	}
}

void BaseTransition::OnPlayingUpdate([[maybe_unused]] SystemContext& systemContext)
{
}

void BaseTransition::Reset() noexcept
{
	isPlaying = false;
	state = TransitionState::IDLE;
	progress = 0.0f;
}

void BaseTransition::Open()
{
	if (Entity* owner = GetOwner())
	{
		owner->SetEnabled(true);
	}

	state = TransitionState::OPEN;
	Play();
}

void BaseTransition::OpenComplete()
{
	if (state == TransitionState::OPEN_COMPLETE)
	{
		return;
	}

	SetProgress(1.0f);
	if (closeAfterOpen)
	{
		Close();
	}
	else
	{
		Pause();
		state = TransitionState::OPEN_COMPLETE;
	}
}

void BaseTransition::Close()
{
	if (state == TransitionState::IDLE)
	{
		return;
	}

	state = TransitionState::CLOSE;
	Play();
}

void BaseTransition::CloseComplete()
{
	if (state == TransitionState::CLOSE_COMPLETE)
	{
		return;
	}

	SetProgress(0.0f);
	Pause();
	state = TransitionState::CLOSE_COMPLETE;
}

void BaseTransition::Play()
{
	if (isPlaying)
	{
		return;
	}

	isPlaying = true;
	if (state == TransitionState::IDLE || state == TransitionState::CLOSE_COMPLETE)
	{
		Open();
	}
	else if (state == TransitionState::OPEN_COMPLETE)
	{
		Close();
	}
}

void BaseTransition::Pause()
{
	if (!isPlaying)
	{
		return;
	}

	isPlaying = false;
}

void BaseTransition::Stop()
{
	if (state == TransitionState::IDLE)
	{
		return;
	}

	Pause();
	state = TransitionState::IDLE;
	SetProgress(0.0f);
}

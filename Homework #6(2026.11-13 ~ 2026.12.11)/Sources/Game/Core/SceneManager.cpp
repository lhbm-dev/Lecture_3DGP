#include "Precompiled.hpp"
#include "SceneManager.hpp"

using namespace TUK;

SceneTransition* SceneManager::GetTransition(Scene* scene)
{
	if (!scene)
	{
		return nullptr;
	}

	if (GameObject* transitionObject = scene->FindGameObjectByName("Scene Transition"))
	{
		if (SceneTransition* transition = transitionObject->GetComponent<SceneTransition>())
		{
			return transition;
		}
	}

	GameObject* transitionObject = scene->Instantiate();
	transitionObject->SetName("Scene Transition");
	transitionObject->SetDontDestroyOnLoad(true);

	return transitionObject->AddComponent<SceneTransition>();
}

void SceneManager::Initialize(SceneSubsystem* subsystem) noexcept
{
	ASSERT_FMT(subsystem, "월드 서브시스템이 nullptr입니다.");

	sceneSubsystem = subsystem;
	if (Scene* currentScene = sceneSubsystem->GetCurrentScene(); currentScene && currentScene->IsEntered())
	{
		[[maybe_unused]] SceneTransition* created = GetTransition(currentScene);
	}
	else
	{
		enterSceneListenerId = sceneSubsystem->OnEnterScene().AddListener([this](Scene* enteredScene)
		{
			[[maybe_unused]] SceneTransition* created = GetTransition(enteredScene);
		});
	}
}

void SceneManager::Release() noexcept
{
	if (sceneSubsystem && enterSceneListenerId != 0)
	{
		sceneSubsystem->OnEnterScene().RemoveListener(enterSceneListenerId);
		enterSceneListenerId = 0;
	}

	scenesByName.clear();
	sceneSubsystem = nullptr;
}

Scene* SceneManager::AddScene(std::string_view name, std::unique_ptr<Scene> scene)
{
	if (!sceneSubsystem)
	{
		return nullptr;
	}

	Scene* addedScene = sceneSubsystem->AddScene(std::move(scene));
	if (addedScene && !name.empty())
	{
		scenesByName.insert_or_assign(std::string(name), addedScene);
	}

	return addedScene;
}

Scene* SceneManager::FindSceneByName(std::string_view name) noexcept
{
	const auto result = scenesByName.find(std::string(name));
	return result != scenesByName.end() ? result->second : nullptr;
}


bool SceneManager::LoadScene(Scene* targetScene, f32 duration)
{
	if (!sceneSubsystem)
	{
		return false;
	}

	if (duration <= 0.0f)
	{
		return sceneSubsystem->RequestSceneChange(targetScene);
	}

	SceneTransition* transition = GetTransition(sceneSubsystem->GetCurrentScene());
	return transition && transition->Go(targetScene, duration);
}

bool SceneManager::LoadScene(std::string_view name, f32 duration)
{
	Scene* targetScene = FindSceneByName(name);
	if (!targetScene)
	{
		LOG_ERROR("등록되지 않은 씬입니다: {}", name);
		return false;
	}

	return LoadScene(targetScene, duration);
}

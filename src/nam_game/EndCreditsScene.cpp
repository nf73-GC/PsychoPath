#include "pch.h"
#include "EndCreditsScene.h"

void EndCreditsScene::Init()
{
	m_animTimer.Init(10.f);
}

void EndCreditsScene::Start()
{
	m_animTimer.ResetProgress();

	StartGameObjects();
	SetActiveAllGameObjects(true);


}

void EndCreditsScene::Update()
{
	if (m_animTimer.IsTargetReached())
	{
		m_animTimer.ResetProgress();

		SCENE_MANAGER.SetActiveScene((int)TagScene::_EndCreditsScene, false);
		SCENE_MANAGER.SetActiveScene((int)TagScene::_MainMenu, true);
	}
	else
	{
		float dt = CHRONO.GetRealDeltaTime();

		m_animTimer.Update(dt);
		HandleAnimation(dt);
	}
}

void EndCreditsScene::End()
{

}

void EndCreditsScene::HandleAnimation(float dt)
{
}
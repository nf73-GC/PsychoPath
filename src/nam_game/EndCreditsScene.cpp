#include "pch.h"
#include "EndCreditsScene.h"

#include "UIObject.h"

void EndCreditsScene::Init()
{
	XMFLOAT2 winCenter = WINDOW->GetCenter(true);
	LoadAssets();

	m_animTimer.Init(10.f);

	UIObject* p_title = CreateGameObject<UIObject>();
	{
		p_title->CreateText({ winCenter.x, winCenter.y * 0.9f }, "Psycho Paths", 4.f, { 0.5f, 0, 0, 0.75f }, (int)TagTexture::_FontSpooky, "Spooky");
		p_title->mp_text->SetDrawLayer(0);
	}

	UIObject* p_label = CreateGameObject<UIObject>();
	{
		p_label->CreateText({ winCenter.x, winCenter.y * 1.15f }, "Fin de la Demo", 2.f, { 1, 1, 1, 0.75f });
		p_label->mp_text->SetDrawLayer(0);
	}

	UIObject* p_credits = CreateGameObject<UIObject>();
	{
		p_credits->CreateText({ winCenter.x, winCenter.y * 1.6f }, "Developpeurs :\n\n" "   BLuSQuirel\n" "         nf73\n" "         Ted\n\n", 1, {1, 1, 0, 0.75f});
		p_credits->mp_text->SetDrawLayer(0);
	}
}

void EndCreditsScene::Start()
{
	m_animTimer.ResetProgress();

	StartGameObjects();
	SetActiveAllGameObjects(true);

	AudioManager::PlayMusic("EndMusic", 1, true, false);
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

void EndCreditsScene::LoadAssets()
{
	AudioManager::LoadMusic("EndMusic", "../../res/Musics/endmusic.mp3", 0.75f);
}
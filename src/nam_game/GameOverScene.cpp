#include "pch.h"
#include "GameOverScene.h"

#include "Button.h"

void GameOverScene::Init()
{
	LoadAssets();

	m_textsKeyframes.push_back({ 0.f, " " });
	m_textsKeyframes.push_back({ 3.f, "Tu ne peux pas abandonner." });
	m_textsKeyframes.push_back({ 6.f, "Nous avons besoin de toi." });
	m_textsKeyframes.push_back({ 9.f, "C'est pour cela que..." });

	m_animFadingTimer.Init(2.f);

	XMFLOAT2 middle = APP->GetWindow().GetCenter(true);

	mp_bgFading = CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		Sprite* p_sprite = spriteComp.CreateSpriteInstance();
		p_sprite->SetToDynamic(4, 6);
		p_sprite->BuildRect({ middle.x * 2.f, middle.y * 2.f }, { 1, 1, 1 , 1 });
		p_sprite->SetDrawLayer(0);

		mp_bgFading->AddComponent(spriteComp);
		mp_bgFading->mp_transform->SetWorldPosition({ middle.x, middle.y, 0 });
	}

	mp_textGO = CreateGameObject<GameObject>();
	{
		TextRendererComponent textComp;
		Text* p_text = textComp.CreateTextInstance();
		p_text->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		p_text->SetDatas({ 2.f, 2.f }, { 1, 1, 1, 1 }, (int)TagTexture::_FontSen, "Sen");
		p_text->SetText(" ");
		p_text->SetDrawLayer(1);

		mp_textGO->AddComponent(textComp);

		XMFLOAT2 offsetsText = p_text->GetOffsetsToCenter();
		middle.x -= offsetsText.x;
		middle.y -= offsetsText.y;

		mp_textGO->mp_transform->SetWorldPosition({ middle.x, middle.y, 0 });
	}
}

void GameOverScene::Start()
{
	StartGameObjects();
	SetActiveAllGameObjects(true);

	m_animTextTimer.Init(10.f);

	m_animationBegin = true;
	m_animTextTimer.ResetProgress();
	m_animFadingTimer.ResetProgress();

	mp_bgFading->GetComponent<SpriteRendererComponent>().mp_sprite->SetColor({ 1, 1, 1, 0 });

	AudioManager::PlayMusic("Calm2", 1.f, true, false);
}

void GameOverScene::Update()
{
	//Input to skip the animation after seeing it the first time
	if (m_firstTimeSeen == false)
	{
		GamePad* p_0 = Input::GetGamePad(0);

		if (Input::IsKeyDown(VK_LBUTTON) || p_0->IsButtonDown(KeyButton::B))
		{
			m_animTextTimer.SetTargetTime(0.f);
		}
	}

	float dt = CHRONO.GetScaledDeltaTime();

	//Animation after Texts Display
	if (m_animationBegin == false)
	{
		if (m_animFadingTimer.IsTargetReached())
		{
			SCENE_MANAGER.SetActiveScene((int)TagScene::_GameOver, false);
			SCENE_MANAGER.SetActiveScene((int)TagScene::_Main, true);
			return;
		}

		m_animFadingTimer.Update(dt);
		float ratio = m_animFadingTimer.GetProgress() / m_animFadingTimer.GetTargetTime();

		mp_bgFading->GetComponent<SpriteRendererComponent>().mp_sprite->SetColor({ 1, 1, 1, ratio });
		return;
	}

	//When no more Texts to display
	if (m_animTextTimer.IsTargetReached())
	{
		m_firstTimeSeen = false;
		m_animationBegin = false;
		AudioManager::StopCurrentMusic();
		AudioManager::PlaySound("Revive", 1.f);
		return;
	}

	HandleTextDisplay();
	m_animTextTimer.Update(dt);
}

void GameOverScene::End()
{
}

void GameOverScene::LoadAssets()
{
	APP->LoadTexture(L"protoBG.dds", (int)TagTexture::_MenuBackground, true);

	AudioManager::LoadMusic("Calm2", "../../res/Musics/calm2.mp3", 0.75f);
	AudioManager::LoadSound("Revive", "../../res/Sfx/revive.wav", 1.5f);
}

void GameOverScene::HandleTextDisplay()
{
	Text* p_text = mp_textGO->GetComponent<TextRendererComponent>().mp_text;
	float progress = m_animTextTimer.GetProgress();

	for (auto& pair : m_textsKeyframes)
	{
		if (progress >= pair.first)
		{
			p_text->SetText(pair.second);
		}
	}

	XMFLOAT2 pos = APP->GetWindow().GetCenter(false);

	float shakeIntensity = 2.f;
	XMFLOAT2 randomShake = { Rng::Float(-1.f, 1.f) * shakeIntensity, Rng::Float(-1.f, 1.f) * shakeIntensity };

	XMFLOAT2 offsetsText = p_text->GetOffsetsToCenter();
	pos.x -= offsetsText.x + randomShake.x;
	pos.y -= offsetsText.y + randomShake.y;

	mp_textGO->mp_transform->SetWorldPosition({ pos.x, pos.y, 0 });
}

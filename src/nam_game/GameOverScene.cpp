#include "pch.h"
#include "GameOverScene.h"

#include "Button.h"

void GameOverScene::Init()
{
	LoadTextures();

	m_animTextTimer.Init(7.f);
	m_textsKeyframes.push_back({ 0.f, "You can't lose little sheet :3" });
	m_textsKeyframes.push_back({ 2.5f, "So try again or skill issue >w<" });
	m_textsKeyframes.push_back({ 5.f, "GO GO GO !!!" });

	m_animFadingTimer.Init(2.f);

	XMFLOAT2 middle = { APP->GetWindow().m_startWidth * 0.5f, APP->GetWindow().m_startHeight * 0.5f };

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
		mp_textGO->mp_transform->SetWorldPosition({middle.x, middle.y, 0});
	}
}

void GameOverScene::Start()
{
	StartGameObjects();
	SetActiveAllGameObjects(true);

	m_animationBegin = true;
	m_animTextTimer.ResetProgress();
	m_animFadingTimer.ResetProgress();

	mp_bgFading->GetComponent<SpriteRendererComponent>().mp_sprite->SetColor({ 1, 1, 1, 0 });
}

void GameOverScene::Update()
{
	float dt = CHRONO.GetScaledDeltaTime();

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

	if (m_animTextTimer.IsTargetReached())
	{
		m_animationBegin = false;
		return;
	}

	Text* p_text = mp_textGO->GetComponent<TextRendererComponent>().mp_text;
	float progress = m_animTextTimer.GetProgress();

	for (auto& pair : m_textsKeyframes)
	{
		if (progress >= pair.first)
		{
			p_text->SetText(pair.second);
		}
	}

	m_animTextTimer.Update(dt);

	XMFLOAT2 pos = { APP->GetWindow().m_clientWidth * 0.5f, APP->GetWindow().m_clientHeight * 0.5f };
	XMFLOAT2 offsetsText = p_text->GetOffsetsToCenter();
	pos.x -= offsetsText.x;
	pos.y -= offsetsText.y;

	mp_textGO->mp_transform->SetWorldPosition({ pos.x, pos.y, 0 });
}

void GameOverScene::End()
{
}

void GameOverScene::LoadTextures()
{
	APP->LoadTexture(L"protoBG.dds", (int)TagTexture::_MenuBackground, true);
}
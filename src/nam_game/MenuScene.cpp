#include "pch.h"
#include "MenuScene.h"

#include "Button.h"

void MenuScene::Init()
{
	LoadTextures();

	XMFLOAT2 pos = { APP->GetWindow().m_startWidth * 0.5f, APP->GetWindow().m_startHeight * 0.5f };
	XMFLOAT2 txtScale = { 1.5f, 1.5f };

	float alphaButton = 0.15f;
	float alphaTxt = 0.75f;

	XMFLOAT4 color = { 0.7f, 0.8f, 1.f, alphaButton };
	Button* play = CreateGameObject<Button>();
	{
		play->SetProperties({ pos.x, pos.y * 1.f }, { 200, 100 }, color, -1, -1,
			[&]() { SCENE_MANAGER.SetActiveScene((int)TagScene::_MainMenu, false);
					SCENE_MANAGER.SetActiveScene((int)TagScene::_Main, true); });

		play->AddText("Jouer", txtScale, { 1, 1, 1, alphaTxt });
	}

	Button* settings = CreateGameObject<Button>();
	{
		settings->SetProperties({ pos.x, pos.y * 1.375f }, { 200, 100 }, color, -1, -1, [&]() {Print("Check la team :3"); });
		settings->AddText("Options", txtScale, { 1, 1, 1, alphaTxt });
	}

	Button* exit = CreateGameObject<Button>();
	{
		exit->SetProperties({ pos.x, pos.y * 1.75f }, { 200, 100 }, color, -1, -1, [&]() {Print("Bye la team :3"); });
		exit->AddText("Quitter", txtScale, { 1, 1, 1, alphaTxt });
	}

	GameObject* p_bg = CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		Sprite* p_sprite = spriteComp.CreateSpriteInstance();
		p_sprite->BuildRect({ pos.x * 2.f, pos.y * 2.f }, { 0.8f, 0.9f, 1.f, 0.5f });
		p_sprite->SetTexture((int)TagTexture::_MenuBackground);
		p_sprite->SetDrawLayer(2);
		p_bg->AddComponent(spriteComp);

		p_bg->mp_transform->SetWorldPosition({ pos.x, pos.y, 0.f });
	}
}

void MenuScene::Start()
{
	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void MenuScene::Update()
{
}

void MenuScene::End()
{
}

void MenuScene::LoadTextures()
{
	APP->LoadTexture(L"protoBG.dds", (int)TagTexture::_MenuBackground, true);
}

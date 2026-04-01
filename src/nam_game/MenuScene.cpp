#include "pch.h"
#include "MenuScene.h"

#include "Button.h"

void MenuScene::Init()
{
	LoadAssets();

	XMFLOAT2 middle = APP->GetWindow().GetCenter(true);
	XMFLOAT2 txtScale = { 1.5f, 1.5f };

	float alphaButton = 0.15f;
	float alphaTxt = 0.75f;

	XMFLOAT4 color = { 0.7f, 0.8f, 1.f, alphaButton };
	Button* play = CreateGameObject<Button>();
	{
		play->SetProperties({ middle.x, middle.y * 1.f }, { 200, 100 }, color, -1, -1,
			[&]() { SCENE_MANAGER.SetActiveScene((int)TagScene::_MainMenu, false);
					SCENE_MANAGER.SetActiveScene((int)TagScene::_Main, true); });

		play->AddText("Jouer", txtScale, { 1, 1, 1, alphaTxt });
	}

	Button* settings = CreateGameObject<Button>();
	{
		settings->SetProperties({ middle.x, middle.y * 1.375f }, { 200, 100 }, color, -1, -1, [&]() {Print("Check la team :3"); });
		settings->AddText("Options", txtScale, { 1, 1, 1, alphaTxt });
	}

	Button* exit = CreateGameObject<Button>();
	{
		exit->SetProperties({ middle.x, middle.y * 1.75f }, { 200, 100 }, color, -1, -1, [&]() {Print("Bye la team :3"); });
		exit->AddText("Quitter", txtScale, { 1, 1, 1, alphaTxt });
	}

	mp_bg = CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		Sprite* p_sprite = spriteComp.CreateSpriteInstance();
		p_sprite->BuildRect({ middle.x * 2.f, middle.y * 2.f }, { 0, 0, 0, 1 });
		p_sprite->SetTexture((int)TagTexture::_MenuBackground);
		p_sprite->SetDrawLayer(2);
		p_sprite->SetToDynamic(4, 6);
		mp_bg->AddComponent(spriteComp);

		mp_bg->mp_transform->SetWorldPosition({ middle.x, middle.y, 0.f });
	}

	mp_textTitle = CreateGameObject<GameObject>();
	{
		TextRendererComponent textComp;
		Text* p_text = textComp.CreateTextInstance();
		p_text->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		p_text->SetDatas({ 4.f, 4.f }, { 0.4f, 0, 0, 0.5f }, (int)TagTexture::_FontSpooky, "Spooky");
		p_text->SetText("Psycho Paths");
		p_text->SetDrawLayer(0);
		mp_textTitle->AddComponent(textComp);
		mp_textTitle->mp_transform->SetWorldPosition({ 0, 0, 0 });
	}
}

void MenuScene::Start()
{
	StartGameObjects();
	SetActiveAllGameObjects(true);

	AudioManager::PlayMusic("MainMenu", 1.f, true, false);
}

void MenuScene::Update()
{
	float total = CHRONO.GetRealTotalTime();

	float intensity = 0.25f;
	float factor = 1 + cos(total) * intensity;

	mp_bg->GetComponent<SpriteRendererComponent>().mp_sprite->SetColor({ 0.8f * factor, 0.9f * factor, 1.f * factor, 0.5f });

	Text* p_text = mp_textTitle->GetComponent<TextRendererComponent>().mp_text;

	XMFLOAT2 pos = APP->GetWindow().GetCenter(false);

	XMFLOAT2 offsetsText = p_text->GetOffsetsToCenter();
	pos.x -= offsetsText.x;
	pos.y -= offsetsText.y;

	mp_textTitle->mp_transform->SetWorldPosition({ pos.x, pos.y * 0.35f, 0 });
}

void MenuScene::End()
{
}

void MenuScene::LoadAssets()
{
	APP->LoadTexture(L"protoBG.dds", (int)TagTexture::_MenuBackground, true);

	AudioManager::LoadMusic("MainMenu", "../../res/Musics/mainmenu.wav", 0.3f);

	AudioManager::LoadSound("ButtonHover", "../../res/Sfx/hover.wav", 0.6f);
	AudioManager::LoadSound("ButtonRelease", "../../res/Sfx/release.wav", 0.6f);
}

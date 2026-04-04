#include "pch.h"
#include "OptionsScene.h"

#include "UIObject.h"
#include "Button.h"

#include "GameKeybinds.h"

void MiniScene::SetActive(bool state)
{
	for (GameObject* p_go : m_objects)
	{
		p_go->SetActive(state);
	}
}

void OptionsScene::Init()
{
	LoadAssets();

	m_scenes[_General] = MiniScene();
	InitGeneralMiniScene(m_scenes[_General]);

	m_scenes[_ForKeyboard] = MiniScene();
	InitKeyboardMiniScene(m_scenes[_ForKeyboard]);

	m_scenes[_ForController] = MiniScene();
	InitControllerMiniScene(m_scenes[_ForController]);

	InitGlobalScene();
}

void OptionsScene::Start()
{
	m_firstUpdate = true;
	StartGameObjects();
}

void OptionsScene::Update()
{
	ActivateMiniScene(m_currentConfig);

	float speed = 0.f;

	speed = Input::GetScrollDelta() * CHRONO.GetRealDeltaTime() * 250.f;

	if (speed == 0.f)
		return;

	for (auto& [name, miniscene] : m_scenes)
	{
		for (GameObject* p_go : miniscene.m_objects)
		{
			p_go->TranslateUiPosition({ 0, speed });
		}
	}	
}

void OptionsScene::End()
{

}

void OptionsScene::ActivateMiniScene(int type)
{
	if (m_firstUpdate == false)
	{
		if (m_currentConfig == type)
			return;
	}
	else
		m_firstUpdate = false;

	m_currentConfig = type;
	for (auto& [key, miniscene] : m_scenes)
	{
		if(key == type)
			miniscene.SetActive(true);
		else
			miniscene.SetActive(false);
	}
}

void OptionsScene::LoadAssets()
{

}

void OptionsScene::InitKeyboardMiniScene(MiniScene& s)
{
	float alphaButton = 0.15f;
	float alphaTxt = 0.75f;
	XMFLOAT2 winSize = WINDOW->GetSize(true);
	XMFLOAT2 winCenter = WINDOW->GetCenter(true);

	XMFLOAT2 buttonSize = { 100, 50 };
	XMFLOAT2 txtScale = { 1, 1 };
	XMFLOAT4 color = { 0.7f, 0.8f, 1.f, alphaButton };

	int offsetY = 0.f;

	for (BindData& data : GameKeybinds::GetAllBindsData())
	{
		UIObject* p_text = CreateGameObject<UIObject>();
		p_text->CreateText({ winCenter.x * 0.75f, 125.f + offsetY }, data.name, 1.f, {1, 1, 1, alphaTxt});
		s.m_objects.push_back(p_text);

		Button* p_key = CreateGameObject<Button>();
		p_key->SetProperties({ winCenter.x * 1.25f, 125.f + offsetY }, buttonSize, color, -1, -1,
			[this, p_key, data]()
			{
				int currentKey = Input::GetCurrentKey();

				if (currentKey == -1)
					return;

				Print(currentKey);

				GameKeybinds::m_keybinds[data.name].first = currentKey;

				if (GameObject* p_textGo = p_key->mp_textGO)
					p_key->ChangeText(Utils::GetASCIIstring(currentKey));
			});

		p_key->AddText(Utils::GetASCIIstring(data.keyboardKey), txtScale, { 1, 1, 1, alphaTxt });
		s.m_objects.push_back(p_key);

		offsetY += 60.f;
	}
}

void OptionsScene::InitControllerMiniScene(MiniScene& s)
{
	float alphaButton = 0.15f;
	float alphaTxt = 0.75f;
	XMFLOAT2 winSize = WINDOW->GetSize(true);
	XMFLOAT2 winCenter = WINDOW->GetCenter(true);

	XMFLOAT2 buttonSize = { 100, 50 };
	XMFLOAT2 txtScale = { 1, 1 };
	XMFLOAT4 color = { 0.7f, 0.8f, 1.f, alphaButton };

	int offsetY = 0.f;

	for (BindData& data : GameKeybinds::GetAllBindsData())
	{
		if (data.name == KeyAction::_MoveLeft || data.name == KeyAction::_MoveRight || data.name == KeyAction::_MoveUp || data.name == KeyAction::_MoveDown)
			continue;

		UIObject* p_text = CreateGameObject<UIObject>();
		p_text->CreateText({ winCenter.x * 0.75f, 125.f + offsetY }, data.name, 1.f, { 1, 1, 1, alphaTxt });
		s.m_objects.push_back(p_text);

		Button* p_key = CreateGameObject<Button>();
		p_key->SetProperties({ winCenter.x * 1.25f, 125.f + offsetY }, buttonSize, color, -1, -1,
			[this, p_key, data]()
			{
				int currentButton = Input::GetGamePad(0)->GetCurrentButton();

				if (currentButton == -1)
					return;

				GameKeybinds::m_keybinds[data.name].second = currentButton;

				if (GameObject* p_textGo = p_key->mp_textGO)
					p_key->ChangeText(GamePad::GetButtonName(currentButton));
			});

		p_key->AddText(GamePad::GetButtonName(data.controllerKey), txtScale, { 1, 1, 1, alphaTxt });
		s.m_objects.push_back(p_key);

		offsetY += 60.f;
	}
}

void OptionsScene::InitGeneralMiniScene(MiniScene& s)
{
}

void OptionsScene::InitGlobalScene()
{
	float alphaButton = 0.15f;
	float alphaTxt = 0.75f;
	XMFLOAT2 winSize = WINDOW->GetSize(true);
	XMFLOAT2 winCenter = WINDOW->GetCenter(true);
	XMFLOAT2 txtScale = { 1, 1 };
	XMFLOAT4 color = { 0.7f, 0.8f, 1.f, alphaButton };

	InitUpperGlobalButtons(alphaButton, alphaTxt, txtScale, winSize, winCenter, color);
	InitBottomGlobalButtons(alphaButton, alphaTxt, txtScale, winSize, winCenter, color);

	UIObject* p_bg = CreateGameObject<UIObject>();
	{
		p_bg->CreateSprite(winCenter, winSize, { 0.8f, 0.9f, 1.f, 0.5f }, (int)TagTexture::_MenuBackground);
		p_bg->mp_sprite->SetDrawLayer(2);
	}
}

void OptionsScene::InitUpperGlobalButtons(float alphaButton, float alphaTxt, XMFLOAT2 txtScale, XMFLOAT2 winSize, XMFLOAT2 winCenter, XMFLOAT4 color)
{
	XMFLOAT2 configButtonSize = { 200.f, 75.f };

	Button* generalConfig = CreateGameObject<Button>();
	{
		generalConfig->SetProperties({ winCenter.x - 200.f, 37.5f }, configButtonSize, color, -1, -1,
			[this]() { ActivateMiniScene(_General); });

		generalConfig->AddText("General", txtScale, { 1, 1, 1, alphaTxt });
	}

	Button* keyboardConfig = CreateGameObject<Button>();
	{
		keyboardConfig->SetProperties({ winCenter.x, 37.5f }, configButtonSize, color, -1, -1,
			[this]() { ActivateMiniScene(_ForKeyboard); });

		keyboardConfig->AddText("Clavier", txtScale, { 1, 1, 1, alphaTxt });
	}

	Button* controllerConfig = CreateGameObject<Button>();
	{
		controllerConfig->SetProperties({ winCenter.x + 200.f, 37.5f }, configButtonSize, color, -1, -1,
			[this]() { ActivateMiniScene(_ForController); });

		controllerConfig->AddText("Manette", txtScale, { 1, 1, 1, alphaTxt });
	}
}

void OptionsScene::InitBottomGlobalButtons(float alphaButton, float alphaTxt, XMFLOAT2 txtScale, XMFLOAT2 winSize, XMFLOAT2 winCenter, XMFLOAT4 color)
{
	XMFLOAT2 backButtonSize = { 150.f, 75.f };
	Button* back = CreateGameObject<Button>();
	{
		back->SetProperties({ winSize.x - 75.f, winSize.y - 37.5f }, backButtonSize, color, -1, -1,
			[&]() {	SCENE_MANAGER.SetActiveScene((int)TagScene::_Options, false);
		SCENE_MANAGER.SetActiveScene((int)TagScene::_MainMenu, true); });

		back->AddText("Retour", txtScale, { 1, 1, 1, alphaTxt });
	}

	Button* save = CreateGameObject<Button>();
	{
		save->SetProperties({ winSize.x - 250.f, winSize.y - 37.5f }, backButtonSize, color, -1, -1,
			[save]() { GameKeybinds::SaveBindsInFile(); save->mp_sprite->SetColor({ 0.f, 0.5f, 0.5f, 0.5f }); });

		save->AddText("Sauver", txtScale, { 1, 1, 1, alphaTxt });
	}

	UIObject* p_tuto = CreateGameObject<UIObject>();
	{
		std::string p1 = "Changez une touche en\nmaintenant une nouvelle\ntout en cliquant sur\nle bouton de l'action.\n\n";
		std::string p2 = "Sauver permet de garder\nses nouvelles touches\napres relancement du jeu";

		p_tuto->CreateText({ winSize.x - 150.f, 120.f }, p1 + p2, 0.75f, { 1, 1, 1, alphaTxt });
		p_tuto->mp_text->SetDrawLayer(0);
	}
}

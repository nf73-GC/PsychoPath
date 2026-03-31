#include "pch.h"
#include "MenuScene.h"

#include "Button.h"

void MenuScene::Init()
{
	Button* yo = CreateGameObject<Button>();
	{
		XMFLOAT2 pos = { APP->GetWindow().m_startWidth * 0.5f, APP->GetWindow().m_startHeight * 0.5f };

		yo->SetProperties(pos, { 200, 100 }, -1, -1, [&]() {Print("Yo la team :3"); });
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

#include "pch.h"
#include "InventoryScene.h"
#include "UIobject.h"

void InventoryScene::Init()
{
	LoadTextures();

	XMFLOAT2 winSize = APP->GetWindow().GetSize(true);

	UIObject* menu = CreateGameObject<UIObject>();
	menu->CreateSprite({ winSize.x * 0.5f, winSize.y * 0.5f }, { winSize.x * 0.75f, winSize.y * 0.75f }, (int)TagTexture::_Inventory);
	menu->mp_sprite->SetDrawLayer(2);

	UIObject* inventoryText = CreateGameObject<UIObject>();
	inventoryText->CreateText({ winSize.x * 0.5f, winSize.y * 0.2f }, "Inventory", 1, {1, 1, 1, 1});
	inventoryText->mp_text->SetDrawLayer(1);
}

void InventoryScene::Start()
{
	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void InventoryScene::Update()
{
	float value = 0.f;

	XMFLOAT2 winStartCenter = APP->GetWindow().GetCenter(true);

	for (int i = 0; i < m_objectList.size(); i++)
	{
		XMFLOAT2 pos = {};
		pos.x = winStartCenter.x;
		pos.y = winStartCenter.y * 0.7f + value;

		for (auto& [name, number] : m_ObjectStack)
		{
			if (name == m_objectList[i]->m_name)
			{
				std::string message = (m_objectList[i]->m_name + " : X " + std::to_string(number));
				m_objectList[i]->SetPosition(pos);
				m_objectList[i]->mp_text->SetText(message);
			}
		}

		value += 50.f;
	}

	if (Input::IsKeyDown('O'))
	{
		CloseInventory();
	}
}

void InventoryScene::End()
{
}

void InventoryScene::LoadTextures()
{
	APP->LoadTexture(L"../../res/Textures/UI/inventoryUI.dds", (int)TagTexture::_Inventory, false);
}

void InventoryScene::AddItems(std::string t)
{
	if (m_ObjectStack.contains(t))
	{
		m_ObjectStack[t] += 1;
	}
	else
	{
		m_ObjectStack[t] = 1;
		UIObject* inventoryText = CreateGameObject<UIObject>();
		inventoryText->CreateText({0, 0}, t, 1, {1, 1, 1, 1});
		inventoryText->mp_text->SetDrawLayer(1);
		m_objectList.push_back(inventoryText);
	}
}

void InventoryScene::CloseInventory()
{
	float widht = APP->GetWindow().m_clientWidth * 0.5f;
	float height = APP->GetWindow().m_clientHeight * 0.5f;
	Input::SetMousePosition({ widht, height });
	CHRONO.SetFreezeState(false);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, false);
}


Vector<UIObject*> InventoryScene::GetItems()
{
	return m_objectList;
}

#include "pch.h"
#include "InventoryScene.h"
#include "UIobject.h"

void InventoryScene::Init()
{
	LoadTextures();

	UIObject* menu = CreateGameObject<UIObject>();
	menu->SetSizeScale({ 1.f,1.f });
	menu->SetPosScale({ 0.5f,0.5f });
	menu->CreateSprite(TagTexture::_Inventory);
	menu->SetSpriteLayer(2);

	UIObject* inventoryText = CreateGameObject<UIObject>();
	inventoryText->SetPosScale({ 0.50f,0.10f });
	inventoryText->CreateText("Inventory");
	inventoryText->SetTextLayer(1);

	for (int i = 0; i < 5;i++)
	{
		UIObject* inventorySize = CreateGameObject<UIObject>();
		inventorySize->CreateText("test");
		inventorySize->SetTextLayer(1);
		m_objectSizeList.push_back(inventorySize);
	}

	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void InventoryScene::Start()
{
}

void InventoryScene::Update()
{
	float value = 0.10f;
	int position = 0;
	for (int i = inventoryPosition; i < inventoryPosition + 5; i++)
	{
		value += 0.10f;

		if (m_objectList.size() <= i)
			continue;
		XMFLOAT2 scale = {};
		scale.x = 0.10f;
		scale.y = 0.10f + value;
		m_objectList[i]->SetPosScale(scale);

		for (auto& [name, number] : m_ObjectStack)
		{
			if (name == m_objectList[i]->m_name)
			{
				scale.x = 0.80f;
				std::string message = ("x " + std::to_string(number));
				m_objectSizeList[position]->SetText(message);
				m_objectSizeList[position]->SetPosScale(scale);
			}
		}
		position++;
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
		inventoryText->CreateText(t);
		inventoryText->SetTextLayer(1);
		inventoryText->m_name = t;
		m_objectList.push_back(inventoryText);
	}
}

#include "pch.h"
#include "InventoryScene.h"
#include "UIobject.h"

void InventoryScene::Init()
{
	LoadTextures();

	UIobject* menu = CreateGameObject<UIobject>();
	menu->SetSizeScale({ 1.f,1.f });
	menu->SetPosScale({ 0.5f,0.5f });
	menu->CreateSprite(TagTexture::_Inventory);
	menu->SetSpriteLayer(2);

	UIobject* inventoryText = CreateGameObject<UIobject>();
	inventoryText->SetPosScale({ 0.50f,0.10f });
	inventoryText->CreateText("Inventory");
	inventoryText->SetTextLayer(1);

	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void InventoryScene::Start()
{
}

void InventoryScene::Update()
{
	int j = 1;
	for (int i = inventoryPosition; i < inventoryPosition + 5; i++)
	{
		if (m_objectList.size() <= inventoryPosition)
			continue;
		XMFLOAT2 scale = {};
		scale.x = 0.10;
		scale.y = 0.10 * j;
		m_objectList[i]->SetPosScale(scale);

		for (auto& [name, number] : m_ObjectStack)
		{

		}
		j++;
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
		UIobject* inventoryText = CreateGameObject<UIobject>();
		inventoryText->CreateText(t);
		inventoryText->SetTextLayer(1);
		m_objectList.push_back(inventoryText);
	}
}

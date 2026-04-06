#include "pch.h"
#include "InventoryScene.h"

#include "Collectible.h"

#include "UIObject.h"

#include "Button.h"

void InventoryScene::Init()
{
	LoadTextures();

	XMFLOAT2 winSize = WINDOW->GetSize(true);

	UIObject* menu = CreateGameObject<UIObject>();
	menu->CreateSprite({ winSize.x * 0.5f, winSize.y * 0.5f }, { winSize.x, winSize.y }, { 0.5f ,0.5f, 0.5f, 0.5f }, (int)TagTexture::_Inventory);
	menu->mp_sprite->SetDrawLayer(2);

	UIObject* inventoryText = CreateGameObject<UIObject>();
	inventoryText->CreateText({ winSize.x * 0.5f, winSize.y * 0.1F }, "Inventory", 1, { 1, 1, 1, 1 });
	inventoryText->mp_text->SetDrawLayer(1);
}

void InventoryScene::Start()
{
	m_refreshDisplay = true;

	AudioManager::PauseCurrentMusic();
	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void InventoryScene::Update()
{
	if (m_refreshDisplay == false)
		return;
	m_refreshDisplay = false;

	XMFLOAT2 winStartCenter = WINDOW->GetCenter(true);
	float offsetY = 0.f;

	XMFLOAT2 pos1 = {};
	pos1.x = winStartCenter.x * 0.5f;

	XMFLOAT2 pos2 = {};
	pos2.x = winStartCenter.x * 1.5f;

	for(auto& item : m_items)
	{
		pos1.y = winStartCenter.y * 0.5f + offsetY;
		pos2.y = pos1.y;

		XMFLOAT2 pos3 = pos2;
		pos3.x += 125.f;

		std::string name = item.first;
		std::string message = (name + " : X " + std::to_string(item.second.second));

		m_displayList[name]->SetUiPosition(pos1);
		m_displayList[name]->mp_text->SetText(message);
		m_buttonsList[name].first->SetUiPosition(pos2);

		if (Button* use = m_buttonsList[name].second)
			use->SetUiPosition(pos3);

		offsetY += 60.f;
	}

}

void InventoryScene::End()
{
	AudioManager::ResumeCurrentMusic();
}

void InventoryScene::LoadTextures()
{
	APP->LoadTexture(L"../../res/Textures/UI/inventoryUI.dds", (int)TagTexture::_Inventory, false);
}

void InventoryScene::AddItem(Collectible* c)
{
	m_refreshDisplay = true;

	std::string name = c->m_name;
	auto it = m_items.find(name);

	if (it == m_items.end()) // New item
	{
		XMFLOAT4 color = { 0.7f, 0.8f, 1.f, 0.15f };
		float txtSize = 0.6f;

		m_items[name].first = c;
		m_items[name].second = 1;

		UIObject* inventoryText = CreateGameObject<UIObject>();
		inventoryText->CreateText({ 0, 0 }, name, 1, { 1, 1, 1, 1 });
		inventoryText->mp_text->SetDrawLayer(1);
		m_displayList[name] = inventoryText;

		Button* check = CreateGameObject<Button>();
		check->SetProperties({ 0, 0 }, { 100, 50 }, color, -1, -1,
			[this, name]() { CheckItem(name); });
		check->AddText("Check", { txtSize, txtSize }, {1, 1, 1, 1});
		m_buttonsList[name].first = check;

		if (c->m_canUse)
		{
			Button* use = CreateGameObject<Button>();
			use->SetProperties({ 0, 0 }, { 100, 50 }, color, -1, -1,
				[this, name]() { UseItem(name); });
			use->AddText("Utiliser", { txtSize, txtSize }, { 1, 1, 1, 1 });
			m_buttonsList[name].second = use;
		}
		else
		{
			m_buttonsList[name].second = nullptr;
		}
	}
	else // Existing item
	{
		m_items[name].second += 1;
	}
}

void InventoryScene::UseItem(std::string itemName)
{
	auto it = m_items.find(itemName);

	if (it == m_items.end())
		return;

	m_refreshDisplay = true;

	u8& currentAmount = it->second.second;

	if (currentAmount <= 0)
		return;

	it->second.first->OnUse();
	currentAmount -= 1;
}

void InventoryScene::CheckItem(std::string itemName)
{
	auto it = m_items.find(itemName);

	if (it == m_items.end())
		return;

	if (it->second.second <= 0)
		return;

	it->second.first->OnCheck();
}

bool InventoryScene::HasItem(std::string itemName) const
{
	auto it = m_items.find(itemName);

	if (it == m_items.end())
		return false;

	//If having more than 0 amount of this item
	return it->second.second > 0;
}

#pragma once
#include <Scene.h>

class UIObject;
class Collectible;
class Button;

class InventoryScene : public Scene
{
	bool m_refreshDisplay = true;

	UnMap<std::string, std::pair<Button*, Button*>> m_buttonsList;
	UnMap<std::string, UIObject*> m_displayList;
	UnMap<std::string, std::pair<Collectible*, u8>> m_items;

public:
	void Init() override;
	void Start() override;
	void Update() override;
	void End() override;

	void LoadTextures();
	void AddItem(Collectible* c);

	void UseItem(std::string itemName);
	void CheckItem(std::string itemName);

	bool HasItem(std::string itemName) const;
};
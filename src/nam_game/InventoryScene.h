#pragma once
#include <Scene.h>

class UIObject;

class InventoryScene : public Scene
{
	float inventoryPosition = 0;
	Vector <UIObject*> m_objectList;
	Vector <UIObject*> m_objectSizeList;
	UnMap<std::string, u8> m_ObjectStack;

public:

	void Init() override;
	void Start() override;
	void Update() override;
	void End() override;
	void LoadTextures();
	void AddItems(std::string t);

};


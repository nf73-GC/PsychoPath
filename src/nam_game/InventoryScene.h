#pragma once
#include <Scene.h>

class InventoryScene : public Scene
{
	GameObject* mp_menu;
	Vector <GameObject*> m_objectList;
	

public:

	void Init() override;
	void Start() override;
	void Update() override;
	void End() override;
	void LoadTextures();
	void AddItems(GameObject * g);

};


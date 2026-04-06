#include "pch.h"
#include "InventorySystem.h"
#include "InteractComponent.h"
#include "InventoryScene.h"

#include "Collectible.h"

namespace nam
{

	void InventorySystem::InitMenuScene()
	{
		SCENE_MANAGER.CreateScene<InventoryScene>((int)TagScene::_Inventory);
		SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, false);
	}

	void InventorySystem::Update(Ecs& ecs)
	{
	}
}

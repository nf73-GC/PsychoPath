#include "pch.h"
#include "Inventory.h"
#include "InventoryScene.h"
#include "UIObject.h"

void Inventory::InitMenuScene()
{
	SCENE_MANAGER.CreateScene<InventoryScene>((int)TagScene::_Inventory);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, false);
}

void Inventory::SwitchInventory()
{
	m_isInInventory =  !m_isInInventory;
	if (m_isInInventory == true)
	{
		CHRONO.SetFreezeState(true);
		SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, true);
		Input::ShowMouse();
	}
	else
	{
		float widht = APP->GetWindow().m_clientWidth * 0.5f;
		float height = APP->GetWindow().m_clientHeight * 0.5f;
		Input::SetMousePosition({ widht, height });
		CHRONO.SetFreezeState(false);
		SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, false);
	}
}

bool Inventory::CheckItem(std::string name)
{
	InventoryScene* is = (InventoryScene*)SCENE_MANAGER.GetScene((int)TagScene::_Inventory);
	Vector<UIObject*> objList = is->GetItems();
	for (UIObject* obj : objList)
	{
		if (obj->mp_text->m_currentText == name)
		{
			return true;
		}
	}
	return false;
}




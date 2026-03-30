#include "pch.h"
#include "InventorySystem.h"
#include "InteractComponent.h"
#include "InventoryScene.h"

namespace nam
{

	void InventorySystem::InitMenuScene()
	{
		SCENE_MANAGER.CreateScene<InventoryScene>((int)TagScene::_Inventory);
		SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, false);
	}

	void InventorySystem::Update(Ecs& ecs)
	{
		ecs.ForEach<InteractComponent, TransformComponent>(
			[&](u32 e, InteractComponent& c, TransformComponent& t)
			{
				if (c.m_interaction != InteractionType::Inventory)
					return;
				if (c.m_isPlayerInteract != true)
					return;

				SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(e)->SetActive(false);


			}
		);

		CheckButtonInventory();
		if (!m_isInInventory)
			return;


	}

	void InventorySystem::CheckButtonInventory()
	{
		if (Input::IsKeyDown('I'))
		{
			m_isInInventory = !m_isInInventory;
			if (m_isInInventory)
			{
				CHRONO.SetTimeWarp(0);
				SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, true);
			}
			else
			{
				CHRONO.SetTimeWarp(1);
				SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, false);
			}
		}
	}
}

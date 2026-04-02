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
				if (c.m_inventoryInteraction != true)
					return;

				GameObject * g = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(e);
				InventoryScene* scene = (InventoryScene *)SCENE_MANAGER.GetScene((int)TagScene::_Inventory);
				scene->AddItems(g->m_name);
				g->SetActive(false);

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
	}
}

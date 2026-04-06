#include "pch.h"
#include "Collectible.h"

#include "InteractComponent.h"
#include "InventoryScene.h"

void Collectible::SetProperties(std::string name, std::string description, bool canUse)
{
	m_name = name;
	m_description = description;
	m_canUse = canUse;

	InteractComponent ic;
	ic.InitInteract(InteractionType::Inventory);
	ic.OnTrigger = [this]()
		{
			InventoryScene* p_is = (InventoryScene*)SCENE_MANAGER.GetScene((int)TagScene::_Inventory);
			p_is->AddItem(this);
			SetActive(false);
		};

	AddComponent(ic);
	AddBoxCollider((int)TagCollision::_Decor);
}

void Collectible::OnInit()
{

}

void Collectible::OnStart()
{

}

void Collectible::OnUpdate()
{

}

void Collectible::OnEnd()
{

}

void Collectible::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{

}

void Collectible::OnDestroy()
{

}


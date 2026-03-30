#include "pch.h"
#include "InventorySystem.h"

void nam::InventorySystem::Update(Ecs& ecs)
{
	CheckButtonInventory();
	if (!m_isInInventory)
		return;
	else 
		
}

void nam::InventorySystem::CheckButtonInventory()
{
	if (Input::IsKeyDown('I'))
	{
		m_isInInventory = !m_isInInventory;
		if (m_isInInventory)
			CHRONO.SetTimeWarp(0);
		else
			CHRONO.SetTimeWarp(1);
	}
}

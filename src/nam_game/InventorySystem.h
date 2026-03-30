#pragma once
#include "ISystem.h"

namespace nam
{

	class InventorySystem : public ISystem
	{ 
		bool m_isInInventory = false;

	public:
		void InitMenuScene();
		void Update(Ecs& ecs) override;
		void CheckButtonInventory();

	};

}
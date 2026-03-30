#pragma once
#include "ISystem.h"

namespace nam
{

	class InventorySystem : public ISystem
	{ 
		bool m_isInInventory = false ;
		GameObject * m_UI
	public:
		void InitMenu();
		void Update(Ecs& ecs) override;
		void CheckButtonInventory();

	};

}
#pragma once
#include "ItemsList.h"

class Inventory
{
private: 
	bool m_isOpened = false;

public:
	void SwitchInventory();
	bool HasItem(std::string name);
	void UseItem(std::string name);

	const bool IsOpened() const;
};




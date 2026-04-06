#pragma once

class Inventory
{
private : 
	bool m_isInInventory = false;

public : 
	void InitMenuScene();
	void SwitchInventory();
	bool CheckItem(std::string name);
};




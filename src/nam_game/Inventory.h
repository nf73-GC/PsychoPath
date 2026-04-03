#pragma once

class Inventory
{
private : 
	bool m_isInInventory = false;

public : 
	void InitMenuScene();
	void OpenInventory();
	bool CheckItem(std::string name);
};




#pragma once

class Inventory
{
private : 
	bool m_isOpened = false;

public : 
	void InitMenuScene();
	void SwitchInventory();
	bool CheckItem(std::string name);

	const bool IsOpened() const;
};




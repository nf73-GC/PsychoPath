#include "pch.h"
#include "SaveManager.h"
#include "UIObject.h"
#include <fstream>

UIObject* SaveManager::mp_savingText = nullptr;
SaveDatas SaveManager::m_datas = {};
Timer SaveManager::m_displayTimer = {};

SaveDatas& SaveManager::GetDatas(DataType type)
{
	const char* currentPath = "";
	switch (type)
	{
	case _Save:
		currentPath = PATH_SAVE;
		break;

	case _Backup:
		currentPath = PATH_BACKUP;
		break;

	default:
		_ASSERT(false && "Invalid Type Save");
		return m_datas;
	}

	std::ifstream file(currentPath);

	if (!file.is_open())
	{
		_ASSERT(false && "File can't be open !\n");
		return m_datas;
	}

	std::string line;
	while (std::getline(file, line))
	{
		std::istringstream ss(line);
		std::string prefix;

		ss >> prefix;

		if (prefix == "Position")
		{
			XMFLOAT3 pos = {};
;			ss >> pos.x; ss >> pos.y; ss >> pos.z;

			m_datas.playerPos = pos;
		}
	}

	Print("Loading Save !");
	return m_datas;
}

void SaveManager::WriteDatas(DataType type)
{
	const char* currentPath = "";

	switch (type)
	{
	case _Save:
		currentPath = PATH_SAVE;
		break;

	case _Backup:
		currentPath = PATH_BACKUP;
		break;

	default:
		_ASSERT(false && "Invalid Type Save");
		return;
	}

	std::ofstream fileOut(currentPath, std::ios::trunc);
	if (!fileOut.is_open())
		return;

	GameObject* p_player = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);

	if (p_player == nullptr)
	{
		_ASSERT("Player nullptr in Save");
		return;
	}

	XMFLOAT3 pos = p_player->mp_transform->GetWorldPosition();

	fileOut << "Position " << pos.x << " " << pos.y << " " << pos.z << "\n";
	fileOut.close();

	Print("Saving !");
}

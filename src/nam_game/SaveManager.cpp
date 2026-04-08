#include "pch.h"
#include "SaveManager.h"
#include "UIObject.h"
#include <fstream>

UIObject* SaveManager::mp_savingText = nullptr;
SaveDatas SaveManager::m_currentDatas = {};
Timer SaveManager::m_displayTimer = {};

float SaveManager::m_playTime = 0.f;

void SaveManager::FillDatasFromFile()
{
	std::ifstream file(PATH_SAVE);

	if (!file.is_open())
	{
		_ASSERT(false && "File can't be open !\n");
		return;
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
			ss >> pos.x; ss >> pos.y; ss >> pos.z;

			m_currentDatas.playerPos = pos;
		}
	}

	Print("Loading Save !");
}

const SaveDatas& SaveManager::GetDatas()
{
	return m_currentDatas;
}

void SaveManager::SaveDatasInFile()
{
	SavePlaytimeInFile();

	if (mp_savingText == nullptr)
	{
		XMFLOAT2 winPos = WINDOW->GetCenter(true);

		mp_savingText = SCENE_MANAGER.GetScene((int)TagScene::_Main)->CreateGameObject<UIObject>();
		mp_savingText->CreateText({ winPos.x, winPos.y }, "Sauvegarde...", 1.5f, { 1, 1, 1 , 0.5f });
		mp_savingText->SetActive(false);

		m_displayTimer.Init(1.5f);
		m_displayTimer.Pause();
	}

	m_displayTimer.ResetProgress();
	m_displayTimer.Resume();

	std::ofstream fileOut(PATH_SAVE, std::ios::trunc);
	if (!fileOut.is_open())
		return;

	Player* p_player = (Player*)SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);

	if (p_player == nullptr)
	{
		_ASSERT("Player nullptr in Save");
		return;
	}

	p_player->GetInventory()

	XMFLOAT3 pos = p_player->mp_transform->GetWorldPosition();
	fileOut << "Position " << pos.x << " " << pos.y << " " << pos.z << "\n";
	fileOut.close();

	Print("Saving !");
}

void SaveManager::UpdateDisplay(float dt)
{
	if (mp_savingText == nullptr)
		return;

	if (m_displayTimer.IsPaused())
	{
		mp_savingText->SetActive(false);
		return;
	}
	else
		mp_savingText->SetActive(true);

	if (m_displayTimer.IsTargetReached())
		m_displayTimer.Pause();
	else
		m_displayTimer.Update(dt);
}

void SaveManager::GetPlaytimeFromFile()
{
	std::ifstream file(PATH_PLAYTIME);

	if (!file.is_open())
	{
		_ASSERT(false && "File can't be open !\n");
		return;
	}

	std::string line;
	while (std::getline(file, line))
	{
		std::istringstream ss(line);
		std::string prefix;

		ss >> prefix;

		if (prefix == "Playtime")
		{
			ss >> m_playTime;
		}
	}
}

float SaveManager::SavePlaytimeInFile()
{
	std::ofstream fileOut(PATH_PLAYTIME, std::ios::trunc);

	if (!fileOut.is_open())
		return 0.f;

	float currentSessionTime = (float)CHRONO.GetRealTotalTime();
	float totalSessionTime = m_playTime + currentSessionTime;

	fileOut << "Playtime " << totalSessionTime << "\n";
	CHRONO.Reset();
}

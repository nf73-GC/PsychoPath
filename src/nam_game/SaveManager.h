#pragma once
#include <DirectXMath.h>

constexpr const char* PATH_SAVE = "../../res/Save/save.txt";
constexpr const char* PATH_BACKUP = "../../res/Save/save.txt";

enum DataType
{
	_Save,
	_Backup
};

class UIObject;

struct SaveDatas
{
	float playtime;
	DirectX::XMFLOAT3 playerPos;
};

struct SaveManager
{
	static UIObject* mp_savingText;
	static SaveDatas m_currentDatas;
	static Timer m_displayTimer;

public:
	static void FillDatasFromFile(DataType type);

	static const SaveDatas& GetDatas();

	static void SaveDatasInFile(DataType type);
	static void UpdateDisplay(float dt);
};


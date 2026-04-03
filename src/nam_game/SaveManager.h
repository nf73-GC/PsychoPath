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
	DirectX::XMFLOAT3 playerPos;
};

struct SaveManager
{
	static UIObject* mp_savingText;
	static SaveDatas m_datas;
	static Timer m_displayTimer;

public:
	static SaveDatas& GetDatas(DataType type);
	static void WriteDatas(DataType type);
};


#pragma once
#include <AllTypes.h>

constexpr const char* PATH_BINDS = "../../res/Save/keyconfigs.txt";

namespace KeyAction
{
	constexpr const char* _MoveLeft = "Left";
	constexpr const char* _MoveRight = "Right";
	constexpr const char* _MoveUp = "Up";
	constexpr const char* _MoveDown = "Down";

	constexpr const char* _Jump = "Jump";
	constexpr const char* _Crouch = "Crouch";
	constexpr const char* _Sprint = "Sprint";
	constexpr const char* _ToggleLight = "ToggleLight";
	constexpr const char* _ReloadLight = "ReloadLight";

	constexpr const char* _Pause = "Pause";
	constexpr const char* _Interact = "Interact";
	constexpr const char* _Inventory = "Inventory";
};

struct BindData
{
	std::string name;
	int keyboardKey;
	int controllerKey;
};

struct GameKeybinds
{
	//first = keyboard | second = controller
	static UnMap<std::string, std::pair<int, int>> m_keybinds;

private:
	static int m_currentBindCount;
	static UnMap<int, std::string> m_bindsOrder;

public:
	static void InitFromFile();
	static void SaveBindsInFile();

	static Vector<BindData> GetAllBindsData();

	static int GetKey(std::string name);
	static KeyButton GetButton(std::string name);
private: 
	static void AddKeybind(std::string actionName, std::pair<int, int> bind);
	static void SetDefaultKeybinds();
};


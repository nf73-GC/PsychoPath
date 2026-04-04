#pragma once
#include <Scene.h>
#include <AllTypes.h>

struct MiniScene
{
	Vector<GameObject*> m_objects;

public:
	void SetActive(bool state);
};

class OptionsScene : public Scene
{
	enum MiniSceneType
	{
		_General,
		_ForKeyboard,
		_ForController
	};

	//Keyboard | Controller
	UnMap<int, MiniScene> m_scenes = {};
	int m_currentConfig = _General;

	bool m_firstUpdate = true;
public:
	void Init();
	void Start();
	void Update();
	void End();

	void ActivateMiniScene(int type);

private:
	void LoadAssets();
	void InitKeyboardMiniScene(MiniScene& s);
	void InitControllerMiniScene(MiniScene& s);
	void InitGeneralMiniScene(MiniScene& s);

	void InitGlobalScene();

	void InitUpperGlobalButtons(float alphaButton, float alphaTxt, XMFLOAT2 txtScale, XMFLOAT2 winSize, XMFLOAT2 winCenter, XMFLOAT4 color);
	void InitBottomGlobalButtons(float alphaButton, float alphaTxt, XMFLOAT2 txtScale, XMFLOAT2 winSize, XMFLOAT2 winCenter, XMFLOAT4 color);
};


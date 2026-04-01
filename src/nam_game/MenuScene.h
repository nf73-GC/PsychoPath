#pragma once
#include <Scene.h>

class Button;

class MenuScene : public nam::Scene
{
	//Background
	GameObject* mp_bg = nullptr;
	GameObject* mp_textTitle = nullptr;
public:
	void Init() override;

	void Start() override;
	void Update() override;

	void End() override;

private:
	void LoadAssets();
};


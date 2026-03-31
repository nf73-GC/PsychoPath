#pragma once
#include <Scene.h>

class Button;

class MenuScene : public nam::Scene
{
public:
	void Init() override;

	void Start() override;
	void Update() override;

	void End() override;

private:
	void LoadTextures();
};


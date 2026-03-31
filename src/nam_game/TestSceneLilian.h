#pragma once
#include <Scene.h>

class Battery;

class TestSceneLilian : public Scene
{
	Player* mp_player = nullptr;
	Camera* mp_cam = nullptr;
	Locker* mp_locker = nullptr;
	Battery* mp_battery = nullptr;
public:
	void Init() override;
	void Start() override;
	void Update() override;
	void End() override;

	void LoadTextures();

};


#pragma once
#include <Scene.h>

class TestSceneLilian : public Scene
{
	Player* mp_player = nullptr;
	Camera* mp_cam = nullptr;
	GameObject* mp_object = nullptr;
public:
	void Init() override;

	void Start() override;
	void Update() override;
	void End() override;
	void LoadTextures();

};


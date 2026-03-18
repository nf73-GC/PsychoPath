#pragma once
#include <Scene.h>

class TestScene : public Scene
{
	const int m_rows = 3;
	const int m_cols = 3;
	const float m_size = 4.f;

	Player* mp_player = nullptr;
	Camera* mp_cam = nullptr;

	GameObject* mp_ambientLight = nullptr;
	GameObject* mp_ball = nullptr;
public:
	void Init() override;

	void Start() override;
	void Update() override;
	void End() override;

private:
	void LoadTextures();
	void CreateFloors();
	void CreateEdges();
	void CreateWalls();
};


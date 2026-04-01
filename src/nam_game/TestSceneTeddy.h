#pragma once
#include <Scene.h>
class Chunk;
class TestSceneTeddy : public Scene
{
	Player* mp_player = nullptr;
	Camera* mp_cam = nullptr;
	Vector<Chunk*> m_chunks ;
public:
	void Init() override;

	void Start() override;
	void Update() override;
	void End() override;
	void LoadTextures();
	void CreateGridChunks();
};

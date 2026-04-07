#pragma once
#include <queue>
#include <Scene.h>


class MonsterEscapeScene :  public Scene
{
	Player * mp_player = nullptr;
	Monster* mp_monster = nullptr;
	std::priority_queue<PursuitPoint, Vector<PursuitPoint>, Compare> pursuitPointList;
public:
	void Init() override;
	void Start() override;
	void Update() override;
	void End() override;
	void CreateGrid();
	void LoadAssets();
	void CreateFloor(float x, float z);
	void CreateVerticalWall(float x, float z);
	void CreateHorizontalWall(float x, float z);

};


#pragma once
#include <Scene.h>

class EndCreditsScene : public Scene
{
	Timer m_animTimer;


public:
	void Init() override;
	void Start() override;
	void Update() override;
	void End() override;

private:
	void HandleAnimation(float dt);
	void LoadAssets();
};


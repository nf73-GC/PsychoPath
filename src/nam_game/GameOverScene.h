#pragma once
#include <Scene.h>

class Button;

class GameOverScene : public nam::Scene
{
	bool m_animationBegin = false;
	Timer m_animTextTimer;
	GameObject* mp_textGO = nullptr;
	Vector<std::pair<float, std::string>> m_textsKeyframes;

	Timer m_animFadingTimer;
	GameObject* mp_bgFading = nullptr;
public:
	void Init() override;

	void Start() override;
	void Update() override;

	void End() override;

private:
	void LoadTextures();
};


#pragma once
#include "GameObject.h"

class Button : public nam::GameObject
{
	Sprite* mp_sprite = nullptr;

	GameObject* mp_textGO = nullptr;
	XMFLOAT2 m_textScale = { 1, 1 };

	bool m_hovered = true;

	std::function<void()> m_onClick = nullptr;

	size m_textureIdle = -1;
	size m_texturePressed = -1;

	XMFLOAT4 m_color = {1, 1, 1, 1};

	XMFLOAT2 m_startPos = { 0, 0 };
	XMFLOAT2 m_size = { 0, 0 };
	int m_currWindowWidth = 0, m_currWindowHeight = 0;
public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnDestroy() override;

	void SetProperties(XMFLOAT2 pos, XMFLOAT2 dimensions, XMFLOAT4 color, size textureIdle, size texturePressed, std::function<void()> onClick);
	void AddText(std::string txt, XMFLOAT2 scale, XMFLOAT4 color);

	void SetColor(DirectX::XMFLOAT4 color);

private:
	XMFLOAT4 SaturateColor(float scale);
};


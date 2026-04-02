#pragma once
#include "GameObject.h"

class UIObject : public GameObject
{
public:
	Sprite* mp_sprite = nullptr;
	Text* mp_text = nullptr;

private:
	XMFLOAT2 m_currentWinSize = { 0, 0 };

	XMFLOAT2 m_defaultScale = { 1, 1 };
	XMFLOAT2 m_defaultPos = { 0, 0 };

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;

	void CreateSprite(XMFLOAT2 pos, XMFLOAT2 size, int textureTag);
	void CreateText(XMFLOAT2 pos, std::string txt, float scale, XMFLOAT4 color, size textureTag = (int)TagTexture::_FontSen, std::string fontName = "Sen");

	void SetPosition(XMFLOAT2 pos);
	void SetScale(XMFLOAT2 scale);
};


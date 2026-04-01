#pragma once
#include "GameObject.h"

class UIObject : public GameObject
{
	XMFLOAT2 m_windowSize;
	XMFLOAT2 m_sizeScale;
	XMFLOAT2 m_posScale;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;

	void SetSizeScale(XMFLOAT2 scale);
	void SetPosScale(XMFLOAT2 scale);
	void SetPosScaleWithValue(XMFLOAT2 scale);

	void SetSpriteLayer(int layer);
	void CreateSprite(TagTexture tag);

	void SetText(std::string name);
	void SetTextLayer(int layer);
	void CreateText(std::string name);
};


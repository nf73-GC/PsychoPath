#pragma once
#include "GameObject.h"

class UIobject : public GameObject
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
	void SetTextLayer(int layer);
	void CreateSprite(TagTexture tag);
	void CreateText(std::string name);
};


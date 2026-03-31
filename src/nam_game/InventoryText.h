#pragma once
#include "GameObject.h"

class InventoryText : public GameObject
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

};


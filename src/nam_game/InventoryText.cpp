#include "pch.h"
#include "InventoryText.h"

void InventoryText::OnInit()
{

	m_windowSize = { (float)APP->GetWindow().m_clientWidth ,(float)APP->GetWindow().m_clientHeight };
}

void InventoryText::OnStart()
{
}

void InventoryText::OnUpdate()
{

	if ((int)m_windowSize.x == (int)APP->GetWindow().m_clientWidth && (int)m_windowSize.y == (int)APP->GetWindow().m_clientHeight)
		return;

	m_windowSize = { (float)APP->GetWindow().m_clientWidth ,(float)APP->GetWindow().m_clientHeight };
	GetComponent<SpriteRendererComponent>().mp_sprite->BuildRect({ m_windowSize.x * 0.75f,m_windowSize.y * 0.75f }, XMFLOAT4{ 1,1,1,1 }, true);
	mp_transform->SetWorldPosition({ m_windowSize.x * 0.5f ,m_windowSize.y * 0.5f,0 });
}

void InventoryText::SetSizeScale(XMFLOAT2 scale)
{
}

void InventoryText::SetPosScale(XMFLOAT2 scale)
{
}


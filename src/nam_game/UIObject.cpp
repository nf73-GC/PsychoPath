#include "pch.h"
#include "UiObject.h"

void UIObject::OnInit()
{
	m_sizeScale = { 0,0 };
	m_posScale = { -1,-1 };
	m_windowSize = { 0,0 };

	SetBehavior();
}

void UIObject::OnStart()
{

}

void UIObject::OnUpdate()
{

	if ((int)m_windowSize.x == (int)APP->GetWindow().m_clientWidth && (int)m_windowSize.y == (int)APP->GetWindow().m_clientHeight)
		return;

	m_windowSize = { (float)APP->GetWindow().m_clientWidth ,(float)APP->GetWindow().m_clientHeight };

	if (HasComponent<SpriteRendererComponent>())
	{
		GetComponent<SpriteRendererComponent>().mp_sprite->BuildRect({ m_windowSize.x * m_sizeScale.x,m_windowSize.y * m_sizeScale.y }, XMFLOAT4{ 1,1,1,1 }, true);
	}

	mp_transform->SetWorldPosition({ m_windowSize.x * m_posScale.x ,m_windowSize.y * m_posScale.y ,0 });
}

void UIObject::SetSizeScale(XMFLOAT2 scale)
{
	m_sizeScale = scale;
}

void UIObject::SetPosScale(XMFLOAT2 scale)
{
	m_posScale = scale;
	mp_transform->SetWorldPosition({ m_windowSize.x * m_posScale.x ,m_windowSize.y * m_posScale.y ,0 });
}

void UIObject::SetPosScaleWithValue(XMFLOAT2 pos)
{
	m_posScale.x = pos.x / (float)APP->GetWindow().m_clientWidth;
	m_posScale.y = pos.y / (int)APP->GetWindow().m_clientHeight;
}

void UIObject::SetSpriteLayer(int layer)
{
	GetComponent<SpriteRendererComponent>().mp_sprite->SetDrawLayer(layer);
}

void UIObject::SetText(std::string name)
{
	GetComponent<TextRendererComponent>().mp_text->SetText(name);
}
void UIObject::SetTextLayer(int layer)
{
	GetComponent<TextRendererComponent>().mp_text->SetDrawLayer(layer);
}

void UIObject::CreateSprite(TagTexture tag)
{
	SpriteRendererComponent  spriteComp;

	Sprite* s = spriteComp.CreateSpriteInstance();
	s->SetTexture((int)TagTexture::_Inventory);

	s->BuildRect({ m_windowSize.x * 0.75f,m_windowSize.y * 0.75f }, XMFLOAT4{ 1,1,1,1 });
	s->SetToDynamic(4, 6);
	AddComponent(spriteComp);

}

void UIObject::CreateText(std::string name)
{
	TextRendererComponent textComp;
	Text* t = textComp.CreateTextInstance();
	t->SetDatas({ 40.f,40.F }, { 1,1,1,1 }, (int)TagTexture::_FontSen, "Sen");
	t->SetText(name);
	t->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
	m_name = name;
	AddComponent(textComp);
}


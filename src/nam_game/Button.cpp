#include "pch.h"
#include "Button.h"

#include <SpriteRendererComponent.h>
#include <ButtonComponent.h>

void Button::OnInit()
{
	SetBehavior();
	SetTag((int)TagObject::_Button);
}

void Button::OnStart()
{
}

void Button::OnUpdate()
{
	Window& win = APP->GetWindow();

	int start_width = APP->GetWindow().m_startWidth;
	int start_height = APP->GetWindow().m_startHeight;

	int win_width = APP->GetWindow().m_clientWidth;
	int win_height = APP->GetWindow().m_clientHeight;

	if (m_currWindowWidth == win_width && m_currWindowHeight == win_height)
		return;

	m_currWindowWidth = win_width;
	m_currWindowHeight = win_height;

	XMFLOAT2 half = { win_width * 0.5f, win_height * 0.5f };
	XMFLOAT2 ratio = { (float)win_width / (float)start_width, (float)win_height / (float)start_height};

	XMFLOAT3 newPos = { m_startPos.x * ratio.x, m_startPos.y * ratio.y, 0.f };
	XMFLOAT2 newScale = { m_size.x * ratio.x, m_size.y * ratio.y };

	mp_sprite->BuildRect(newScale, { 1, 1, 1, 1 }, true);
	mp_transform->SetWorldPosition(newPos);
}

void Button::OnDestroy()
{
}

void Button::SetProperties(XMFLOAT2 pos, XMFLOAT2 dimensions, size textureIdle, size texturePressed, std::function<void()> onClick)
{
	if (HasComponent<SpriteRendererComponent>())
		return;

	m_startPos = pos;
	m_size = dimensions;
	m_textureIdle = textureIdle;
	m_texturePressed = texturePressed;
	m_onClick = onClick;

	SpriteRendererComponent spriteComp;
	mp_sprite = spriteComp.CreateSpriteInstance();
	mp_sprite->BuildRect({ dimensions.x, dimensions.y }, { 1, 1, 1, 1 });
	mp_sprite->SetToDynamic(4, 6);
	mp_sprite->SetTexture(m_textureIdle);
	AddComponent(spriteComp);

	ButtonComponent buttonComp;
	buttonComp.OnHovered = [this]() { m_hovered = true; mp_sprite->SetTexture(m_texturePressed); };
	buttonComp.OnLeft = [this]() { m_hovered = false; mp_sprite->SetTexture(m_textureIdle); };
	buttonComp.OnClick = [this]() { m_hovered = false; m_onClick(); };
	AddComponent(buttonComp);
}

void Button::SetColor(DirectX::XMFLOAT4 color)
{
	if (mp_sprite == nullptr)
		return;

	mp_sprite->SetColor(color);
}
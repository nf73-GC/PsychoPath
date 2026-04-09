#include "pch.h"
#include "DigiCodeObject.h"
#include "UIObject.h"
#include "InteractComponent.h"

void DigiCodeObject::OnInit()
{
	SetBehavior();

	Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_mesh->BuildBox({ 0.05f, 0.05f, 0.05f }, { 0.5f, 0.5f, 0.5f, 1 });


	mp_codeinterface = GetScene()->CreateGameObject<UIObject>();


	for (int i = 0; i < 10; i++)
	{
		GameObject* go = GetScene()->CreateGameObject<GameObject>();

		go->m_name = std::to_string(i);

		MeshRendererComponent mrc;
		mrc.SetMeshInstance(p_mesh);
		go->AddComponent(mrc);

		InteractComponent ic;
		ic.m_indicator = std::to_string(i);
		ic.InitInteract([this, go, i]()
			{
				this->m_CodeValues += std::to_string(i);
			});
		go->AddComponent(ic);

	

		go->AddBoxCollider((int)TagCollision::_Decor);
		m_buttons[i] = go;
	}
	MeshRendererComponent mrc;

	Mesh* p_digicodeMesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_digicodeMesh->BuildBox({ 0.1f, 0.5f, 0.5f }, { 1, 1, 1, 1 });
	p_digicodeMesh->SetTexture((int)TagTexture::_Floor);
	mrc.SetMeshInstance(p_digicodeMesh);

	AddComponent(mrc);
	mp_transform->SetWorldPosition({ 5,1,0 });

	AddBoxCollider((int)TagCollision::_Decor);

	XMFLOAT2 textPosition = WINDOW->GetCenter(true);
	textPosition.y += 1;
	mp_codeinterface->CreateText(textPosition, " ", 1, { 0,0,0,0.75f });

	mp_codeinterface->SetActive(false);
}

void DigiCodeObject::OnStart()
{
	Mesh* p_mesh = GetComponent<MeshRendererComponent>().mp_mesh;

	XMFLOAT3 dim = {
		p_mesh->m_extend.x * 2.f,
		p_mesh->m_extend.y * 2.f,
		p_mesh->m_extend.z * 2.f
	};

	bool positionOnX = (dim.x > dim.y);


	XMFLOAT3 basePos = mp_transform->GetWorldPosition();

	float spacingX = dim.x * 0.25f;
	float spacingY = dim.y * 0.25f;
	float depthOffset = dim.z * 0.5f;


	for (int i = 0; i < 3; i++)
	{
		for (int j = 1; j < 4; j++)
		{
			XMFLOAT3 pos = basePos;

			if (positionOnX)
			{

				pos.x -= (-spacingX + j * spacingX);
				pos.y += (spacingY - i * spacingY);
				pos.z -= depthOffset;
			}
			else
			{

				pos.x -= depthOffset;
				pos.y += (spacingY - i * spacingY);
				pos.z -= (-spacingX + j * spacingX);
			}

			m_buttons[i * 3 + j]->mp_transform->SetWorldPosition(pos);
		}
	}

	{
		XMFLOAT3 pos = basePos;

		if (positionOnX)
		{
			pos.x += 0.0f;
			pos.y += (-spacingY * 2);
			pos.z -= depthOffset;
		}
		else
		{
			pos.x -= depthOffset;
			pos.y += (-spacingY * 2);
			pos.z += 0.0f;
		}

		m_buttons[0]->mp_transform->SetWorldPosition(pos);

	}
}

void DigiCodeObject::OnUpdate()
{
	if (!m_isActiveCode)
	{
		mp_codeinterface->SetActive(false);
			return;
	}
	else
		mp_codeinterface->SetActive(true);

	if (m_CodeValues.size() > m_Code.size())
		m_CodeValues.clear();

	if (m_CodeValues.size() == m_Code.size() )
	{
		if (m_CodeValues == m_Code)
		{
			m_isSolved = true;
			m_isActiveCode = false;
		}
		else
			m_CodeValues.clear();
	}
	std::string codeValue = "code : " + m_CodeValues;
	mp_codeinterface->mp_text->SetText(codeValue);
}

void DigiCodeObject::InitCode(std::string code)
{
	m_Code = code;
}



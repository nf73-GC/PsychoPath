#include "pch.h"
#include "TestScene.h"

#include <Audio/miniaudio.h>

void TestScene::Init()
{
	LoadTextures();

	AudioManager::LoadSound("Vine", "../../res/Sfx/vineboom.ogg", 1.f);
	AudioManager::LoadSound("Oof", "../../res/Sfx/Oof.mp3", 1.f);

	AudioManager::LoadMusic("Windfall", "../../res/Musics/Windfall.mp3");

	//AudioManager::PlayMusic("Windfall", 0.25f, true, true);

	MATERIAL_MANAGER.CreateMaterial((int)TagMaterial::_METAL, 0.f, 0.75f);
}

void TestScene::Start()
{
	mp_ambientLight = CreateGameObject<GameObject>();
	{
		LightComponent lc;
		Light* pl = lc.CreateLightInstance();

		pl->SetToPointLight(0.25f, { 0, 0, 0 }, 12.f, { 0.9f, 0.9f, 1.f });
		mp_ambientLight->AddComponent(lc);
	}

	mp_player = CreateGameObject<Player>();
	{
		mp_player->mp_transform->SetWorldPosition({ 0, 0, 0 });

		mp_player->AddBoxCollider();

		PhysicComponent pc;
		pc.m_gravityScale = 9.81f;
		pc.m_bounciness = 0.f;

		mp_player->AddComponent(pc);
		
	}

	mp_ball = CreateGameObject<GameObject>();
	{
		MeshRendererComponent meshComp;
		Mesh* p_mesh = meshComp.CreateMeshInstance();

		p_mesh->BuildUvSphere(0.5f, 20, 20, { 1.f, 0.5f, 0.5f, 1 });
		p_mesh->SetMaterialTag((int)TagMaterial::_METAL);

		mp_ball->AddComponent(meshComp);

		XMFLOAT3 pos = { 0, 0, 2 };
		mp_ball->mp_transform->SetWorldPosition(pos);
	}

	GameObject* cube = CreateGameObject<GameObject>();
	{
		MeshRendererComponent meshComp;
		Mesh* p_mesh = meshComp.CreateMeshInstance();

		p_mesh->BuildBox({ 1.f, 1.f, 1.f }, { 1.f, 1.f, 1.f, 1 });
		p_mesh->SetTexture((int)TagTexture::_Wall);
		p_mesh->MakeRainbowVertices();

		cube->AddComponent(meshComp);

		XMFLOAT3 pos = { 0, 0, -2 };
		cube->mp_transform->SetWorldPosition(pos);
	}

	mp_cam = CreateGameObject<Camera>();
	{
		mp_cam->SetTarget(mp_player);
	}

	CreateFloors();
	CreateEdges();
	//CreateWalls();

	SetActiveAllGameObjects(true);
}

void TestScene::Update()
{
	if (mp_ambientLight)
	{
		XMFLOAT3 pos = mp_player->mp_transform->GetWorldPosition();
		mp_ambientLight->mp_transform->SetWorldPosition(pos);
	}

	static bool activated = false;

	if (Input::IsKeyDown('O'))
	{
		AudioManager::PlaySound("Oof", 1.f, {0, 0, 2}, true);
	}
}

void TestScene::End()
{
}

void TestScene::LoadTextures()
{
	APP->LoadTexture(L"wall.dds", (int)TagTexture::_Wall, true);
	APP->LoadTexture(L"carrelage.dds", (int)TagTexture::_Floor, true);
}

void TestScene::CreateFloors()
{
	const int halfR = m_rows / 2;
	const int halfC = m_cols / 2;

	Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_mesh->BuildBox({ m_size, 1, m_size }, { 1, 1, 1, 1 });
	p_mesh->SetTexture((int)TagTexture::_Floor);

	for (int row = -halfR; row < halfR + 1; row++)
	{
		for (int col = -halfC; col < halfC + 1; col++)
		{
			for (int height = -1; height < 2; height += 2)
			{
				GameObject* p_floor = CreateGameObject<GameObject>();
				{
					MeshRendererComponent meshComp;
					meshComp.SetMeshInstance(p_mesh);
					p_floor->AddComponent(meshComp);

					p_floor->AddBoxCollider((int)TagCollision::_Decor);

					XMFLOAT3 pos = { row * m_size, height * m_size * 0.5f, col * m_size };
					p_floor->mp_transform->SetWorldPosition(pos);

					PhysicComponent pc;
					pc.m_useGravity = false;
					pc.m_isKinematic = true;

					p_floor->AddComponent(pc);
				}

				p_floor->SetTag((int)TagObject::_Floor);
			}
		}
	}
}

void TestScene::CreateEdges()
{
	const int halfR = m_rows / 2;
	const int halfC = m_cols / 2;

	Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_mesh->BuildBox({ m_size, m_size, 0.1f }, { 1, 1, 1, 1 });
	p_mesh->SetTexture((int)TagTexture::_Wall);

	// Front / Behind
	for (int row = -halfR; row <= halfR; row++)
	{
		for (int side = -1; side <= 1; side += 2)
		{
			GameObject* p_wall = CreateGameObject<GameObject>();

			MeshRendererComponent meshComp;
			meshComp.CreateMeshInstance();
			meshComp.SetMeshInstance(p_mesh);
			p_wall->AddComponent(meshComp);

			BoxColliderComponent bc;
			bc.m_collisionTag = (int)TagCollision::_Decor;

			p_wall->AddComponent(bc);

			PhysicComponent pc;
			pc.m_useGravity = false;
			pc.m_isKinematic = true;

			p_wall->AddComponent(pc);

			float z = (halfC * m_size + m_size * 0.5f) * side;

			XMFLOAT3 pos = { row * m_size, 0, z };
			p_wall->mp_transform->SetWorldPosition(pos);
		}
	}

	// Left Right
	for (int col = -halfC; col <= halfC; col++)
	{
		for (int side = -1; side <= 1; side += 2)
		{
			GameObject* p_wall = CreateGameObject<GameObject>();

			MeshRendererComponent meshComp;
			meshComp.CreateMeshInstance();
			meshComp.SetMeshInstance(p_mesh);
			p_wall->AddComponent(meshComp);

			BoxColliderComponent bc;
			bc.m_collisionTag = (int)TagCollision::_Decor;

			PhysicComponent pc;
			pc.m_useGravity = false;
			pc.m_isKinematic = true;

			p_wall->AddComponent(pc);

			p_wall->AddComponent(bc);

			float x = (halfR * m_size + m_size * 0.5f) * side;

			XMFLOAT3 pos = { x, 0, col * m_size };

			p_wall->mp_transform->SetWorldYPR(-XM_PIDIV2, 0, 0);
			p_wall->mp_transform->SetWorldPosition(pos);
		}
	}
}

void TestScene::CreateWalls()
{
	const int halfR = m_rows / 2;
	const int halfC = m_cols / 2;

	float density = 0.4f; //PROBA

	Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_mesh->BuildBox({ m_size, m_size, 0.1f }, { 1,1,1,1 });
	p_mesh->SetTexture((int)TagTexture::_Wall);

	for (int row = -halfR; row <= halfR; row++)
	{
		for (int col = -halfC; col <= halfC; col++)
		{
			float x = row * m_size;
			float z = col * m_size;

			if (Rng::Float(0.f, 1.f) <= density)
			{
				GameObject* wall = CreateGameObject<GameObject>();

				MeshRendererComponent meshComp;
				meshComp.SetMeshInstance(p_mesh);
				wall->AddComponent(meshComp);

				BoxColliderComponent bc;
				bc.m_collisionTag = (int)TagCollision::_Decor;

				wall->AddComponent(bc);

				PhysicComponent pc;
				pc.m_useGravity = false;
				pc.m_isKinematic = true;

				wall->AddComponent(pc);

				XMFLOAT3 pos = { x + m_size * 0.5f, 0, z };

				wall->mp_transform->SetWorldYPR(XM_PIDIV2, 0, 0);

				wall->mp_transform->SetWorldPosition(pos);
			}

			if (Rng::Float(0.f, 1.f) <= density)
			{
				GameObject* wall = CreateGameObject<GameObject>();

				MeshRendererComponent meshComp;
				meshComp.CreateMeshInstance();
				meshComp.SetMeshInstance(p_mesh);
				wall->AddComponent(meshComp);

				BoxColliderComponent bc;
				bc.m_collisionTag = (int)TagCollision::_Decor;

				wall->AddComponent(bc);

				PhysicComponent pc;
				pc.m_useGravity = false;
				pc.m_isKinematic = true;

				wall->AddComponent(pc);

				XMFLOAT3 pos = { x, 0, z + m_size * 0.5f };

				wall->mp_transform->SetWorldPosition(pos);
			}
		}
	}
}

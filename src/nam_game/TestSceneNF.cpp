#include "pch.h"
#include "TestSceneNF.h"

#include <Audio/miniaudio.h>

#include "BlenderSceneCustom.h"

#include "Chunk.h"
#include "Room.h"

#include "InteractComponent.h"

void TestSceneNF::Init()
{
	float intensity = 0.f;
	APP->SetAmbientLightColor({ intensity, intensity, intensity });

	/*Light* p_sun = LIGHT_MANAGER.CreateLight();
	p_sun->SetToDirectionalLight(1.f, { 0, -1, 0 }, { 1, 1, 1 });*/

	LoadTextures();

	AudioManager::LoadSound("Vine", "../../res/Sfx/vineboom.ogg", 1.f);
	AudioManager::LoadSound("Oof", "../../res/Sfx/Oof.mp3", 1.f);

	AudioManager::LoadMusic("Windfall", "../../res/Musics/Windfall.mp3");
	AudioManager::LoadMusic("SkyHigh", "../../res/Musics/Skyhigh.mp3");

	AudioManager::PlayMusic("SkyHigh", 0.15f, true, true);

	MATERIAL_MANAGER.CreateMaterial((int)TagMaterial::_METAL, 0.f, 0.5f);
	MATERIAL_MANAGER.CreateMaterial((int)TagMaterial::_MONSTER, 0.f, 0.f, { 1, 1, 1 });
}

void TestSceneNF::Start()
{
	mp_player = CreateGameObject<Player>();
	mp_player->mp_transform->SetWorldPosition({ 0, 1, 0 });

	mp_monster = CreateGameObject<Monster>();
	mp_monster->mp_transform->SetWorldPosition({ 10, 1, 0 });

	GameObject* p_test = CreateGameObject<GameObject>();
	{
		p_test->m_name = "Dummy";

		MeshRendererComponent meshComp;
		Mesh* p_mesh = meshComp.CreateMeshInstance();
		p_mesh->LoadGlb(L"../../res/Assets/Dummy/dummy.glb");
		p_mesh->SetColor({ 1, 0.75f, 0.5f, 1 });
		p_mesh->SetToDynamic(65'335, 3 * 65'335);
		p_test->AddComponent(meshComp);

		p_test->mp_transform->SetWorldPosition({ 1.5f, 0.25f, 0 });
		p_test->mp_transform->SetWorldScale({ 0.25, 0.25, 0.25 });
		p_test->mp_transform->SetWorldYPR({ -XM_PIDIV2, 0, 0 });
		p_test->AddBoxCollider();
	}

	//mp_noise = CreateGameObject<NoiseObject>();
	//{
	//	MeshRendererComponent meshComp;
	//	Mesh* p_mesh = meshComp.CreateMeshInstance();
	//	p_mesh->BuildIcoSphere(0.25f, 5, { 1, 0.75f, 0, 1 });
	//	mp_noise->AddComponent(meshComp);
	//
	//	mp_noise->mp_transform->SetWorldPosition({ 3.f, 1.f, 0 });
	//	mp_noise->AddSphereCollider();

	//	mp_noise->SetNoiseComponent("Oof", 1.f, 100.f);

	//	PhysicComponent pc;
	//	pc.m_mass = 1.;
	//	pc.m_bounciness = 0.f;
	//	//pc.AddImpulse({ Rng::Float(0, 10), Rng::Float(0, 10) , Rng::Float(0, 10) });
	//	mp_noise->AddComponent(pc);
	//}

	GameObject* object = CreateGameObject<GameObject>();
	{
		MeshRendererComponent ObjectMeshComp;
		Mesh* p_objectMesh = ObjectMeshComp.CreateMeshInstance();
		p_objectMesh->BuildBox({ 1, 1, 1 }, { 1, 1, 1, 1 });
		p_objectMesh->SetTexture((int)TagTexture::_Floor);
		p_objectMesh->SetToDynamic(100, 300);
		object->AddComponent(ObjectMeshComp);

		object->SetTag((int)TagObject::_WallPaper);

		object->AddBoxCollider();

		object->mp_transform->SetWorldPosition({ 3,1,0 });
		InteractComponent ic;
		ic.InitInteract(InteractionType::count);
		object->AddComponent(ic);

	}

	GameObject* p_floor = CreateGameObject<GameObject>();
	{
		Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
		p_mesh->BuildBox({ 50, 10.f, 50 }, { 1, 1, 1, 1 });
		p_mesh->SetTexture((int)TagTexture::_Floor);

		MeshRendererComponent meshComp;
		meshComp.SetMeshInstance(p_mesh);

		p_floor->AddComponent(meshComp);
		p_floor->AddBoxCollider((int)TagCollision::_Decor);

		PhysicComponent pc;
		pc.m_useGravity = false;
		pc.m_isKinematic = true;

		p_floor->AddComponent(pc);

		XMFLOAT3 pos = { 0, 10, 0 };
		p_floor->mp_transform->SetWorldPosition(pos);
		p_floor->SetTag((int)TagObject::_Floor);
	}

	Door* p_door = CreateGameObject<Door>();
	p_door->SetProperties({ 0.5f, 2, 0.1f }, true, true, XM_PIDIV2, 1.f);
	p_door->mp_transform->SetWorldPosition({ 1, 1, 0 });
	p_door->mp_transform->SetWorldYPR({ XM_PIDIV2, 0, 0 });

	//GameObject* p_text2 = CreateGameObject<GameObject>();
	//{
	//	TextRendererComponent textComp;
	//	Text* t = textComp.CreateTextInstance();
	//	t->SetDatas({ 36, 36 }, { 1, 1, 1, 1 }, (int)TagTexture::_FontSen, "Sen");
	//	t->SetText("Yo la team :3 imagine\nle jeu il fait pas peur 666\nbouuUuUh");

	//	t->MakeRainbowVertices();
	//	p_text2->AddComponent(textComp);

	//	p_text2->mp_transform->SetWorldPosition({ 500, 200, 0 });
	//}

	CreateTestChunks();

	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void TestSceneNF::Update()
{
	if (Input::IsKey('A'))
		CHRONO.SetTimeWarp(4.f);
	else
		CHRONO.SetTimeWarp(1.f);

	if (Input::IsKeyDown('R'))
	{
		mp_noise->SetActive(true);
		mp_monster->SetSeek(false);
	}

	if (Input::IsKeyDown('T'))
	{
		int rdm = Rng::Int(0, m_chunks[0]->GetRoomsCount() - 1);

		m_chunks[0]->ToggleRoom(rdm);
	}
}

void TestSceneNF::End()
{
}

void TestSceneNF::LoadTextures()
{
	APP->LoadTexture(L"wall.dds", (int)TagTexture::_Wall, true);
	APP->LoadTexture(L"carrelage.dds", (int)TagTexture::_Floor, true);
	APP->LoadTexture(L"wood.dds", (int)TagTexture::_Wood, true);

	APP->LoadTexture(L"../../res/Sprites/sprintBar.dds", (int)TagTexture::_SprintBar, false);
	APP->LoadTexture(L"../../res/Sprites/battery.dds", (int)TagTexture::_BatteryCharge, false);

	APP->LoadTexture(L"../../res/Font Sheets/sen.dds", (int)TagTexture::_FontSen, false);
}

void TestSceneNF::CreateFloors()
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

					PhysicComponent pc;
					pc.m_useGravity = false;
					pc.m_isKinematic = true;

					p_floor->AddComponent(pc);

					XMFLOAT3 pos = { row * m_size, height * 4.f, col * m_size };
					p_floor->mp_transform->SetWorldPosition(pos);
				}

				p_floor->SetTag((int)TagObject::_Floor);
			}
		}
	}
}

void TestSceneNF::CreateEdges()
{
	const int halfR = m_rows / 2;
	const int halfC = m_cols / 2;

	Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_mesh->BuildBox({ m_size, m_size * m_cols, 0.25f }, { 1, 1, 1, 1 });
	p_mesh->SetTexture((int)TagTexture::_Wall);

	// Front / Behind
	for (int row = -halfR; row <= halfR; row++)
	{
		for (int side = -1; side <= 1; side += 2)
		{
			GameObject* p_wall = CreateGameObject<GameObject>();

			MeshRendererComponent meshComp;
			meshComp.SetMeshInstance(p_mesh);
			p_wall->AddComponent(meshComp);
			p_wall->SetTag((int)TagObject::_WallPaper);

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
			meshComp.SetMeshInstance(p_mesh);
			p_wall->AddComponent(meshComp);
			p_wall->SetTag((int)TagObject::_WallPaper);

			BoxColliderComponent bc;
			bc.m_collisionTag = (int)TagCollision::_Decor;

			p_wall->AddComponent(bc);

			PhysicComponent pc;
			pc.m_useGravity = false;
			pc.m_isKinematic = true;

			p_wall->AddComponent(pc);

			float x = (halfR * m_size + m_size * 0.5f) * side;

			XMFLOAT3 pos = { x, 0, col * m_size };

			p_wall->mp_transform->SetWorldYPR(-XM_PIDIV2, 0, 0);
			p_wall->mp_transform->SetWorldPosition(pos);
		}
	}
}

void TestSceneNF::CreateWalls()
{
	const int halfR = m_rows / 2;
	const int halfC = m_cols / 2;

	float density = 0.5f; //PROBA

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
				GameObject* p_wall = CreateGameObject<GameObject>();

				MeshRendererComponent meshComp;
				meshComp.SetMeshInstance(p_mesh);
				p_wall->AddComponent(meshComp);

				p_wall->SetTag((int)TagObject::_WallIsolate);

				BoxColliderComponent bc;
				bc.m_collisionTag = (int)TagCollision::_Decor;
				p_wall->AddComponent(bc);

				PhysicComponent pc;
				pc.m_useGravity = false;
				pc.m_isKinematic = false;

				p_wall->AddComponent(pc);

				XMFLOAT3 pos = { x + m_size * 0.5f, 0, z };

				p_wall->mp_transform->SetWorldYPR(XM_PIDIV2, 0, 0);

				p_wall->mp_transform->SetWorldPosition(pos);
			}

			if (Rng::Float(0.f, 1.f) <= density)
			{
				GameObject* p_wall = CreateGameObject<GameObject>();

				MeshRendererComponent meshComp;
				meshComp.SetMeshInstance(p_mesh);
				p_wall->AddComponent(meshComp);

				p_wall->SetTag((int)TagObject::_WallIsolate);

				BoxColliderComponent bc;
				bc.m_collisionTag = (int)TagCollision::_Decor;
				p_wall->AddComponent(bc);

				PhysicComponent pc;
				pc.m_useGravity = false;
				pc.m_isKinematic = false;

				p_wall->AddComponent(pc);

				XMFLOAT3 pos = { x, 0, z + m_size * 0.5f };

				p_wall->mp_transform->SetWorldPosition(pos);
			}
		}
	}
}

void TestSceneNF::CreateTestChunks()
{
	float roomSize = 10.f;

	Chunk* c1 = new Chunk(this);
	m_chunks[0] = c1;

	BlenderSceneCustom::Load(L"../../res/Blender/scene_test.json", (size)TagScene::_Main, L"../../res/Blender/Textures/", c1);
}

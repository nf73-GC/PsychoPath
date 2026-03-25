#include "pch.h"
#include "TestSceneTeddy.h"
#include "InteractComponent.h"

void TestSceneTeddy::Init()
{
	LoadTexture();
	mp_player = CreateGameObject<Player>();
	mp_player->mp_transform->SetWorldPosition({ 0, 1, 0 });

	mp_cam = CreateGameObject<Camera>();
	{
		mp_cam->SetTarget(mp_player);
	}

	Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_mesh->BuildBox({ 5, 1, 5 }, { 1, 1, 1, 1 });
	p_mesh->SetTexture((int)TagTexture::_Floor);


	Mesh* p_objectMesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_objectMesh->BuildBox({ 1, 1, 1 }, { 1, 1, 1, 1 });
	p_objectMesh->SetTexture((int)TagTexture::_Floor);

	mp_object = CreateGameObject<GameObject>();

	MeshRendererComponent ObjectMeshComp;
	ObjectMeshComp.SetMeshInstance(p_objectMesh);
	mp_object->AddComponent(ObjectMeshComp);
	mp_object->SetTag((int)TagObject::_WallPaper);

	BoxColliderComponent objbc;
	objbc.m_collisionTag = (int)TagCollision::_Decor;

	mp_object->AddComponent(objbc);


	mp_object->mp_transform->SetWorldPosition({ 0,1,1 });
	mp_object->AddComponent<InteractComponent>(InteractComponent());

	GameObject* pFloor = CreateGameObject<GameObject>();
	pFloor->mp_transform->SetWorldScale({ 5,1,5 });
	pFloor->mp_transform->SetWorldPosition({ 0,0,0 });

	MeshRendererComponent FloorMeshComp;
	FloorMeshComp.SetMeshInstance(p_mesh);
	pFloor->AddComponent(FloorMeshComp);
	pFloor->SetTag((int)TagObject::_WallPaper);

	BoxColliderComponent floorbc;
	floorbc.m_collisionTag = (int)TagCollision::_Decor;

	pFloor->AddComponent(floorbc);


	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void TestSceneTeddy::Start()
{
}

void TestSceneTeddy::Update()
{
}

void TestSceneTeddy::End()
{
}

void TestSceneTeddy::LoadTexture()
{
	APP->LoadTexture(L"wall.dds", (int)TagTexture::_Wall, true);
	APP->LoadTexture(L"carrelage.dds", (int)TagTexture::_Floor, true);
	APP->LoadTexture(L"wood.dds", (int)TagTexture::_Wood, true);
}

#include "pch.h"
#include "TestSceneTeddy.h"
#include "InteractComponent.h"

void TestSceneTeddy::Init()
{
	APP->SetAmbientLightColor({ 1, 1, 1 });

	LoadTextures();
	mp_player = CreateGameObject<Player>();
	mp_player->mp_transform->SetWorldPosition({ 0, 5, 0 });

	Mesh* p_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_mesh->BuildBox({ 5, 1, 5 }, { 1, 1, 1, 1 });
	p_mesh->SetTexture((int)TagTexture::_Floor);


	Mesh* p_objectMesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_objectMesh->BuildBox({ 1, 1, 1 }, { 1, 1, 1, 1 });
	p_objectMesh->SetTexture((int)TagTexture::_Floor);

	GameObject* object = CreateGameObject<GameObject>();

	MeshRendererComponent ObjectMeshComp;
	ObjectMeshComp.SetMeshInstance(p_objectMesh);
	object->AddComponent(ObjectMeshComp);
	object->SetTag((int)TagObject::_WallPaper);
	object->m_name = "cube";
	object->AddBoxCollider();

	object->mp_transform->SetWorldPosition({ 0,1,0 });
	InteractComponent ic; 
	ic.InitInteract(InteractionType::Inventory);
	object->AddComponent(ic);

	GameObject* pFloor = CreateGameObject<GameObject>();
	pFloor->mp_transform->SetWorldScale({ 5,1,5 });
	pFloor->mp_transform->SetWorldPosition({ 0,0,0 });

	MeshRendererComponent FloorMeshComp;
	FloorMeshComp.SetMeshInstance(p_mesh);
	pFloor->AddComponent(FloorMeshComp);
	pFloor->SetTag((int)TagObject::_Floor);

	pFloor->AddBoxCollider((int)TagCollision::_Decor);

	PhysicComponent floorPC;
	floorPC.m_isKinematic = true;
	floorPC.m_useGravity = false;

	pFloor->AddComponent(floorPC);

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

void TestSceneTeddy::LoadTextures()
{
	APP->LoadTexture(L"wall.dds", (int)TagTexture::_Wall, true);
	APP->LoadTexture(L"carrelage.dds", (int)TagTexture::_Floor, true);
	APP->LoadTexture(L"wood.dds", (int)TagTexture::_Wood, true);

	APP->LoadTexture(L"../../res/Font Sheets/sen.dds", (int)TagTexture::_FontSen, false);
}

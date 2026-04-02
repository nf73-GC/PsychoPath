#include "pch.h"
#include "TestSceneTeddy.h"
#include "InteractComponent.h"

#include "BlenderSceneCustom.h"

#include "Chunk.h"
#include "Room.h"
#include "PathFinding.h"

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

	CreateGridChunks();

	GameObject* object = CreateGameObject<GameObject>();

	MeshRendererComponent ObjectMeshComp;
	ObjectMeshComp.SetMeshInstance(p_objectMesh);
	object->AddComponent(ObjectMeshComp);
	object->SetTag((int)TagObject::_WallPaper);
	object->m_name = "cube";
	object->AddBoxCollider();

	object->mp_transform->SetWorldPosition({ 9,2,0 });

	InteractComponent ic;
	ic.InitInteract(InteractionType::Inventory);
	object->AddComponent(ic);

	PathFindingComponent pc;
	pc.InitPathfinding(m_Grid, 1);
	XMFLOAT3 position = pc.SetStartPosition(0, 36, 0);
	object->mp_transform->SetWorldPosition({ position.x,1,position .z});
	object->AddComponent(pc);
	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void TestSceneTeddy::Start()
{

}

void TestSceneTeddy::Update()
{

	if (Input::IsKeyDown('P'))
	{
		Print("x : ", mp_player->mp_transform->GetWorldPosition().x, " z : ", mp_player->mp_transform->GetWorldPosition().z);
	}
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

void TestSceneTeddy::CreateGridChunks()
{
	float roomSize = 10.f;

	Chunk* c1 = new Chunk(this);
	m_chunks.push_back(c1);

	BlenderSceneCustom::Load(L"../../res/Blender/scene_test.json", (size)TagScene::_Main, L"../../res/Blender/Textures/", c1);

	float scaleNode = 0.5f;
	float halfScaleNode = scaleNode * 0.5f;

	XMFLOAT3 chunkMin = c1->GetchunkMinIndex();
	XMFLOAT3 chunkMax = c1->GetchunkMaxIndex();

	float sizeX = chunkMax.x - chunkMin.x;
	float sizeZ = chunkMax.z - chunkMin.z;

	int nodeAmountX = sizeX / scaleNode;
	int nodeAmountZ = sizeZ / scaleNode;

	Vector <GameObject*> chunkObjects;
		for (auto& room : c1->GetAllRooms())
		{
			for (GameObject* go : room.second->GetGameObjects())
			{
				if (!go->IsTag((int)TagObject::_Floor))
					continue;

				chunkObjects.push_back(go);
			}
		}

		XMFLOAT3 position = { chunkMin.x + halfScaleNode, 0, chunkMin.z + halfScaleNode };

		Vector<Vector<std::pair<char, XMFLOAT3>>> grid;


		for (int x = 0; x < nodeAmountX; x++)
		{
			Vector<std::pair<char, XMFLOAT3>> col;

			position.x = chunkMin.x + halfScaleNode + x * scaleNode;

			for (int z = 0; z < nodeAmountZ; z++)
			{
				std::pair<char, XMFLOAT3> row;

				position.z = chunkMin.z + halfScaleNode + z * scaleNode;

				DirectX::BoundingBox box;
				box.Extents = { halfScaleNode, 2.f, halfScaleNode };
				box.Center = position;

				bool found = false;

				for (GameObject* go : chunkObjects)
				{
					Mesh* p_mesh = go->GetComponent<MeshRendererComponent>().mp_mesh;

					XMFLOAT3 goPos = go->mp_transform->GetWorldPosition();
					XMVECTOR goPosV = XMLoadFloat3(&goPos);

					XMVECTOR extentsV = (XMLoadFloat3(&p_mesh->m_maxBounds) - XMLoadFloat3(&p_mesh->m_minBounds)) * 0.5f;
					XMFLOAT3 goExtents = {};
					XMStoreFloat3(&goExtents, extentsV);

					DirectX::BoundingBox goBox;
					goBox.Center = goPos;
					goBox.Extents = goExtents;

					auto result = box.Intersects(goBox);

					if (result == true)
					{
						found = true;
						break;
					}
				}

				if (found)
				{
					std::cout << "[ ]";
					row.first = ' ';

					row.second = position;
				}
				else
				{
					std::cout << "[*]";
					row.first = '*';
					row.second = position;
				}
				col.push_back(row);

			}
			grid.push_back(col);
			std::cout << std::endl;
		}
		//system("pause");
		InitGridAndCheckPoint(grid);
}

void TestSceneTeddy::InitGridAndCheckPoint(Vector<Vector<std::pair<char, XMFLOAT3>>>& grid)
{
	m_Grid = new Grid;

	m_Grid->InitGrid(grid);

	if (m_Grid->GetNode(0, 0, 26)->m_isWalkable )
		m_Grid->GetNode(0, 0, 26)->m_isACheckPoint = true;
	if (m_Grid->GetNode(0, 14, 68)->m_isWalkable)
		m_Grid->GetNode(0, 14, 68)->m_isACheckPoint = true;
	if (m_Grid->GetNode(0, 36, 12)->m_isWalkable)
		m_Grid->GetNode(0, 36, 12)->m_isACheckPoint = true;
}

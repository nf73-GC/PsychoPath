#include "pch.h"
#include "TestSceneTeddy.h"
#include "InteractComponent.h"

#include "BlenderSceneCustom.h"

#include "Chunk.h"
#include "Room.h"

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

	object->mp_transform->SetWorldPosition({ 9,2,0 });
	InteractComponent ic; 
	ic.InitInteract(InteractionType::Inventory);
	object->AddComponent(ic);
	
	CreateGridChunks();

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

		float scaleNode = 1.0f;

		float sizeX = c1->GetchunkMaxIndex().x - c1->GetchunkMinIndex().x;
		float sizeZ = c1->GetchunkMaxIndex().z - c1->GetchunkMinIndex().z;

		int indexX = sizeX / scaleNode;
		int indexZ = sizeZ / scaleNode;

		float halfScaleNode = scaleNode * 0.5f;
		DirectX::BoundingBox box;

		box.Extents = { halfScaleNode,10,halfScaleNode };

		Vector <GameObject*> chunkObjects;

		Vector<Vector<std::pair<char, XMFLOAT3>>> grid;

		for (auto& room : c1->GetAllRooms())
		{
			for (GameObject* go : room.second->GetGameObjects())
			{
				if (!go->HasComponent<BoxColliderComponent>())
					continue;
				if (!go->IsTag((int)TagObject::_Floor))
					continue;
				chunkObjects.push_back(go);
			}
		}
		XMFLOAT3 position = { c1->GetchunkMinIndex().x + halfScaleNode,1, c1->GetchunkMinIndex().z + halfScaleNode };


		for (int i = 0; i < indexX; i++)
		{
			Vector<std::pair<char, XMFLOAT3>> col;

			for (int j = 0; j < indexZ; j++)
			{
				std::pair<char, XMFLOAT3> row;

				box.Center = position;

				bool found = false;

				for (GameObject* go : chunkObjects)
				{
					if (box.Intersects(go->GetComponent<BoxColliderComponent>().m_box))
					{
						found = true;
						Print("position de la box : x : " , go->GetComponent<BoxColliderComponent>().m_box.Center.x," z : " , go->GetComponent<BoxColliderComponent>().m_box.Center.z);
						break;
					}
					else
						continue;
				}
				if (found)
				{
					row.first = ' ';
					row.second = position;
				}
				else
				{
					row.first = '*';
					row.second = position;
				}

				col.push_back(row);

				position.z += scaleNode;
			}

			grid.push_back(col);

			position.z = c1->GetchunkMinIndex().z + halfScaleNode;
			position.x += scaleNode;
		}
		
}

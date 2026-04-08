#include "pch.h"
#include "TestSceneNF.h"

#include <Audio/miniaudio.h>

#include "BlenderSceneCustom.h"

#include "Chunk.h"
#include "Room.h"

#include "InteractComponent.h"
#include "SaveManager.h"

#include "Collectible.h"

#include "Battery.h"

void TestSceneNF::Init()
{
	LoadAssets();

	AudioManager::LoadSound("Vine", "../../res/Sfx/vineboom.ogg", 1.f);
	AudioManager::LoadSound("Oof", "../../res/Sfx/Oof.mp3", 1.f);

	AudioManager::LoadMusic("Windfall", "../../res/Musics/Windfall.mp3");
	AudioManager::LoadMusic("SkyHigh", "../../res/Musics/Skyhigh.mp3");

	MATERIAL_MANAGER.CreateMaterial((int)TagMaterial::_METAL, 0.f, 0.5f);
	MATERIAL_MANAGER.CreateMaterial((int)TagMaterial::_MONSTER, 0.f, 0.f, { 1, 1, 1 });

	mp_player = CreateGameObject<Player>();
	mp_player->mp_transform->SetWorldPosition({ 0, 1, 0 });

	mp_monster = CreateGameObject<Monster>();
	mp_monster->mp_transform->SetWorldPosition({ 10, 1, 0 });

	/*mp_noise = CreateGameObject<NoiseObject>();
	{
		MeshRendererComponent meshComp;
		Mesh* p_mesh = meshComp.CreateMeshInstance();
		p_mesh->BuildIcoSphere(0.25f, 5, { 1, 0.75f, 0, 1 });
		mp_noise->AddComponent(meshComp);

		mp_noise->mp_transform->SetWorldPosition({ 3.f, 1.f, 0 });
		mp_noise->AddSphereCollider();

		mp_noise->SetNoiseComponent("Oof", 2.f, 15.f);
	}*/

	{
		Collectible* o = CreateGameObject<Collectible>();

		MeshRendererComponent meshComp;
		Mesh* p_mesh = meshComp.CreateMeshInstance();
		p_mesh->BuildIcoSphere(0.25f, 4, { 0, 1, 1, 1 });
		p_mesh->SetTexture((int)TagTexture::_Wood);
		o->AddComponent(meshComp);
		o->SetProperties(ItemListName::Blue_Key, ItemListDesc::Blue_Key, false);

		o->mp_transform->SetWorldPosition({ 3, 1, 0 });
	}

	{
		Battery* b = CreateGameObject<Battery>();

		MeshRendererComponent meshComp;
		Mesh* p_mesh = meshComp.CreateMeshInstance();
		p_mesh->BuildCylinder(0.25f, 20 , 0.5f, { 1, 0, 0, 1 });
		p_mesh->SetTexture((int)TagTexture::_Wood);
		b->AddComponent(meshComp);

		b->mp_transform->SetWorldPosition({6, 1, 0 });
	}
	{
		Collectible* o = CreateGameObject<Collectible>();

		MeshRendererComponent meshComp;
		Mesh* p_mesh = meshComp.CreateMeshInstance();
		p_mesh->BuildIcoSphere(0.25f, 4, { 1, 0, 0, 1 });
		p_mesh->SetTexture((int)TagTexture::_Wood);
		o->AddComponent(meshComp);
		o->SetProperties(ItemListName::Red_Key, ItemListDesc::Red_Key, false);

		o->mp_transform->SetWorldPosition({ 2, 1, 0 });
	}

	Door* p_door = CreateGameObject<Door>();
	p_door->SetTag((int)TagObject::_Door_Closed);
	p_door->SetProperties({ 0.5f, 2, 0.1f }, true, true, XM_PIDIV2, 1.f, false);
	p_door->mp_transform->SetWorldPosition({ 14.f, 1, 5 });
	p_door->mp_transform->SetWorldYPR({ 0, 0, 0 });

	p_door->AddComponent<InteractComponent>(InteractComponent());
	InteractComponent& ic = p_door->GetComponent<InteractComponent>();
	ic.m_indicator = "x";
	ic.m_indicatorColor = { 1, 0, 0, 0.75f };
	ic.InitInteract([this, p_door, &ic]()
		{
			if(mp_player->GetInventory().HasItem(ItemListName::Blue_Key))
			{
				ic.m_indicator = "o";
				ic.m_indicatorColor = ic.m_defaultColor;
				mp_player->GetInventory().UseItem(ItemListName::Blue_Key);
				p_door->CanOpen(true);
			}

			p_door->ToggleDoor();
		});

	CreateTestChunks();
}

void TestSceneNF::Start()
{
	float intensity = 0.f;
	APP->SetAmbientLightColor({ intensity, intensity, intensity });

	AudioManager::PlayMusic("Ambient2", 1.f, true, true);

	//XMFLOAT3 pos = SaveManager::GetDatas().playerPos;

	//Proto
	//mp_player->mp_transform->SetWorldPosition({ 3.f, 1, 0 });

	//Final
	mp_player->mp_transform->SetWorldPosition({ 15.f, 1, 0 });

	mp_monster->mp_transform->SetWorldPosition({ 0, 1, 0 });

	StartGameObjects();
	SetActiveAllGameObjects(true);
}

void TestSceneNF::Update()
{
	SaveManager::UpdateDisplay(CHRONO.GetScaledDeltaTime());

	if (Input::IsKeyDown('P'))
	{
		SaveManager::SaveDatasInFile();
	}

	if (Input::IsKeyDown('T'))
	{
		int rdm = Rng::Int(0, (int)m_chunks[0]->GetRoomsCount() - 1);

		m_chunks[0]->ToggleRoom(rdm);
	}
}

void TestSceneNF::End()
{
	AudioManager::StopCurrentMusic();
}

void TestSceneNF::LoadAssets()
{
	APP->LoadTexture(L"wall.dds", (int)TagTexture::_Wall, true);
	APP->LoadTexture(L"carrelage.dds", (int)TagTexture::_Floor, true);
	APP->LoadTexture(L"wood.dds", (int)TagTexture::_Wood, true);

	APP->LoadTexture(L"../../res/Sprites/sprintBar.dds", (int)TagTexture::_SprintBar, false);
	APP->LoadTexture(L"../../res/Sprites/battery.dds", (int)TagTexture::_BatteryCharge, false);

	AudioManager::LoadMusic("Seeking", "../../res/Musics/seeking.wav", 0.4f);
	AudioManager::LoadMusic("Ambient2", "../../res/Musics/ambient2.wav", 0.3f);

	AudioManager::LoadSound("Flashlight", "../../res/Sfx/flashlight.wav", 1.5f);
	AudioManager::LoadSound("FlashReload", "../../res/Sfx/flash_reload.wav", 0.5f);

	AudioManager::LoadSound("Run", "../../res/Sfx/run.wav", 1.f);
	AudioManager::LoadSound("Walk", "../../res/Sfx/walk.wav", 0.75f);

	AudioManager::LoadSound("Jumpscare2", "../../res/Sfx/jumpscare2.wav", 1.f);
	AudioManager::LoadSound("Laughs", "../../res/Sfx/laughs.wav", 4.f);
}

void TestSceneNF::CreateTestChunks()
{
	float roomSize = 10.f;

	Chunk* c1 = new Chunk(this);
	m_chunks[0] = c1;

	//Proto
	BlenderSceneCustom::Load(L"../../res/Blender/scene_testFlow.json", (size)TagScene::_Main, L"../../res/Blender/Textures/", c1);

	//Final
	//BlenderSceneCustom::Load(L"../../res/Blender/FinalScene/scene_test.json", (size)TagScene::_Main, L"../../res/Blender/FinalScene/Textures/", c1);
}
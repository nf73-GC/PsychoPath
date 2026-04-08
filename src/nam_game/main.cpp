#include "pch.h"
#include "main.h"
#include <Components.h>
#include <Systems.h>

#include "TestScene.h"
#include <PathFindingSystem.h>
#include "InteractorSystem.h"

#include "PathFindTestScene.h"

#include "TestSceneNF.h"
#include "TestSceneTeddy.h"
#include "TestSceneLilian.h"
#include "MenuScene.h"
#include "GameOverScene.h"
#include "OptionsScene.h"
#include "PauseScene.h"
#include "InventoryScene.h"
#include "EndCreditsScene.h"

#include "MonsterEscapeScene.h"

#include "SaveManager.h"

using namespace nam;

inline void LoadFontSheets(App* p_app)
{
	FontManager::LoadFnt("Sen", "../../res/Font Sheets/sen.fnt");
	APP->LoadTexture(L"../../res/Font Sheets/sen.dds", (int)TagTexture::_FontSen, false);

	FontManager::LoadFnt("Spooky", "../../res/Font Sheets/spooky.fnt");
	APP->LoadTexture(L"../../res/Font Sheets/spooky.dds", (int)TagTexture::_FontSpooky, false);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR cmdLine, int cmdShow)
{
	App* app = App::Get(hInstance, 1280, 720);
	LoadFontSheets(app);

	SaveManager::GetDatasFromFile();
	SaveManager::GetPlaytimeFromFile();

	ColliderSystem* cs = ECS.AddSystem<ColliderSystem>();
	cs->AddRestriction((int)TagCollision::_Decor, (int)TagCollision::_Decor);

	NoiseSystem* ns = ECS.AddSystem<NoiseSystem>();
	ns->SetMonsterTag((int)TagObject::_Monster);

	ECS.AddSystem<PathFindingSystem>();

	SCENE_MANAGER.CreateScene<MenuScene>((int)TagScene::_MainMenu);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_MainMenu, true);

	SCENE_MANAGER.CreateScene<OptionsScene>((int)TagScene::_Options);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Options, false);

	SCENE_MANAGER.CreateScene<MonsterEscapeScene>((int)TagScene::_Main);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Main, false);

	SCENE_MANAGER.CreateScene<PauseScene>((int)TagScene::_Pause);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Pause, false);

	SCENE_MANAGER.CreateScene<InventoryScene>((int)TagScene::_Inventory);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Inventory, false);

	SCENE_MANAGER.CreateScene<GameOverScene>((int)TagScene::_GameOver);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_GameOver, false);

	SCENE_MANAGER.CreateScene<EndCreditsScene>((int)TagScene::_EndCreditsScene);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_EndCreditsScene, false);

	InteractorSystem* is = ECS.AddSystem<InteractorSystem>();
	is->InitTextInteract();

	app->Run();

	return 0;
}
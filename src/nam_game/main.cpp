#include "pch.h"
#include "main.h"
#include <Components.h>
#include <Systems.h>

#include "TestScene.h"
#include <PathFindingSystem.h>

#include "PathFindTestScene.h"

#include "TestSceneNF.h"

using namespace nam;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR cmdLine, int cmdShow)
{
	App* app = App::Get(hInstance, 1280, 720);

	FontManager::LoadFnt("Pusab", "../../src/nam_render/Font Sheets/pusab.dds");
	FontManager::LoadFnt("Sen", "../../res/Font Sheets/sen.fnt");

	/*Light* p_sun = LIGHT_MANAGER.CreateLight();
	p_sun->SetToDirectionalLight(1.f, { 1, -1, 0 }, { 1, 1, 1 });*/

	ColliderSystem* cs = ECS.AddSystem<ColliderSystem>();
	cs->AddRestriction((int)TagCollision::_Decor, (int)TagCollision::_Decor);

	NoiseSystem* ns = ECS.AddSystem<NoiseSystem>();
	ns->SetMonsterTag((int)TagObject::_Monster);

	//ECS.AddSystem<PathFindingSystem>();

	SCENE_MANAGER.CreateScene<TestSceneNF>((int)TagScene::_Main);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Main, true);
	app->Run();

	return 0;
}
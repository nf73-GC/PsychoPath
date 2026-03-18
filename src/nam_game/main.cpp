#include "pch.h"
#include "main.h"
#include <Components.h>
#include <Systems.h>

#include "TestScene.h"

using namespace nam;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR cmdLine, int cmdShow)
{
	App* app = App::Get(hInstance, 1280, 720);

	ColliderSystem* cs = ECS.AddSystem<ColliderSystem>();
	cs->AddRestriction((int)TagCollision::_Decor, (int)TagCollision::_Decor);

	/*Light* p_sun = LIGHT_MANAGER.CreateLight();
	p_sun->SetToDirectionalLight(1.f, { 0, -1, 0 }, { 1, 1, 1 });*/

	SCENE_MANAGER.CreateScene<TestScene>((int)TagScene::_Main);
	SCENE_MANAGER.SetActiveScene((int)TagScene::_Main, true);

	app->Run();

	return 0;
}
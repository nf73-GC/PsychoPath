#pragma once
#include <ContainerSequential.h>

namespace nam
{
	class GameObject;

	class BlenderSceneParser
	{
	public:
		static Vector<GameObject*> Load(std::wstring jsonFile, size tagScene, std::wstring textureFolder);
	};
}


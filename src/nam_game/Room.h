#pragma once
#include <GameObject.h>

#include <ContainerSequential.h>

namespace nam
{
	class Scene;
}

class Room
{
protected:
	Scene* mp_owner = nullptr;
	Vector<GameObject*> m_roomObjects;

	void UnLoad();

public:
	Room(Scene* p_owner);
	~Room();

	virtual void Load() = 0;
	virtual void Update() = 0;

	void Activate();
	void Desactivate();
};


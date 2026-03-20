#pragma once
#include <ContainerAssociative.h>

namespace nam
{
	class Scene;
}

class Room;

class Chunk
{
protected:
	Scene* mp_owner = nullptr;

	UnMap<size, Room*> m_rooms;

	void UnLoad();

public:
	Chunk(Scene* p_owner);
	~Chunk();

	virtual void Load() = 0;


	void ActivateRoom(size roomTag);
	void DesactivateRoom(size roomTag);
};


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

	virtual void Load() {};

	void AddRoom(size tag, Room* p_room);

	void ActivateRoom(size roomTag);
	void DesactivateRoom(size roomTag);

	void ToggleRoom(size roomTag);
};


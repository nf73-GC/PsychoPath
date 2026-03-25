#include "pch.h"
#include "Chunk.h"

#include "Room.h"

Chunk::Chunk(Scene* p_owner)
{
	mp_owner = p_owner;
}

Chunk::~Chunk()
{
	UnLoad();
}

void Chunk::UnLoad()
{
	for (auto& [tag, room] : m_rooms)
	{
		delete room;
	}

	m_rooms.clear();
}

Room* Chunk::AddRoom(size tag, Room* p_room)
{
	auto it = m_rooms.find(tag);

	if (it != m_rooms.end())
	{
		_ASSERT(false && "A Room has already this tag");
		return nullptr;
	}

	m_rooms[tag] = p_room;

	return p_room;
}

void Chunk::SetActive(bool state)
{
	for (auto& [key, room] : m_rooms)
	{
		state ? room->Activate() : room->Desactivate();
	}
}

void Chunk::ActivateRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
	{
		_ASSERT(false && "ActivateRoom() -> RoomTag not found !");
		return;
	}

	it->second->Activate();
}

void Chunk::DesactivateRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
	{
		_ASSERT(false && "DesactivateRoom() -> RoomTag not found !");
		return;
	}

	it->second->Desactivate();
}

void Chunk::ToggleRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
	{
		_ASSERT(false && "DesactivateRoom() -> RoomTag not found !");
		return;
	}

	Room* p_room = it->second;

	if (p_room->m_isActive)
		p_room->Desactivate();
	else
		p_room->Activate();
}

Room* Chunk::GetRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
		return nullptr;

	return it->second;
}

const size Chunk::GetRoomsCount() const
{
	return m_rooms.size();
}

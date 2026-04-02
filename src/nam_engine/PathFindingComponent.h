#pragma once
#include "PathFinding.h"

namespace nam
{
	struct TransformComponent;

	struct PathFindingComponent
	{
		Grid* mp_grid;
		int m_id = -1;

		Vector<Node*> m_path;
		Node* mp_position;
		Node* mp_posToGo;

		PathFinding m_pathfinder;
		bool m_isInPatrol;
		bool m_isPathFind;

		void InitPathfinding(Grid* grid,int id);
		void setPatrol(bool choice);

		void StartNewCheckpoint();
		XMFLOAT3& SetStartPosition(size_t floor, size_t col, size_t row);
		void SetPosition(size_t floor , size_t col ,size_t row);
		void GoToNextPath();
		bool SetNewPosition();
		bool IsArrived(TransformComponent& transform);
		void LookToCheckPoint(TransformComponent& transform);
	};
}

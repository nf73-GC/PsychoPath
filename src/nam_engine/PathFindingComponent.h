#pragma once
#include "PathFinding.h"

namespace nam
{
	struct TransformComponent;

	struct PathFindingComponent
	{
		Grid* m_Grid;
		int m_ID = -1;

		std::deque<Node*> m_Path;
		Node* m_CheckPoint;

		PathFinding m_Pathfinder;
		bool m_IsInPatrol;

		void InitPathfinding(Grid* grid,int id);
		void setPatrol(bool choice);

		void SetStartPosition(size_t floor, size_t col, size_t row);
		void SetCheckPoint(size_t floor , size_t col ,size_t row);

		bool IsArrived(TransformComponent& transform);
		void LookToCheckPoint(TransformComponent& transform);
		Node* GetCheckPoint();
	};
}

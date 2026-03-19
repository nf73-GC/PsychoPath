#pragma once
#include "PathFinding.h"

namespace nam
{
	struct TransformComponent;

	struct PathFindingComponent
	{
		Grid* m_Grid;
		int m_ID = -1;

		Vector<Node*> m_Path;
		Node* m_Position;
		Node* m_PosToGo;

		PathFinding m_Pathfinder;
		bool m_IsInPatrol;

		void InitPathfinding(Grid* grid,int id);
		void setPatrol(bool choice);

		void StartNewCheckpoint();
		void SetStartPosition(size_t floor, size_t col, size_t row);
		void SetPosition(size_t floor , size_t col ,size_t row);
		void GoToNextPath();
		bool SetNewPosition();
		bool IsArrived(TransformComponent& transform);
		void LookToCheckPoint(TransformComponent& transform);
	};
}

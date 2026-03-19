#pragma once
#include "PathFinding.h"

namespace nam
{
	struct TransformComponent;

	struct PathFindingComponent
	{
		Grid* m_Grid;
		char data;

		Vector<Node*> m_Path;
		Node* m_CheckPoint;

		PathFinding m_Pathfinder;
		bool m_IsInPatrol;

		void SetGrid(Grid* grid);
		void setPatrol(bool choice);
		void SetCheckPoint(size_t floor , size_t col ,size_t row);

		bool IsArrived(TransformComponent* transform);
		void Move(TransformComponent* transform);
		void LookToCheckPoint(TransformComponent* transform);
		Node* GetCheckPoint();
	};
}

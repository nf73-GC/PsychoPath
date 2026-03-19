#include "pch.h"
#include "PathFindingSystem.h"



namespace nam
{
	void PathFindingSystem::Update(Ecs& ecs)
	{
		ecs.ForEach<PathFindingComponent, TransformComponent>(
			[&](u32 e, PathFindingComponent& c, TransformComponent& t)
			{
				//if (!c.IsArrived(&t))	
					//t.MoveWorld(2* CHRONO.GetScaledDeltaTime())
				Node* n = c.m_Grid->GetNodesFromChar(c.data);

				if (!c.m_Grid->UpdateNodePosition(c.data, n, c.m_CheckPoint))
					c.m_Pathfinder.FindPath(n);
				else
					
			}
		);
	}
}
#include "pch.h"
#include "PathFindingSystem.h"



namespace nam
{
	void PathFindingSystem::Update(Ecs& ecs)
	{
		ecs.ForEach<PathFindingComponent, TransformComponent>(
			[&](u32 e, PathFindingComponent& c, TransformComponent& t)
			{
			/*	if (c.m_PosToGo == nullptr)
					return;*/
				if (!c.IsArrived(t))
				{
					c.LookToCheckPoint(t);
					t.MoveWorld(2 * CHRONO.GetScaledDeltaTime(), LocalAxis::_Forward);
				}
				else
				{
					if (!c.SetNewPosition())
						c.m_Pathfinder.FindPath(c.m_Position);

					if (c.m_Path.empty())
					{
						c.StartNewCheckpoint();
					}
					else
					{
						c.GoToNextPath();
					}
					
				}
				
				c.m_Grid->ResetGrid();
			}
		);
	}
}
#include "pch.h"
#include "PathFinding.h"
namespace nam
{

    void Node::CalculateTotalCost()
    {
        m_totalCost = m_distToStart + m_distToTarget;
    }

    void Node::ResetData()
    {
        if (m_data =! ' ')
            return;
        mp_cameFrom = nullptr;
        m_distToStart = 0;
        m_distToTarget = 0;
        m_totalCost = 0;
        m_isVisited = false;
    }

    size_t Grid::GridIndex(size_t row, size_t col, size_t Height, size_t colCount, size_t HeightCount)
    {
        size_t index = row * colCount + col * HeightCount + Height;
        return index;
    }

    size_t Grid::StairIndex(size_t row, size_t col, size_t Height, size_t colCount)
    {
        size_t index = row * colCount + col + Height;
        return index;
    }


    Node* Grid::GetNode(size_t floor,size_t row, size_t col)
    {
        if (VerifyNode(floor, row, col))
            return m_grid[floor].m_floorGrid[row][col];
        else
            return nullptr;
    }

    Node* Grid::GetNearestNode(XMFLOAT3 pos)
    {
        float smallestSquaredDist = INT_MAX;

        Node* nearest = nullptr;

        for (Floor& f : m_grid)
        {
            for (Vector<Node*>& v : f.m_floorGrid)
            {
                for (Node* n : v)
                {
                    if (!n->m_isWalkable)
                        continue;

                    float dx = abs(n->m_pos.x - pos.x);
                    float dz = abs(n->m_pos.z - pos.z);

                    float squaredDist = dx * dx + dz * dz;

                    if (squaredDist < smallestSquaredDist)
                    {
                        nearest = n;

                        smallestSquaredDist = squaredDist;
                    }
                        
                }
            }
        }
          return nearest;
    }


    Node* Grid::GetNodesFromID(int id)
    {
        for (Floor& f : m_grid)
        {
            for (Vector<Node*>& v : f.m_floorGrid)
            {
                for (Node* n : v)
                {
                    if (n->m_id == id)
                        return n;
                }
            }
        }
    }

    Node* Grid::GetCheckpoint()
    {
        Vector<Node*> Checkpoints;

        for (Floor& f : m_grid)
        {
            for (Vector<Node*>& v : f.m_floorGrid)
            {
                for (Node* n : v)
                {
                    if (!n->m_isACheckPoint)
                        continue;
                    else if (n->m_isVisited)
                        continue;
                    else
                        Checkpoints.push_back(n);
                   
                }
            }
        }

        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_int_distribution<> dist(0, Checkpoints.size() - 1);

        return Checkpoints[dist(gen)];
    }

    void Grid::InitGrid(Vector<Vector<std::pair<char, XMFLOAT3>>>& FloorGrid)
    {
        Vector<Vector<Node*>> floor;
 
        for (int i = 0; i < FloorGrid.size(); i++)
        {
            Vector<Node*> row;
            for (int j = 0; j < FloorGrid[i].size(); j++)
            {
                Node* n = new Node;
                n->m_isWalkable = true;
                n->m_data = ' ';
                if (FloorGrid[i][j].first == '|')
                    n->m_isACheckPoint = true;
                else if (FloorGrid[i][j].first == '*')
                    n->m_isWalkable = false;
                else if (FloorGrid[i][j].first = !' ')
                    n->m_isVisited = false;

             
                n->m_pos = FloorGrid[i][j].second;
                n->m_nodePos = { i, (int)m_grid.size(), j };
                row.push_back(n);
            }
            floor.push_back(row);
        }
        InitFloor(floor);
    }

    void Grid::InitFloor(Vector<Vector<Node*>>& gridFloor)
    {
        if (gridFloor.empty())
            return;

        m_grid.push_back(Floor());

        Floor& floor = m_grid.back();
        floor.m_floorGrid = gridFloor;

        InitNeighbor(floor);
    }

    void Grid::InitNeighbor(Floor& floor)
    {
        for (size_t i = 0; i < floor.m_floorGrid.size(); i++)
        {
            for (size_t j = 0; j < floor.m_floorGrid[i].size(); j++)
            {

                size_t floorNumber = m_grid.size() - 1;

                if (!VerifyNode(floorNumber, i - 1, j))
                    continue;


                Node* currentCoords = floor.m_floorGrid[i][j];

                if (!currentCoords->m_isWalkable)
                    continue;

                static const XMINT2 neighborCoords[8] =
                {
                    { -1, -1 }, { 0, -1 }, { 1, -1 },
                    { -1,  0 },            { 1,  0 },
                    { -1,  1 }, { 0,  1 }, { 1,  1 }
                };

                for (int k = 0; k < 8; ++k)
                {
                    int dl = neighborCoords[k].x;
                    int dc = neighborCoords[k].y;

                    int newL = i + dl;
                    int newC = j + dc;


                    if (VerifyNode(floorNumber, newL, newC) == false)
                        continue;

                    Node* pCurrentNeighbor = floor.m_floorGrid[newL][newC];

                    if (!pCurrentNeighbor->m_isWalkable)
                        continue;

                    float cost = 1.f;

                    if (dl != 0 && dc != 0)
                    {
                        int sideX = newL;
                        int sideY = j;

                        int upX = i;
                        int upY = newC;

                        if (!floor.m_floorGrid[sideX][sideY]->m_isWalkable)
                            continue;
                        if (!floor.m_floorGrid[upX][upY]->m_isWalkable)
                            continue;
                        cost = 2; // V2 // 1.41421356f
                    }

                    if (cost > 1)
                        currentCoords->m_diagonalNeighbors.push_back(pCurrentNeighbor);
                    else
                        currentCoords->m_neighbors.push_back(pCurrentNeighbor);

                    size_t floorNumber = m_grid.size() - 1;

                }
            }
        }
    }

    bool Grid::VerifyNode(size_t floor, size_t row, size_t col)
    {
        if (row < 0 || row > m_grid[floor].m_floorGrid.size() -1)
        {
            return false;
        }
        else if (col < 0 || col > m_grid[floor].m_floorGrid[row].size()-1)
        {
            return false;
        }
        else
            return true;
    }

    void Grid::UpdateGrid()
    {
        for (Floor& f : m_grid)
        {
            for (Vector<Node*>& v : f.m_floorGrid)
            {
                for (Node* n : v)
                {
                    if (n->m_data == ' ')

                        n->m_isVisited = false;

                    n->mp_cameFrom = nullptr;
                }
            }
        }
    }

    void Grid::ResetGrid()
    {
        for (Floor& f : m_grid)
        {
            for (Vector<Node*>& v : f.m_floorGrid)
            {
                for (Node* n : v)
                {
                    n->ResetData();
                }
            }
        }
    }

    bool Grid::UpdateNodePosition(char c, Node* start, Node* end)
    {
        if (end->m_data = !' ')
                return false;
        
        start->m_data = ' ';
        start->m_isVisited = false;

        end->m_data = c;
        end->m_isVisited = true;

        end->m_id = -1;
        end->m_data = start->m_data;
        return true;
    }


    void PathFinding::CalCulateDistanceManatthan(Node* start)
    {
        start->m_distToTarget = std::abs(start->m_nodePos.x - m_End->m_nodePos.x)
            + std::abs(start->m_nodePos.z - m_End->m_nodePos.z)
            + std::abs(start->m_nodePos.y - m_End->m_nodePos.y);
    }


    void PathFinding::CalculateTotalCost(Node* node)
    {
        node->m_totalCost = node->m_distToStart + node->m_distToTarget;
    }

    void PathFinding::ClearPriorityQueue()
    {
        PrioQueue<Node*, Vector<Node*>, CompareCostCells> empty;
        std::swap(m_priorityQueue, empty);
    }

    void PathFinding::ClearPath()
    {
        Vector<Node*> empty;
        std::swap(m_path, empty);
    }

    void PathFinding::CheckNeighbors(Node* currentNode)
    {
        for (Node* n : currentNode->m_neighbors)
        {
            if (!n->m_isWalkable)
                continue;
            else if (n->m_isVisited)
                continue;
            else
            {
                n->mp_cameFrom = currentNode;
                n->m_distToStart = currentNode->m_distToStart + 1.f;
                CalCulateDistanceManatthan(n);
                n->CalculateTotalCost();
                m_priorityQueue.push(n);
                
            }
        }
    }

    void PathFinding::CheckDiagonalNeighbors(Node* currentNode)
    {
        for (Node* n : currentNode->m_diagonalNeighbors)
        {
            if (!n->m_isWalkable)
                continue;
            else if (n->m_isVisited)
                continue;
            else
            {
                n->mp_cameFrom = currentNode;
                n->m_distToStart = currentNode->m_distToStart + 1.41421356f;
                CalCulateDistanceManatthan(n);
                n->CalculateTotalCost();
                m_priorityQueue.push(n);

            }
        }
    }

    PathFinding::~PathFinding()
    {
        ClearPriorityQueue();
        ClearPath();

    }

    void PathFinding::InitEndNode(Node* end)
    {
        
        m_End = end;
    }

    void PathFinding::InitStartNode(Node* start)
    {
        start->mp_cameFrom = nullptr;
        start->m_distToStart = 0;

        CalCulateDistanceManatthan(start);
        CalculateTotalCost(start);

        CheckNeighbors(start);
        CheckDiagonalNeighbors(start);
        m_priorityQueue.push(start);
    }

    bool PathFinding::FindPath( Node* start)
    {
        ClearPriorityQueue();
        ClearPath();

        InitStartNode(start);

        while (!m_priorityQueue.empty()) {

            Node* cur = m_priorityQueue.top(); 
            m_priorityQueue.pop();

            if (cur->m_isVisited) 
                continue;

            cur->m_isVisited = true;

            if (cur == m_End) {
                BuildPathNodes(start);

                return true;
            }

            CheckNeighbors(cur);
            CheckDiagonalNeighbors(cur);
        }
        return false;
    }

    void PathFinding::BuildPathNodes(Node* startNode)
    {
        Node* cur = m_End;
        while ( cur != startNode)
        {
            m_path.push_back(cur);
            cur = cur->mp_cameFrom;
        }
    }

    Vector<Node*>& PathFinding::GetPathNodes()
    {
        return m_path;
    }


}

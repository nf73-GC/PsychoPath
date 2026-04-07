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
        float smallestSquaredDist = (float)INT_MAX;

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

        return nullptr;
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

        std::uniform_int_distribution<> dist(0, (int)Checkpoints.size() - 1);

        return Checkpoints[dist(gen)];
    }

    void Grid::InitGrid(Vector<Vector<std::pair<char, XMFLOAT3>>>& FloorGrid)
    {
        Vector<Vector<Node*>> floor;

        for (Vector<std::pair<char, XMFLOAT3>> v : FloorGrid)
        {
            Vector<Node*> row;
            for (auto pair : v)
            {
                Node* n = new Node;
                n->m_isWalkable = true;
                n->m_data = ' ';
                if (pair.first == '|')
                    n->m_isACheckPoint = true;
                else if (pair.first == '*')
                    n->m_isWalkable = false;
                else if (pair.first =! ' ')
                    n->m_isVisited = false;

                n->m_pos = pair.second;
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
                if (VerifyNode(floorNumber, i - 1, j))
                    floor.m_floorGrid[i][j]->m_neighbors.push_back(floor.m_floorGrid[i - 1][j]);
                if (VerifyNode(floorNumber, i + 1, j))
                    floor.m_floorGrid[i][j]->m_neighbors.push_back(floor.m_floorGrid[i + 1][j]);
                if (VerifyNode(floorNumber, i, j - 1))
                    floor.m_floorGrid[i][j]->m_neighbors.push_back(floor.m_floorGrid[i][j - 1]);
                if (VerifyNode(floorNumber, i, j + 1))
                    floor.m_floorGrid[i][j]->m_neighbors.push_back(floor.m_floorGrid[i][j + 1]);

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

        start->m_distToTarget = (int)(std::abs(start->m_pos.x - m_End->m_pos.x)
            + std::abs(start->m_pos.z - m_End->m_pos.z)
            + std::abs(start->m_pos.y - m_End->m_pos.y));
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
                n->m_distToStart = currentNode->m_distToStart + 1;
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

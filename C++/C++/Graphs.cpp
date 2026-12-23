//
//  Graphs.cpp
//  C++
//
//  Created by Richmond Laureta on 10/12/26.
//

#include "Header.hpp"

bool validate(const vector<vector<int>>& graph)
{
    //Problem 36.1 - Adjacency List Validation
    
    unordered_map<int, unordered_set<int>> nodeSetMap;
    for (int index = 0; index < graph.size(); index++)
    {
        for(int number : graph[index])
        {
            if (number > (graph.size() - 1) or
                number < 0 or
                number == index or
                nodeSetMap[index].find(number) != nodeSetMap[index].end())
            {
                return false;
            }
            
            nodeSetMap[index].insert(number);
        }
    }
    
    for(int index = 0; index < graph.size(); index++)
    {
        for(int number : graph[index])
        {
            if(nodeSetMap[number].find(index) == nodeSetMap[number].end()) return false;
        }
    }
    
    return true;
}

vector<int> pathBfs(const vector<vector<int>>& graph, int node1, int node2) {
    //Problem 36.2 - Graph Path - Part of the Tests
    
  std::queue<int> Q;
  Q.push(node2);
  std::unordered_map<int, int> predecessors;
  predecessors[node2] = -1;
  while (!Q.empty()) {
    int node = Q.front();
    Q.pop();
    for (int nbr : graph[node]) {
      if (predecessors.find(nbr) == predecessors.end()) {
        predecessors[nbr] = node;
        Q.push(nbr);
      }
    }
  }
  if (predecessors.find(node1) == predecessors.end()) {
    return std::vector<int>();
  }
  std::vector<int> path = {node1};
  while (path.back() != node2) {
    path.push_back(predecessors[path.back()]);
  }
  return path;
}

void pathDfs(const vector<vector<int>> &graph, int nodeIndex, int node2, vector<int> &pathVector, vector<int> &temporaryPathVector, unordered_set<int> &pathSet, bool &foundFlag)
{
    //Problem 36.2 - Graph Path
    
    for(int index = 0; index < graph[nodeIndex].size(); index++)
    {
        if(graph[nodeIndex][index] == node2)
        {
            pathVector.insert(pathVector.end(), temporaryPathVector.begin(), temporaryPathVector.end());
            pathVector.push_back(graph[nodeIndex][index]);
            foundFlag = true;
            return;
        }
        
        if (pathSet.find(graph[nodeIndex][index]) != pathSet.end()) continue;
            
        pathSet.insert(graph[nodeIndex][index]);
        temporaryPathVector.push_back(graph[nodeIndex][index]);
            
        pathDfs(graph, graph[nodeIndex][index], node2, pathVector, temporaryPathVector, pathSet, foundFlag);
            
        if(foundFlag == true) return;
            
        temporaryPathVector.pop_back();
    }
}

vector<int> path(const vector<vector<int>> &graph, int node1, int node2)
{
    //Problem 36.2 - Graph Path
    
    if(node1 == node2) return {node1};
    
    vector<int> pathVector = {node1};
    vector<int> temporaryPathVector;
    unordered_set<int> pathSet = {node1};
    
    bool foundFlag = false;
            
    for(int index = 0; index < graph[node1].size(); index++)
    {
        if(graph[node1][index] == node2)
        {
            pathVector.push_back(graph[node1][index]);
            return pathVector;
        }
        
        pathSet.insert(graph[node1][index]);
        temporaryPathVector.push_back(graph[node1][index]);
        
        pathDfs(graph, graph[node1][index], node2, pathVector, temporaryPathVector, pathSet, foundFlag);
        
        if(foundFlag == true) break;
        
        temporaryPathVector.pop_back();
    }
    
    if(foundFlag == false) return {};
    
    return pathVector;
}

bool isTree(const vector<vector<int>> &graph)
{
    //Problem 36.3 - Tree Check
    
    if(graph.size() == 0) return true;
    
    deque<pair<int, int>> nodeDequeue = {{0, -1}};
    unordered_set<int> nodeSet;
    
    while(nodeDequeue.size() > 0)
    {
        int poppedNode = nodeDequeue.front().first;
        int connectionNode = nodeDequeue.front().second;
        
        nodeDequeue.pop_front();
        
        nodeSet.insert(poppedNode);
        for (int nodePoint : graph[poppedNode])
        {
            if(nodeSet.find(nodePoint) == nodeSet.end()) nodeDequeue.push_back({nodePoint, poppedNode});
            else if(nodePoint != connectionNode) return false;
        }
    }
    
    if(graph.size() == nodeSet.size()) return true;
    
    return false;
}

void dfsSpanning(int node, unordered_set<int> &nodeSet, vector<vector<int>> &spanningConnectionVector,
                 const vector<vector<int>> &graph)
{
    //Problem 36.4 - Spanning Tree
    
    for(int nodeIndex : graph[node])
    {
        if(nodeSet.find(nodeIndex) != nodeSet.end()) continue;
            
        nodeSet.insert(nodeIndex);
        spanningConnectionVector.push_back({node, nodeIndex});
        dfsSpanning(nodeIndex, nodeSet, spanningConnectionVector, graph);
    }
}

vector<vector<int>> spanningTree(const vector<vector<int>> &graph)
{
    //Problem 36.4 - Spanning Tree
    
    unordered_set<int> nodeSet;
    vector<vector<int>> spanningConnectionVector;
        
    nodeSet.insert(0);
        
    dfsSpanning(0, nodeSet, spanningConnectionVector, graph);
    
    return spanningConnectionVector;
}

void dfsConnection(int node, const vector<vector<int>> &graph, unordered_set<int> &visitedNodeSet, vector<int> &nodePath)
{
    //Problem 36.5 - Reachability Queries
    
    if (visitedNodeSet.find(node) != visitedNodeSet.end()) return;
        
    visitedNodeSet.insert(node);
    nodePath.push_back(node);
    
    for(int index = 0; index < graph[node].size(); index++) dfsConnection(graph[node][index], graph, visitedNodeSet, nodePath);
}

vector<bool> connectedComponentQueries(const vector<vector<int>> &graph, const vector<pair<int, int>> &queries)
{
    //Problem 36.5 - Reachability Queries
    
    unordered_set<int> visitedNodeSet;
    unordered_map<int, unordered_set<int>> nodeCanBeVisitedMap;
    vector<int> nodePath;
    
    for(int index0 = 0; index0 < graph.size(); index0++)
    {
        if (visitedNodeSet.find(index0) != visitedNodeSet.end()) continue;
            
        dfsConnection(index0, graph, visitedNodeSet, nodePath);
        
        for(int node1 : nodePath)
        {
            for(int index2 = 0; index2 < nodePath.size(); index2++) nodeCanBeVisitedMap[node1].insert(nodePath[index2]);
        }
                
        nodePath = {};
    }
    
    vector<bool> isQueryConnectedVector;
    
    for(pair<int, int> query : queries)
    {
        if(nodeCanBeVisitedMap[query.first].find(query.second) != nodeCanBeVisitedMap[query.first].end()) isQueryConnectedVector.push_back(true);
        else isQueryConnectedVector.push_back(false);
    }
    
    return isQueryConnectedVector;
}

void dfsStronglyConnected(int node, const vector<vector<int>> &graph, bool &stronglyConnectedFlag, unordered_set<int> &nodeSet)
{
    //Problem 36.6 - Strongly Connected Graph
    
    if(graph[node].size() == 0)
    {
        stronglyConnectedFlag = false;
        return;
    }
    
    if(nodeSet.find(node) != nodeSet.end()) return;
    
    nodeSet.insert(node);
    
    for(int node1 : graph[node])
    {
        dfsStronglyConnected(node1, graph, stronglyConnectedFlag, nodeSet);
    }
}

bool stronglyConnected(const vector<vector<int>> &graph)
{
    //Problem 36.6 - Strongly Connected Graph
    
    if(graph.size() == 1 and graph[0].size() == 0) return true;
    
    bool stronglyConnectedFlag = true;
    unordered_set<int> nodeSet;
    
    dfsStronglyConnected(0, graph, stronglyConnectedFlag, nodeSet);

    if (nodeSet.size() < graph.size()) return false;
    
    return stronglyConnectedFlag;
}

void dfsMaxHilliness(int node, const vector<vector<int>> &graph, const vector<double> &heights, set<pair<int, int>> &visitedNodeToNodeSet, vector<double> &hilliVector, int &connectedComponentNodeCount)
{
    //Problem 36.7 - Hilliest Connected Component
    
    for(int node1 : graph[node])
    {
        if (visitedNodeToNodeSet.find({node, node1}) != visitedNodeToNodeSet.end()) continue;
            
        visitedNodeToNodeSet.insert({node, node1});
        connectedComponentNodeCount++;
            
        double differenceAbsoluteValue = abs(heights[node] - heights[node1]);
        hilliVector.push_back(differenceAbsoluteValue);
            
        dfsMaxHilliness(node1, graph, heights, visitedNodeToNodeSet, hilliVector, connectedComponentNodeCount);
    }
}

double maxHilliness(const vector<vector<int>>& graph, const vector<double>& heights)
{
    //Problem 36.7 - Hilliest Connected Component
    
    double maxAverageHilliness = 0.0;
    set<pair<int, int>> visitedNodeToNodeSet;
    
    vector<double> hilliVector;
    int connectedComponentNodeCount = 0;
            
    for(int index = 0; index < graph.size(); index++)
    {
        dfsMaxHilliness(index, graph, heights, visitedNodeToNodeSet, hilliVector, connectedComponentNodeCount);
        
        if(connectedComponentNodeCount == 0) continue;
        
        double sum = accumulate(hilliVector.begin(), hilliVector.end(), 0);
        
        double connectedComponentAverageHilliness = sum / connectedComponentNodeCount;
        maxAverageHilliness = max(maxAverageHilliness, connectedComponentAverageHilliness);
        connectedComponentNodeCount = 0;
        hilliVector = {};
    }
        
    return maxAverageHilliness;
}

double highestAverageElevationGain(int V, const vector<vector<int>> edges)
{
    //Problem 36.8 - Highest Average Elevation Gain
    
    if(edges.size() == 0) return 0;
    
    vector<int> elevationVector;
    vector<int> previousEdge = {-1, 0, 0};
    double highestAverageElevation =  INT_MIN;
    
    for(vector<int> edge : edges)
    {
        if( previousEdge[1] != edge[0])
        {
            double sum = accumulate(elevationVector.begin(), elevationVector.end(), 0);
            highestAverageElevation = max(highestAverageElevation, sum / elevationVector.size());
            elevationVector = {};
        }
            
        previousEdge = edge;
        elevationVector.push_back(edge[2]);
    }
    
    double sum = accumulate(elevationVector.begin(), elevationVector.end(), 0);
    highestAverageElevation = max(highestAverageElevation, sum / elevationVector.size());
    
    return highestAverageElevation;
}

int firstTimeAllConnected(int V, const vector<pair<int, int>>& cables)
{
    //Problem 36.9 - First Time All Connected
    
    unordered_map<int, unordered_set<int>> computerNodeComponentsMap;
    
    for(int index = 0; index < cables.size(); index++)
    {
        if((computerNodeComponentsMap.contains(cables[index].first)) and (computerNodeComponentsMap.contains(cables[index].second) == false))
        {
            computerNodeComponentsMap[cables[index].second] = computerNodeComponentsMap[cables[index].first];
            computerNodeComponentsMap[cables[index].second].insert(cables[index].second);
            
            for(int computerNode : computerNodeComponentsMap[cables[index].first]) computerNodeComponentsMap[computerNode].insert(cables[index].second);
        }
        else if((computerNodeComponentsMap.contains(cables[index].first) == false) and computerNodeComponentsMap.contains(cables[index].second))
        {
            computerNodeComponentsMap[cables[index].first] = computerNodeComponentsMap[cables[index].second];
            computerNodeComponentsMap[cables[index].first].insert(cables[index].first);
            for(int computerNode : computerNodeComponentsMap[cables[index].second]) computerNodeComponentsMap[computerNode].insert(cables[index].first);
        }
        else if((computerNodeComponentsMap.contains(cables[index].first) == false) and (computerNodeComponentsMap.contains(cables[index].second) == false))
        {
            computerNodeComponentsMap[cables[index].first].insert(cables[index].first);
            computerNodeComponentsMap[cables[index].first].insert(cables[index].second);
            computerNodeComponentsMap[cables[index].second].insert(cables[index].first);
            computerNodeComponentsMap[cables[index].second].insert(cables[index].second);
        }
        else
        {
            if(computerNodeComponentsMap[cables[index].second].contains(cables[index].first) == false)
            {
                unordered_set<int> set1 = computerNodeComponentsMap[cables[index].first];
                unordered_set<int> set2 = computerNodeComponentsMap[cables[index].second];
                set1.insert(set2.begin(), set2.end());
                
                for(const auto& computerNode : set1) computerNodeComponentsMap[computerNode] = set1;
            }
                
        }
        
        if (computerNodeComponentsMap[cables[index].first].size() == V) return index;
    }
    
    return -1;
}

void dfsShortestPath(string start, int indexNode, vector<vector<int>> &pathVector, vector<int> &temporaryPathVector, unordered_set<int> &temporaryNodeSet, unordered_map<string, pair<int, int>> &startEndPairMap, const vector<vector<int>> &graph)
{
    //Problem 36.10 - Shortest-Path Queries
    
    temporaryPathVector.push_back(indexNode);
    vector<int> pathCopy = temporaryPathVector;
    pathVector.push_back(pathCopy);
    temporaryNodeSet.insert(indexNode);
    
    string endNodeStringKey = to_string(indexNode);
    string keyString;
    keyString.reserve(start.size() + endNodeStringKey.size());
    keyString.append(start);
    keyString.append(endNodeStringKey);
    
    if(startEndPairMap.find(keyString) == startEndPairMap.end())
    {
        startEndPairMap[keyString] = {pathVector.size() - 1, temporaryPathVector.size()};
    }
    else if(temporaryPathVector.size() < startEndPairMap[keyString].second)
    {
        startEndPairMap[keyString] = {pathVector.size() - 1, temporaryPathVector.size()};
    }

    for(int nodeIndex: graph[indexNode])
    {
        if(temporaryNodeSet.find(nodeIndex) != temporaryNodeSet.end()) continue;
        dfsShortestPath(start, nodeIndex, pathVector, temporaryPathVector, temporaryNodeSet, startEndPairMap, graph);
    }
    
    temporaryPathVector.pop_back();
    temporaryNodeSet.erase(indexNode);
}

vector<vector<int>> shortestPathQueries(const vector<vector<int>> &graph, int start, const vector<int> &queries)
{
    //Problem 36.10 - Shortest-Path Queries
    
    unordered_map<string, pair<int, int>> startEndPairMap;
    vector<vector<int>> pathVector;
    vector<int> temporaryPathVector;
    unordered_set<int> temporaryNodeSet;
    
    string startStringKey = to_string(start);
    
    dfsShortestPath(startStringKey, start, pathVector, temporaryPathVector, temporaryNodeSet, startEndPairMap, graph);
    
    vector<vector<int>> shortestPathVector;
    
    for(int endNode : queries)
    {
        string endNodeStringKey = to_string(endNode);
        string keyString;
        keyString.reserve(startStringKey.size() + endNodeStringKey.size());
        keyString.append(startStringKey);
        keyString.append(endNodeStringKey);
        
        if(startEndPairMap.find(keyString) == startEndPairMap.end())
        {
            shortestPathVector.push_back({});
            continue;
        }
        
        shortestPathVector.push_back({pathVector[startEndPairMap[keyString].first]});
    }
    
    return shortestPathVector;
}

#include "WeightedOrientedGraph.hpp"
#include <stdexcept>
#include <limits>
#include "PriorityQueue.hpp"

int WeightedOrientedGraph::getNumberVertices() const {
	return mapEdges_.size();
}

void WeightedOrientedGraph::addEdge(const Node& nodeFrom, const Node& nodeTo, int weight) {
	std::pair<Node, int> edge(nodeTo, weight);

	if (mapEdges_.find(nodeFrom) == mapEdges_.end()) {
		std::set<std::pair<Node, int>> setEdges;
		setEdges.insert(edge);
		mapEdges_[nodeFrom] = setEdges;
		return;
	}

	if (mapEdges_[nodeFrom].find(edge) != mapEdges_[nodeFrom].end()) {
		throw std::runtime_error("Error: the edge between nodeFrom and nodeTo already exists.");
	}
	mapEdges_[nodeFrom].insert(edge);
}

void WeightedOrientedGraph::removeEdge(const Node& nodeFrom, const Node& nodeTo) {
	if (mapEdges_.find(nodeFrom) == mapEdges_.end()) {
		throw std::runtime_error("Error: you want to delete the edge which does not exist.");
	}

	std::set<std::pair<Node, int>>& setEdges = mapEdges_[nodeFrom];
	for (auto it = setEdges.begin(); it != setEdges.end(); ++it) {
		if (it->first == nodeTo) {
			setEdges.erase(*it);
			return;
		}
	}
	throw std::runtime_error("Error: you want to delete the edge which does not exist.");
}

int WeightedOrientedGraph::getShortestPath(const Node& nodeFrom, const Node& nodeTo) const {

	std::set<Node> setAllNodes;
	for (auto it = mapEdges_.begin(); it != mapEdges_.end(); ++it) {
		const std::set<std::pair<Node, int>>& setEdges = it->second;
		setAllNodes.insert(it->first);
		for (const std::pair<Node, int>& pair : setEdges) {
			setAllNodes.insert(pair.first);
		}
	}

	std::map<Node, int> mapDistances;
	for (auto it = setAllNodes.begin(); it != setAllNodes.end(); ++it) {
		mapDistances[(*it)] = std::numeric_limits<int>::max();
	}
	mapDistances[nodeFrom] = 0;

	PriorityQueue<Node, int> priorityQueue;
	priorityQueue.push(nodeFrom, 0);

	while (!priorityQueue.isEmpty()) {
		std::pair<Node, int> pair = priorityQueue.pop();
		Node currentNode = pair.first;
		int currentDistance = pair.second;

		if (currentDistance > mapDistances[currentNode]) {
			continue;
		}

		try {
			const std::set<std::pair<Node, int>>& setEdges = mapEdges_.at(currentNode);
			for (std::pair<Node, int> pairEdge : setEdges) {
				Node nodeEdgeDestination = pairEdge.first;
				int edgeWeight = pairEdge.second;

				int newDistance = mapDistances[currentNode] + edgeWeight;
				if (newDistance < mapDistances[nodeEdgeDestination]) {
					mapDistances[nodeEdgeDestination] = newDistance;
					priorityQueue.push(nodeEdgeDestination, newDistance);
				}
			}
		}
		catch (std::out_of_range& e) {
			continue;
		}
	}
	return mapDistances[nodeTo];
}

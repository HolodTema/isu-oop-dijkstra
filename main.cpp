#include <iostream>
#include "WeightedOrientedGraph.hpp"

int main() {
    Node node1("1");
    Node node2("2");
    Node node3("3");
    Node node4("4");
    Node node5("5");
    Node node6("6");
    Node node7("7");
    Node node8("8");
    Node node9("9");

    WeightedOrientedGraph graph;

    graph.addEdge(node1, node2, 10);
    graph.addEdge(node1, node3, 6);
    graph.addEdge(node1, node4, 8);

    graph.addEdge(node2, node4, 5);
    graph.addEdge(node2, node7, 11);

    graph.addEdge(node3, node5, 3);

    graph.addEdge(node4, node5, 5);
    graph.addEdge(node4, node6, 7);
    graph.addEdge(node4, node7, 12);

    graph.addEdge(node5, node6, 9);
    graph.addEdge(node5, node9, 12);

    graph.addEdge(node6, node8, 8);
    graph.addEdge(node6, node9, 10);

    graph.addEdge(node7, node6, 4);
    graph.addEdge(node7, node8, 6);

    graph.addEdge(node8, node9, 15);

    int path = graph.getShortestPath(node1, node9);
    std::cout << path << "\n";
    return 0;
}


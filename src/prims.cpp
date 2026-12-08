// https://www.youtube.com/watch?v=cplfcGZmX7I
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using graph_t = std::unordered_map<std::string, std::vector<std::pair<int, std::string>>>;
using visited_t = std::unordered_set<std::string>;

graph_t make_graph()
{
    graph_t graph;
    graph["A"] = {{2, "B"}, {3, "C"}, {3, "D"}};
    graph["B"] = {{2, "A"}, {4, "C"}, {3, "E"}};
    graph["C"] = {{3, "A"}, {4, "B"}, {5, "D"}, {1, "E"}, {6, "F"}};
    graph["D"] = {{3, "A"}, {5, "C"}, {7, "F"}};
    graph["E"] = {{3, "B"}, {1, "C"}, {8, "F"}};
    graph["F"] = {{6, "C"}, {8, "E"}, {9, "G"}};
    graph["G"] = {{9, "F"}};
    return graph;
}

std::size_t prims(graph_t &graph)
{
    graph_t MST;
    std::size_t total_edge_weight = 0;
    visited_t visited;
    std::string node = "A"; // starting node
    // Iterate over all visited nodes looking for the smallest outgoing edge weight-- visit the node
    // with the smallest edge weight that we haven't visited yet.
    while (1)
    {
        visited.insert(node);
        std::cout << "Visited '" << node << "'.\n";
        std::string smallest_node = "";
        int smallest_edge = 999999;
        for (const auto &vnode : visited)
        {
            for (const auto &edge : graph[vnode])
            {
                const auto [w, n] = edge;

                if (visited.find(n) != visited.end())
                    continue;

                if (w < smallest_edge)
                {
                    smallest_edge = w;
                    smallest_node = n;
                }
            }
        }

        if (smallest_node == "")
            break;

        MST[node].push_back(std::make_pair(smallest_edge, smallest_node));
        node = smallest_node;
        std::cout << "Chose '" << smallest_node << "' with weight '" << smallest_edge << "'.\n";
        puts("");
    }

    // Add any nodes not visited in the above portion of the algorithm
    bool added = true;
    while (added)
    {
        added = false;
        for (const auto &node : graph)
        {
            const auto [n, edges] = node;
            if (visited.find(n) != visited.end())
                continue;
            MST[n] = edges;
            added = true;
            std::cout << "Added '" << n << "' to result graph.";
            break;
        }
    }

    // Calculate the total edge weights in the MST
    for (const auto &node : MST)
    {
        const auto [pnode, edges] = node;
        std::cout << "pnode: " << pnode << "\n";
        for (const auto &edge : edges)
        {
            const auto [w, n] = edge;
            std::cout << "w,n: " << w << "," << n << "\n";
            total_edge_weight += w;
        }
        puts("");
    }

    return total_edge_weight;
}

int main()
{
    auto graph = make_graph();
    const auto res = prims(graph);
    std::cout << "weight: " << res << "\n";
    return 0;
}

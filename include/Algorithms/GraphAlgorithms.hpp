#ifndef CUSTOM_STL_GRAPH_ALGORITHMS_HPP
#define CUSTOM_STL_GRAPH_ALGORITHMS_HPP

#include "../DataStructures/Graph.hpp"
#include "../DataStructures/Queue.hpp"
#include "../DataStructures/Stack.hpp"
#include "../DataStructures/Heap.hpp"
#include "../DataStructures/HashTable.hpp"
#include "../DataStructures/Vector.hpp"

namespace CustomSTL {
namespace GraphAlgorithms {

    // Breadth-First Search
    template <typename V, typename W>
    Vector<V> BFS(const Graph<V, W>& graph, const V& startNode) {
        Vector<V> result;
        if (!graph.containsVertex(startNode)) return result;

        Queue<V> queue;
        HashTable<V, bool> visited;

        queue.push(startNode);
        visited.insert(startNode, true);

        while (!queue.isEmpty()) {
            V current = queue.front();
            queue.pop();
            result.push_back(current);

            const Vector<Edge<V, W>>& neighbors = graph.getNeighbors(current);
            for (size_t i = 0; i < neighbors.getSize(); ++i) {
                const V& neighbor = neighbors[i].target;
                if (!visited.contains(neighbor)) {
                    visited.insert(neighbor, true);
                    queue.push(neighbor);
                }
            }
        }

        return result;
    }

    // Depth-First Search
    template <typename V, typename W>
    Vector<V> DFS(const Graph<V, W>& graph, const V& startNode) {
        Vector<V> result;
        if (!graph.containsVertex(startNode)) return result;

        Stack<V> stack;
        HashTable<V, bool> visited;

        stack.push(startNode);

        while (!stack.isEmpty()) {
            V current = stack.top();
            stack.pop();

            if (!visited.contains(current)) {
                visited.insert(current, true);
                result.push_back(current);

                const Vector<Edge<V, W>>& neighbors = graph.getNeighbors(current);
                // Push in reverse to visit in natural order (optional)
                // For a stack, the last pushed is the first popped.
                for (size_t i = 0; i < neighbors.getSize(); ++i) {
                    const V& neighbor = neighbors[i].target;
                    if (!visited.contains(neighbor)) {
                        stack.push(neighbor);
                    }
                }
            }
        }

        return result;
    }

    // Dijkstra's Shortest Path
    // Requires that W supports operator+, operator<, and has a default constructor representing 0.
    template <typename V, typename W>
    HashTable<V, W> Dijkstra(const Graph<V, W>& graph, const V& startNode) {
        HashTable<V, W> distances;
        if (!graph.containsVertex(startNode)) return distances;

        // Pair of <Weight, Vertex>. We want a MinHeap ordered by Weight.
        struct DistancePair {
            W weight;
            V vertex;
            DistancePair() = default;
            DistancePair(const W& w, const V& v) : weight(w), vertex(v) {}
            
            // For MinHeap: std::greater expects `>` to be defined if we use it, 
            // but let's implement a custom comparator struct to be perfectly safe.
        };

        struct GreaterDist {
            bool operator()(const DistancePair& a, const DistancePair& b) const {
                return a.weight > b.weight;
            }
        };

        Heap<DistancePair, GreaterDist> minHeap;
        HashTable<V, bool> settled;

        // Initialize
        minHeap.push(DistancePair(W{}, startNode));
        distances.insert(startNode, W{});

        while (!minHeap.isEmpty()) {
            DistancePair current = minHeap.peek();
            minHeap.pop();

            if (settled.contains(current.vertex)) continue;
            settled.insert(current.vertex, true);

            // Record final shortest distance (already recorded during relaxation, but good practice)
            // distances.insert(current.vertex, current.weight); // already updated

            const Vector<Edge<V, W>>& neighbors = graph.getNeighbors(current.vertex);
            for (size_t i = 0; i < neighbors.getSize(); ++i) {
                const Edge<V, W>& edge = neighbors[i];
                if (settled.contains(edge.target)) continue;

                W newDist = current.weight + edge.weight;
                
                // If not seen yet, or if we found a shorter path
                if (!distances.contains(edge.target) || newDist < distances.get(edge.target)) {
                    distances.insert(edge.target, newDist);
                    minHeap.push(DistancePair(newDist, edge.target));
                }
            }
        }

        return distances;
    }

} // namespace GraphAlgorithms
} // namespace CustomSTL

#endif // CUSTOM_STL_GRAPH_ALGORITHMS_HPP

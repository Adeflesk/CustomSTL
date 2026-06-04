#ifndef CUSTOM_STL_GRAPH_HPP
#define CUSTOM_STL_GRAPH_HPP

#include <stdexcept>
#include "HashTable.hpp"
#include "Vector.hpp"

namespace CustomSTL {

template <typename V, typename W>
struct Edge {
    V target;
    W weight;
    Edge() = default;
    Edge(const V& t, const W& w) : target(t), weight(w) {}
};

template <typename V, typename W = int>
class Graph {
private:
    HashTable<V, Vector<Edge<V, W>>> adjacencyList;
    Vector<V> vertices; // Keep track of all vertices for easy iteration/cleanup
    bool isDirected;

public:
    Graph(bool directed = true) : isDirected(directed) {}

    void addVertex(const V& vertex) {
        if (!adjacencyList.contains(vertex)) {
            adjacencyList.insert(vertex, Vector<Edge<V, W>>());
            vertices.push_back(vertex);
        }
    }

    void addEdge(const V& source, const V& target, const W& weight = W{}) {
        if (!adjacencyList.contains(source)) addVertex(source);
        if (!adjacencyList.contains(target)) addVertex(target);

        // Access the vector and push the new edge
        Vector<Edge<V, W>>& srcEdges = adjacencyList.get(source);
        
        // Prevent duplicate edges if necessary, but we'll allow multigraph properties for now.
        srcEdges.push_back(Edge<V, W>(target, weight));

        if (!isDirected) {
            Vector<Edge<V, W>>& tgtEdges = adjacencyList.get(target);
            tgtEdges.push_back(Edge<V, W>(source, weight));
        }
    }

    bool containsVertex(const V& vertex) const {
        return adjacencyList.contains(vertex);
    }

    const Vector<Edge<V, W>>& getNeighbors(const V& vertex) const {
        if (!containsVertex(vertex)) {
            throw std::out_of_range("Vertex not found in graph");
        }
        return adjacencyList.get(vertex);
    }

    void removeEdge(const V& source, const V& target) {
        if (!adjacencyList.contains(source) || !adjacencyList.contains(target)) return;

        Vector<Edge<V, W>>& edges = adjacencyList.get(source);
        Vector<Edge<V, W>> newEdges;
        for (size_t i = 0; i < edges.getSize(); ++i) {
            if (edges[i].target != target) {
                newEdges.push_back(std::move(edges[i]));
            }
        }
        edges = std::move(newEdges);

        if (!isDirected) {
            Vector<Edge<V, W>>& revEdges = adjacencyList.get(target);
            Vector<Edge<V, W>> newRevEdges;
            for (size_t i = 0; i < revEdges.getSize(); ++i) {
                if (revEdges[i].target != source) {
                    newRevEdges.push_back(std::move(revEdges[i]));
                }
            }
            revEdges = std::move(newRevEdges);
        }
    }

    void removeVertex(const V& vertex) {
        if (!adjacencyList.contains(vertex)) return;

        // 1. Remove all edges pointing to this vertex from other vertices
        for (size_t i = 0; i < vertices.getSize(); ++i) {
            if (vertices[i] != vertex) {
                Vector<Edge<V, W>>& edges = adjacencyList.get(vertices[i]);
                Vector<Edge<V, W>> newEdges;
                for (size_t j = 0; j < edges.getSize(); ++j) {
                    if (edges[j].target != vertex) {
                        newEdges.push_back(std::move(edges[j]));
                    }
                }
                edges = std::move(newEdges);
            }
        }

        // 2. Remove the vertex from the hash table
        adjacencyList.remove(vertex);

        // 3. Remove the vertex from the vertices list
        Vector<V> newVertices;
        for (size_t i = 0; i < vertices.getSize(); ++i) {
            if (vertices[i] != vertex) {
                newVertices.push_back(std::move(vertices[i]));
            }
        }
        vertices = std::move(newVertices);
    }

    const Vector<V>& getAllVertices() const {
        return vertices;
    }
    
    size_t getVertexCount() const {
        return vertices.getSize();
    }
};

} // namespace CustomSTL

#endif // CUSTOM_STL_GRAPH_HPP

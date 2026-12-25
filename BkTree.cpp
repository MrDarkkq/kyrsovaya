#include "BkTree.hpp"
#include "ImageHash.hpp"

#include <algorithm>

static bool compareResults(const SearchResult& a, const SearchResult& b) {
    return a.distance < b.distance;
}

void BkTree::insert(const ImageRecord& record) {
    if (nodes.empty()) {
        nodes.push_back({record.hash, {record}, {}});
        return;
    }

    int current = 0;
    while (true) {
        int dist = hammingDistance(record.hash, nodes[current].hash);
        if (dist == 0) {
            nodes[current].records.push_back(record);
            return;
        }

        int next = -1;
        for (size_t i = 0; i < nodes[current].children.size(); ++i) {
            if (nodes[current].children[i].distance == dist) {
                next = nodes[current].children[i].childIndex;
                break;
            }
        }

        if (next != -1) {
            current = next;
        } else {
            int newIndex = static_cast<int>(nodes.size());
            nodes.push_back({record.hash, {record}, {}});
            nodes[current].children.push_back({dist, newIndex});
            return;
        }
    }
}

std::vector<SearchResult> BkTree::search(uint64_t queryHash, int maxDistance) const {
    std::vector<SearchResult> results;
    if (!nodes.empty() && maxDistance >= 0) {
        searchRecursive(0, queryHash, maxDistance, results);
        std::sort(results.begin(), results.end(), compareResults);
    }
    return results;
}

void BkTree::searchRecursive(int nodeIndex,
                             uint64_t queryHash,
                             int maxDistance,
                             std::vector<SearchResult>& results) const {
    const Node& node = nodes[nodeIndex];
    int dist = hammingDistance(queryHash, node.hash);

    if (dist <= maxDistance) {
        for (size_t i = 0; i < node.records.size(); ++i) {
            results.push_back({node.records[i], dist});
        }
    }

    int minEdge = dist - maxDistance;
    int maxEdge = dist + maxDistance;
    for (size_t i = 0; i < node.children.size(); ++i) {
        int d = node.children[i].distance;
        if (d >= minEdge && d <= maxEdge) {
            searchRecursive(node.children[i].childIndex, queryHash, maxDistance, results);
        }
    }
}

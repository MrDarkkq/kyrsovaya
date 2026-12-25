#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct ImageRecord {
    int id;
    uint64_t hash;
    std::string name;
};

struct SearchResult {
    ImageRecord record;
    int distance;
};

class BkTree {
public:
    void insert(const ImageRecord& record);

    std::vector<SearchResult> search(uint64_t queryHash, int maxDistance) const;

private:
    struct Edge {
        int distance;
        int childIndex;
    };

    struct Node {
        uint64_t hash;
        std::vector<ImageRecord> records;
        std::vector<Edge> children;
    };

    std::vector<Node> nodes;

    void searchRecursive(int nodeIndex,
                         uint64_t queryHash,
                         int maxDistance,
                         std::vector<SearchResult>& results) const;
};

#include "BkTree.hpp"
#include "GrayImage.hpp"
#include "ImageHash.hpp"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

GrayImage createSampleImage(int width, int height) {
    GrayImage img(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double nx = static_cast<double>(x) / width;
            double ny = static_cast<double>(y) / height;
            double value = 127.0 + 60.0 * std::sin(nx * 6.28) * std::cos(ny * 4.5);

            if ((nx - 0.35) * (nx - 0.35) + (ny - 0.40) * (ny - 0.40) < 0.06) {
                value += 70.0;
            }
            if (nx > 0.60 && nx < 0.85 && ny > 0.55 && ny < 0.85) {
                value -= 65.0;
            }
            img.pixels[y][x] = clampDouble(value, 0.0, 255.0);
        }
    }
    return img;
}

GrayImage shiftBrightness(const GrayImage& src, double delta) {
    GrayImage out(src.width, src.height);
    for (int y = 0; y < src.height; ++y) {
        for (int x = 0; x < src.width; ++x) {
            out.pixels[y][x] = clampDouble(src.pixels[y][x] + delta, 0.0, 255.0);
        }
    }
    return out;
}

GrayImage addNoise(const GrayImage& src, double stddev) {
    std::mt19937 rng(42);
    std::normal_distribution<double> noise(0.0, stddev);
    GrayImage out(src.width, src.height);
    for (int y = 0; y < src.height; ++y) {
        for (int x = 0; x < src.width; ++x) {
            out.pixels[y][x] = clampDouble(src.pixels[y][x] + noise(rng), 0.0, 255.0);
        }
    }
    return out;
}

int main() {
    GrayImage original = createSampleImage(256, 256);
    uint64_t origA = computeAHash(original);
    uint64_t origD = computeDHash(original);
    uint64_t origP = computePHash(original);

    std::vector<std::string> names = {
        "Resize (128x128)",
        "Brightness (+35)",
        "Gaussian noise (s=15)"
    };
    std::vector<GrayImage> tests = {
        original.resize(128, 128),
        shiftBrightness(original, 35.0),
        addNoise(original, 15.0)
    };

    std::cout << "=== 1. Hash robustness (Hamming distance) ===\n";
    std::cout << std::left << std::setw(24) << "Transformation"
              << std::setw(8) << "aHash"
              << std::setw(8) << "dHash"
              << std::setw(8) << "pHash" << "\n";
    std::cout << "------------------------------------------------\n";

    for (size_t i = 0; i < names.size(); ++i) {
        std::cout << std::left << std::setw(24) << names[i]
                  << std::setw(8) << hammingDistance(origA, computeAHash(tests[i]))
                  << std::setw(8) << hammingDistance(origD, computeDHash(tests[i]))
                  << std::setw(8) << hammingDistance(origP, computePHash(tests[i])) << "\n";
    }

    const int DATABASE_SIZE = 50000;
    const int QUERY_COUNT = 500;
    const int SEARCH_RADIUS = 3;

    std::mt19937_64 rng(2026);
    std::vector<ImageRecord> database;
    BkTree bkTree;

    for (int i = 0; i < DATABASE_SIZE; ++i) {
        ImageRecord rec = {i, rng(), "img_" + std::to_string(i)};
        database.push_back(rec);
        bkTree.insert(rec);
    }

    std::vector<uint64_t> queries;
    for (int i = 0; i < QUERY_COUNT; ++i) {
        uint64_t q = database[rng() % DATABASE_SIZE].hash;
        int flips = static_cast<int>(rng() % 3) + 1;
        for (int f = 0; f < flips; ++f) {
            q ^= (1ULL << (rng() % 64));
        }
        queries.push_back(q);
    }

    auto t1 = std::chrono::steady_clock::now();
    int linearFound = 0;
    for (int i = 0; i < QUERY_COUNT; ++i) {
        for (int j = 0; j < DATABASE_SIZE; ++j) {
            if (hammingDistance(queries[i], database[j].hash) <= SEARCH_RADIUS) {
                linearFound++;
            }
        }
    }
    auto t2 = std::chrono::steady_clock::now();

    auto t3 = std::chrono::steady_clock::now();
    int bkFound = 0;
    for (int i = 0; i < QUERY_COUNT; ++i) {
        bkFound += static_cast<int>(bkTree.search(queries[i], SEARCH_RADIUS).size());
    }
    auto t4 = std::chrono::steady_clock::now();

    double linearMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
    double bkMs = std::chrono::duration<double, std::milli>(t4 - t3).count();

    std::cout << "\n=== 2. Search benchmark (N = " << DATABASE_SIZE
              << ", queries = " << QUERY_COUNT
              << ", radius = " << SEARCH_RADIUS << ") ===\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Linear scan : " << linearMs << " ms (found: " << linearFound << ")\n";
    std::cout << "BK-Tree     : " << bkMs << " ms (found: " << bkFound << ")\n";

    return 0;
}

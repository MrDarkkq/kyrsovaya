#include "ImageHash.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

const double PI = 3.14159265358979323846;

int hammingDistance(uint64_t hash1, uint64_t hash2) {
    uint64_t diff = hash1 ^ hash2;
    int count = 0;
    while (diff > 0) {
        if ((diff & 1ULL) == 1ULL) {
            count++;
        }
        diff = diff >> 1;
    }
    return count;
}

uint64_t computeAHash(const GrayImage& image) {
    GrayImage small = image.resize(8, 8);

    double sum = 0.0;
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            sum += small.pixels[y][x];
        }
    }
    double average = sum / 64.0;

    uint64_t hash = 0;
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            if (small.pixels[y][x] >= average) {
                hash |= (1ULL << (y * 8 + x));
            }
        }
    }
    return hash;
}

uint64_t computeDHash(const GrayImage& image) {
    GrayImage small = image.resize(9, 8);

    uint64_t hash = 0;
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            if (small.pixels[y][x] > small.pixels[y][x + 1]) {
                hash |= (1ULL << (y * 8 + x));
            }
        }
    }
    return hash;
}

uint64_t computePHash(const GrayImage& image) {
    const int N = 32;
    const int LOW = 8;
    GrayImage small = image.resize(N, N);

    double rowDct[N][LOW];
    for (int y = 0; y < N; ++y) {
        for (int u = 0; u < LOW; ++u) {
            double alpha = (u == 0) ? std::sqrt(1.0 / N) : std::sqrt(2.0 / N);
            double sum = 0.0;
            for (int x = 0; x < N; ++x) {
                sum += small.pixels[y][x] * std::cos(((2.0 * x + 1.0) * u * PI) / (2.0 * N));
            }
            rowDct[y][u] = alpha * sum;
        }
    }

    double dct[LOW][LOW];
    std::vector<double> acValues;
    for (int v = 0; v < LOW; ++v) {
        double alpha = (v == 0) ? std::sqrt(1.0 / N) : std::sqrt(2.0 / N);
        for (int u = 0; u < LOW; ++u) {
            double sum = 0.0;
            for (int y = 0; y < N; ++y) {
                sum += rowDct[y][u] * std::cos(((2.0 * y + 1.0) * v * PI) / (2.0 * N));
            }
            dct[v][u] = alpha * sum;

            if (v != 0 || u != 0) {
                acValues.push_back(dct[v][u]);
            }
        }
    }

    std::sort(acValues.begin(), acValues.end());
    double median = acValues[acValues.size() / 2];

    uint64_t hash = 0;
    for (int v = 0; v < LOW; ++v) {
        for (int u = 0; u < LOW; ++u) {
            if ((v != 0 || u != 0) && dct[v][u] > median) {
                hash |= (1ULL << (v * LOW + u));
            }
        }
    }
    return hash;
}

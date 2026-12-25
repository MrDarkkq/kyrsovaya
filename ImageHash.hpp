#pragma once

#include "GrayImage.hpp"
#include <cstdint>

int hammingDistance(uint64_t hash1, uint64_t hash2);

uint64_t computeAHash(const GrayImage& image);

uint64_t computeDHash(const GrayImage& image);

uint64_t computePHash(const GrayImage& image);

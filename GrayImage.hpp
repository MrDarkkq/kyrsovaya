#pragma once

#include <vector>

double clampDouble(double value, double minVal, double maxVal);

int clampInt(int value, int minVal, int maxVal);

struct GrayImage {
    int width = 0;
    int height = 0;
    std::vector<std::vector<double>> pixels; // pixels[y][x]

    GrayImage(int w, int h);

    GrayImage resize(int newWidth, int newHeight) const;
};

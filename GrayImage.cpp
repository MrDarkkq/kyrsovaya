#include "GrayImage.hpp"

#include <cmath>

double clampDouble(double value, double minVal, double maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

int clampInt(int value, int minVal, int maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

GrayImage::GrayImage(int w, int h) {
    width = w;
    height = h;
    pixels.assign(height, std::vector<double>(width, 0.0));
}

GrayImage GrayImage::resize(int newWidth, int newHeight) const {
    GrayImage result(newWidth, newHeight);

    for (int y = 0; y < newHeight; ++y) {
        double srcY = (y + 0.5) * height / newHeight - 0.5;
        srcY = clampDouble(srcY, 0.0, static_cast<double>(height - 1));
        int y0 = static_cast<int>(std::floor(srcY));
        int y1 = clampInt(y0 + 1, 0, height - 1);
        double dy = srcY - y0;

        for (int x = 0; x < newWidth; ++x) {
            double srcX = (x + 0.5) * width / newWidth - 0.5;
            srcX = clampDouble(srcX, 0.0, static_cast<double>(width - 1));
            int x0 = static_cast<int>(std::floor(srcX));
            int x1 = clampInt(x0 + 1, 0, width - 1);
            double dx = srcX - x0;

            double top = pixels[y0][x0] * (1.0 - dx) + pixels[y0][x1] * dx;
            double bottom = pixels[y1][x0] * (1.0 - dx) + pixels[y1][x1] * dx;
            result.pixels[y][x] = top * (1.0 - dy) + bottom * dy;
        }
    }

    return result;
}

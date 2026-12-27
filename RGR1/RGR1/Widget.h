#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <vector>
#include <string>

#include "Graph.h"

class Widget
{
private:
    double xMin;
    double xMax;
    double yMin;
    double yMax;

    static double calculateGridStep(double range);

    static int mapX(
        double x,
        const RECT& area,
        double minValue,
        double maxValue
    );

    static int mapY(
        double y,
        const RECT& area,
        double minValue,
        double maxValue
    );

    static std::wstring formatNumber(double value);

public:
    Widget();

    void setXRange(double minimum, double maximum);

    void setYRange(double minimum, double maximum);

    void setViewRange(
        double minX,
        double maxX,
        double minY,
        double maxY
    );

    void zoom(double factor);

    void resetView();

    void draw(
        HDC hdc,
        const RECT& bounds,
        const std::vector<Graph>& graphs
    ) const;
};
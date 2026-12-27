#pragma once

#include <string>
#include <vector>

#include "Graph.h"

class FileService
{
public:
    static bool loadPoints(
        const std::wstring& fileName,
        std::vector<GraphPoint>& points,
        std::wstring& error
    );
};
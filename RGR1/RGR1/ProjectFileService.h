#pragma once

#include <string>
#include <vector>

#include "Graph.h"

class ProjectFileService
{
public:
    static bool saveProject(
        const std::wstring& fileName,
        const std::vector<Graph>& graphs,
        std::wstring& error
    );

    static bool loadProject(
        const std::wstring& fileName,
        std::vector<Graph>& graphs,
        std::wstring& error
    );
};
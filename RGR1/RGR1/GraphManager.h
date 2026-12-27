#pragma once

#include <vector>
#include <string>
#include <cstddef>

#include "Graph.h"

class GraphManager
{
private:
    std::vector<Graph> graphs;

    bool calculateGraph(
        Graph& graph,
        double xMin,
        double xMax,
        std::size_t sampleCount
    );

public:
    std::size_t addGraph(
        const std::wstring& name,
        const std::wstring& expression,
        double xMin = -10.0,
        double xMax = 10.0,
        std::size_t sampleCount = 1000
    );

    std::size_t addDataGraph(
        const std::wstring& name,
        const std::vector<GraphPoint>& points
    );

    bool removeGraph(std::size_t index);

    bool setGraphName(
        std::size_t index,
        const std::wstring& name
    );

    bool updateExpression(
        std::size_t index,
        const std::wstring& expression,
        double xMin,
        double xMax,
        std::size_t sampleCount = 1000
    );

    bool setGraphColor(
        std::size_t index,
        unsigned char red,
        unsigned char green,
        unsigned char blue
    );

    bool setGraphVisibility(
        std::size_t index,
        bool visible
    );

    bool recalculateGraph(
        std::size_t index,
        double xMin,
        double xMax,
        std::size_t sampleCount = 1000
    );

    void recalculateAll(
        double xMin,
        double xMax,
        std::size_t sampleCount = 1000
    );

    void replaceGraphs(
        const std::vector<Graph>& newGraphs
    );

    void clear();

    std::size_t getCount() const;

    const Graph* getGraph(std::size_t index) const;

    const std::vector<Graph>& getGraphs() const;
};
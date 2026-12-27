#include "framework.h"
#include "GraphManager.h"
#include "Calculation.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

std::size_t GraphManager::addGraph(
    const std::wstring& name,
    const std::wstring& expression,
    double xMin,
    double xMax,
    std::size_t sampleCount)
{
    Graph graph(name, expression);

    static const GraphColor colors[] =
    {
        { 40, 120, 220 },
        { 220, 70, 70 },
        { 40, 170, 100 },
        { 150, 90, 200 },
        { 230, 150, 40 },
        { 40, 170, 180 }
    };

    const std::size_t colorCount =
        sizeof(colors) / sizeof(colors[0]);

    const GraphColor& selectedColor =
        colors[graphs.size() % colorCount];

    graph.setColor(
        selectedColor.red,
        selectedColor.green,
        selectedColor.blue
    );

    graphs.push_back(std::move(graph));

    std::size_t index = graphs.size() - 1;

    recalculateGraph(
        index,
        xMin,
        xMax,
        sampleCount
    );

    return index;
}

std::size_t GraphManager::addDataGraph(
    const std::wstring& name,
    const std::vector<GraphPoint>& points)
{
    Graph graph(name, L"Imported data");

    static const GraphColor colors[] =
    {
        { 40, 120, 220 },
        { 220, 70, 70 },
        { 40, 170, 100 },
        { 150, 90, 200 },
        { 230, 150, 40 },
        { 40, 170, 180 }
    };

    const std::size_t colorCount =
        sizeof(colors) / sizeof(colors[0]);

    const GraphColor& color =
        colors[graphs.size() % colorCount];

    graph.setColor(
        color.red,
        color.green,
        color.blue
    );

    graph.setPoints(points);

    graphs.push_back(std::move(graph));

    return graphs.size() - 1;
}

bool GraphManager::removeGraph(std::size_t index)
{
    if (index >= graphs.size())
        return false;

    graphs.erase(graphs.begin() + index);

    return true;
}

bool GraphManager::setGraphName(
    std::size_t index,
    const std::wstring& name)
{
    if (index >= graphs.size())
        return false;

    graphs[index].setName(name);

    return true;
}

bool GraphManager::updateExpression(
    std::size_t index,
    const std::wstring& expression,
    double xMin,
    double xMax,
    std::size_t sampleCount)
{
    if (index >= graphs.size())
        return false;

    graphs[index].setExpression(expression);

    return recalculateGraph(
        index,
        xMin,
        xMax,
        sampleCount
    );
}

bool GraphManager::setGraphColor(
    std::size_t index,
    unsigned char red,
    unsigned char green,
    unsigned char blue)
{
    if (index >= graphs.size())
        return false;

    graphs[index].setColor(red, green, blue);

    return true;
}

bool GraphManager::setGraphVisibility(
    std::size_t index,
    bool visible)
{
    if (index >= graphs.size())
        return false;

    graphs[index].setVisible(visible);

    return true;
}

bool GraphManager::calculateGraph(
    Graph& graph,
    double xMin,
    double xMax,
    std::size_t sampleCount)
{
    if (!std::isfinite(xMin) ||
        !std::isfinite(xMax) ||
        xMax <= xMin)
    {
        return false;
    }

    if (graph.getExpression() == L"Imported data")
        return true;

    sampleCount = (std::clamp)(
        sampleCount,
        static_cast<std::size_t>(2),
        static_cast<std::size_t>(100000)
        );

    std::vector<GraphPoint> points;

    points.reserve(sampleCount);

    const double step =
        (xMax - xMin) /
        static_cast<double>(sampleCount - 1);

    const double invalidValue =
        std::numeric_limits<double>::quiet_NaN();

    for (std::size_t i = 0; i < sampleCount; i++)
    {
        double x =
            xMin + step * static_cast<double>(i);

        double y = 0.0;

        std::wstring error;

        bool success = Calculation::evaluate(
            graph.getExpression(),
            x,
            y,
            error
        );

        if (success && std::isfinite(y))
        {
            points.push_back({ x, y });
        }
        else
        {
            points.push_back({ x, invalidValue });
        }
    }

    graph.setPoints(points);

    return true;
}

bool GraphManager::recalculateGraph(
    std::size_t index,
    double xMin,
    double xMax,
    std::size_t sampleCount)
{
    if (index >= graphs.size())
        return false;

    return calculateGraph(
        graphs[index],
        xMin,
        xMax,
        sampleCount
    );
}

void GraphManager::recalculateAll(
    double xMin,
    double xMax,
    std::size_t sampleCount)
{
    for (Graph& graph : graphs)
    {
        calculateGraph(
            graph,
            xMin,
            xMax,
            sampleCount
        );
    }
}

void GraphManager::replaceGraphs(
    const std::vector<Graph>& newGraphs)
{
    graphs = newGraphs;
}

void GraphManager::clear()
{
    graphs.clear();
}

std::size_t GraphManager::getCount() const
{
    return graphs.size();
}

const Graph* GraphManager::getGraph(
    std::size_t index) const
{
    if (index >= graphs.size())
        return nullptr;

    return &graphs[index];
}

const std::vector<Graph>& GraphManager::getGraphs() const
{
    return graphs;
}
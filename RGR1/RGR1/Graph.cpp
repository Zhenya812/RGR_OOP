#include "framework.h"
#include "Graph.h"

Graph::Graph(
    const std::wstring& graphName,
    const std::wstring& graphExpression)
{
    name = graphName;
    expression = graphExpression;

    color.red = 40;
    color.green = 120;
    color.blue = 220;

    visible = true;
}

void Graph::setName(const std::wstring& graphName)
{
    name = graphName;
}

void Graph::setExpression(const std::wstring& graphExpression)
{
    expression = graphExpression;
}

void Graph::setColor(
    unsigned char red,
    unsigned char green,
    unsigned char blue)
{
    color.red = red;
    color.green = green;
    color.blue = blue;
}

void Graph::setVisible(bool state)
{
    visible = state;
}

void Graph::setPoints(
    const std::vector<GraphPoint>& graphPoints)
{
    points = graphPoints;
}

const std::wstring& Graph::getName() const
{
    return name;
}

const std::wstring& Graph::getExpression() const
{
    return expression;
}

GraphColor Graph::getColor() const
{
    return color;
}

bool Graph::isVisible() const
{
    return visible;
}

const std::vector<GraphPoint>& Graph::getPoints() const
{
    return points;
}

void Graph::clearPoints()
{
    points.clear();
}
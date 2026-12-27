#pragma once

#include <string>
#include <vector>

struct GraphPoint
{
    double x;
    double y;
};

struct GraphColor
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

class Graph
{
private:
    std::wstring name;
    std::wstring expression;

    GraphColor color;

    std::vector<GraphPoint> points;

    bool visible;

public:
    Graph(
        const std::wstring& graphName = L"Graph",
        const std::wstring& graphExpression = L"sin(x)"
    );

    void setName(const std::wstring& graphName);

    void setExpression(const std::wstring& graphExpression);

    void setColor(
        unsigned char red,
        unsigned char green,
        unsigned char blue
    );

    void setVisible(bool state);

    void setPoints(
        const std::vector<GraphPoint>& graphPoints
    );

    const std::wstring& getName() const;

    const std::wstring& getExpression() const;

    GraphColor getColor() const;

    bool isVisible() const;

    const std::vector<GraphPoint>& getPoints() const;

    void clearPoints();
};
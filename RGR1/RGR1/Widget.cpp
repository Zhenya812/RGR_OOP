#include "framework.h"
#include "Widget.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

Widget::Widget()
{
    xMin = -10.0;
    xMax = 10.0;
    yMin = -10.0;
    yMax = 10.0;
}

double Widget::calculateGridStep(double range)
{
    if (range <= 0.0)
        return 1.0;

    double rawStep = range / 10.0;

    double power = std::pow(
        10.0,
        std::floor(std::log10(rawStep))
    );

    double normalized = rawStep / power;

    if (normalized <= 1.0)
        return power;

    if (normalized <= 2.0)
        return 2.0 * power;

    if (normalized <= 5.0)
        return 5.0 * power;

    return 10.0 * power;
}

int Widget::mapX(
    double x,
    const RECT& area,
    double minValue,
    double maxValue)
{
    double position =
        area.left +
        (x - minValue) /
        (maxValue - minValue) *
        (area.right - area.left);

    position = (std::clamp)(
        position,
        -1000000.0,
        1000000.0
        );

    return static_cast<int>(position);
}

int Widget::mapY(
    double y,
    const RECT& area,
    double minValue,
    double maxValue)
{
    double position =
        area.bottom -
        (y - minValue) /
        (maxValue - minValue) *
        (area.bottom - area.top);

    position = (std::clamp)(
        position,
        -1000000.0,
        1000000.0
        );

    return static_cast<int>(position);
}

std::wstring Widget::formatNumber(double value)
{
    if (std::abs(value) < 0.0000001)
        value = 0.0;

    std::wostringstream stream;

    stream << std::setprecision(4) << value;

    return stream.str();
}

void Widget::setXRange(double minimum, double maximum)
{
    if (std::isfinite(minimum) &&
        std::isfinite(maximum) &&
        maximum > minimum)
    {
        xMin = minimum;
        xMax = maximum;
    }
}

void Widget::setYRange(double minimum, double maximum)
{
    if (std::isfinite(minimum) &&
        std::isfinite(maximum) &&
        maximum > minimum)
    {
        yMin = minimum;
        yMax = maximum;
    }
}

void Widget::setViewRange(
    double minX,
    double maxX,
    double minY,
    double maxY)
{
    setXRange(minX, maxX);
    setYRange(minY, maxY);
}

void Widget::zoom(double factor)
{
    if (!std::isfinite(factor) || factor <= 0.0)
        return;

    double centerX = (xMin + xMax) / 2.0;
    double centerY = (yMin + yMax) / 2.0;

    double halfWidth = (xMax - xMin) * factor / 2.0;
    double halfHeight = (yMax - yMin) * factor / 2.0;

    if (!std::isfinite(halfWidth) ||
        !std::isfinite(halfHeight) ||
        halfWidth < 0.000000001 ||
        halfHeight < 0.000000001 ||
        halfWidth > 1.0e12 ||
        halfHeight > 1.0e12)
    {
        return;
    }

    xMin = centerX - halfWidth;
    xMax = centerX + halfWidth;

    yMin = centerY - halfHeight;
    yMax = centerY + halfHeight;
}

void Widget::resetView()
{
    xMin = -10.0;
    xMax = 10.0;
    yMin = -10.0;
    yMax = 10.0;
}

void Widget::draw(
    HDC hdc,
    const RECT& bounds,
    const std::vector<Graph>& graphs) const
{
    if (hdc == nullptr)
        return;

    FillRect(
        hdc,
        &bounds,
        GetSysColorBrush(COLOR_WINDOW)
    );

    int width = bounds.right - bounds.left;
    int height = bounds.bottom - bounds.top;

    if (width < 180 || height < 120)
        return;

    RECT widgetArea;

    widgetArea.left = bounds.left + 65;
    widgetArea.top = bounds.top + 20;
    widgetArea.right = bounds.right - 20;
    widgetArea.bottom = bounds.bottom - 45;

    HPEN gridPen = CreatePen(
        PS_SOLID,
        1,
        RGB(225, 230, 237)
    );

    HGDIOBJ oldPen = SelectObject(hdc, gridPen);

    double xStep = calculateGridStep(xMax - xMin);
    double yStep = calculateGridStep(yMax - yMin);

    int count = 0;

    double firstX = std::ceil(xMin / xStep) * xStep;

    for (double x = firstX;
        x <= xMax + xStep * 0.000000001 && count < 500;
        x += xStep, count++)
    {
        int pixelX = mapX(x, widgetArea, xMin, xMax);

        MoveToEx(hdc, pixelX, widgetArea.top, nullptr);

        LineTo(hdc, pixelX, widgetArea.bottom);
    }

    count = 0;

    double firstY = std::ceil(yMin / yStep) * yStep;

    for (double y = firstY;
        y <= yMax + yStep * 0.000000001 && count < 500;
        y += yStep, count++)
    {
        int pixelY = mapY(y, widgetArea, yMin, yMax);

        MoveToEx(hdc, widgetArea.left, pixelY, nullptr);

        LineTo(hdc, widgetArea.right, pixelY);
    }

    SelectObject(hdc, oldPen);
    DeleteObject(gridPen);

    HPEN axisPen = CreatePen(
        PS_SOLID,
        2,
        RGB(55, 65, 81)
    );

    oldPen = SelectObject(hdc, axisPen);

    int xAxisY = mapY(0.0, widgetArea, yMin, yMax);
    int yAxisX = mapX(0.0, widgetArea, xMin, xMax);

    if (xAxisY < widgetArea.top || xAxisY > widgetArea.bottom)
        xAxisY = widgetArea.bottom;

    if (yAxisX < widgetArea.left || yAxisX > widgetArea.right)
        yAxisX = widgetArea.left;

    MoveToEx(hdc, widgetArea.left, xAxisY, nullptr);
    LineTo(hdc, widgetArea.right, xAxisY);

    MoveToEx(hdc, yAxisX, widgetArea.top, nullptr);
    LineTo(hdc, yAxisX, widgetArea.bottom);

    SelectObject(hdc, oldPen);
    DeleteObject(axisPen);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(55, 65, 81));

    count = 0;

    for (double x = firstX;
        x <= xMax + xStep * 0.000000001 && count < 500;
        x += xStep, count++)
    {
        int pixelX = mapX(x, widgetArea, xMin, xMax);

        std::wstring label = formatNumber(x);

        SIZE textSize{};

        GetTextExtentPoint32W(
            hdc,
            label.c_str(),
            static_cast<int>(label.size()),
            &textSize
        );

        TextOutW(
            hdc,
            pixelX - textSize.cx / 2,
            widgetArea.bottom + 7,
            label.c_str(),
            static_cast<int>(label.size())
        );
    }

    count = 0;

    for (double y = firstY;
        y <= yMax + yStep * 0.000000001 && count < 500;
        y += yStep, count++)
    {
        int pixelY = mapY(y, widgetArea, yMin, yMax);

        std::wstring label = formatNumber(y);

        SIZE textSize{};

        GetTextExtentPoint32W(
            hdc,
            label.c_str(),
            static_cast<int>(label.size()),
            &textSize
        );

        TextOutW(
            hdc,
            widgetArea.left - textSize.cx - 8,
            pixelY - textSize.cy / 2,
            label.c_str(),
            static_cast<int>(label.size())
        );
    }

    TextOutW(
        hdc,
        widgetArea.right - 12,
        widgetArea.bottom + 22,
        L"X",
        1
    );

    TextOutW(
        hdc,
        widgetArea.left - 20,
        widgetArea.top,
        L"Y",
        1
    );

    HPEN borderPen = CreatePen(
        PS_SOLID,
        1,
        RGB(180, 190, 205)
    );

    oldPen = SelectObject(hdc, borderPen);

    HGDIOBJ oldBrush = SelectObject(
        hdc,
        GetStockObject(HOLLOW_BRUSH)
    );

    Rectangle(
        hdc,
        widgetArea.left,
        widgetArea.top,
        widgetArea.right,
        widgetArea.bottom
    );

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);

    DeleteObject(borderPen);

    int savedDC = SaveDC(hdc);

    IntersectClipRect(
        hdc,
        widgetArea.left,
        widgetArea.top,
        widgetArea.right,
        widgetArea.bottom
    );

    for (const Graph& graph : graphs)
    {
        if (!graph.isVisible())
            continue;

        const std::vector<GraphPoint>& points =
            graph.getPoints();

        if (points.size() < 2)
            continue;

        GraphColor color = graph.getColor();

        HPEN graphPen = CreatePen(
            PS_SOLID,
            2,
            RGB(color.red, color.green, color.blue)
        );

        if (graphPen == nullptr)
            continue;

        HGDIOBJ previousPen = SelectObject(hdc, graphPen);

        bool hasPreviousPoint = false;

        for (const GraphPoint& point : points)
        {
            if (!std::isfinite(point.x) ||
                !std::isfinite(point.y))
            {
                hasPreviousPoint = false;
                continue;
            }

            int pixelX = mapX(
                point.x,
                widgetArea,
                xMin,
                xMax
            );

            int pixelY = mapY(
                point.y,
                widgetArea,
                yMin,
                yMax
            );

            if (!hasPreviousPoint)
            {
                MoveToEx(hdc, pixelX, pixelY, nullptr);
                hasPreviousPoint = true;
            }
            else
            {
                LineTo(hdc, pixelX, pixelY);
            }
        }

        SelectObject(hdc, previousPen);
        DeleteObject(graphPen);
    }

    if (savedDC != 0)
        RestoreDC(hdc, savedDC);
}
#include "framework.h"
#include "ProjectFileService.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cmath>
#include <climits>
#include <cstring>
#include <utility>
#include <windows.h>

namespace
{
    constexpr std::uint32_t PROJECT_VERSION = 1;

    constexpr std::uint32_t MAX_GRAPHS = 10000;
    constexpr std::uint32_t MAX_STRING_SIZE = 1024 * 1024;

    constexpr std::uint64_t MAX_POINTS_PER_GRAPH = 1000000;
    constexpr std::uint64_t MAX_TOTAL_POINTS = 5000000;

    const char PROJECT_MAGIC[8] =
    {
        'F', 'P', 'L', 'O', 'T', 'P', 'R', 'J'
    };

    bool toUtf8(
        const std::wstring& text,
        std::string& result)
    {
        if (text.empty())
        {
            result.clear();
            return true;
        }

        if (text.size() > static_cast<std::size_t>(INT_MAX))
            return false;

        int requiredSize = WideCharToMultiByte(
            CP_UTF8,
            WC_ERR_INVALID_CHARS,
            text.data(),
            static_cast<int>(text.size()),
            nullptr,
            0,
            nullptr,
            nullptr
        );

        if (requiredSize <= 0)
            return false;

        result.resize(requiredSize);

        return WideCharToMultiByte(
            CP_UTF8,
            WC_ERR_INVALID_CHARS,
            text.data(),
            static_cast<int>(text.size()),
            result.data(),
            requiredSize,
            nullptr,
            nullptr
        ) == requiredSize;
    }

    bool fromUtf8(
        const std::string& text,
        std::wstring& result)
    {
        if (text.empty())
        {
            result.clear();
            return true;
        }

        int requiredSize = MultiByteToWideChar(
            CP_UTF8,
            MB_ERR_INVALID_CHARS,
            text.data(),
            static_cast<int>(text.size()),
            nullptr,
            0
        );

        if (requiredSize <= 0)
            return false;

        result.resize(requiredSize);

        return MultiByteToWideChar(
            CP_UTF8,
            MB_ERR_INVALID_CHARS,
            text.data(),
            static_cast<int>(text.size()),
            result.data(),
            requiredSize
        ) == requiredSize;
    }

    template<typename T>
    bool writeValue(
        std::ofstream& file,
        const T& value)
    {
        file.write(
            reinterpret_cast<const char*>(&value),
            sizeof(T)
        );

        return file.good();
    }

    template<typename T>
    bool readValue(
        std::ifstream& file,
        T& value)
    {
        file.read(
            reinterpret_cast<char*>(&value),
            sizeof(T)
        );

        return file.good();
    }

    bool writeString(
        std::ofstream& file,
        const std::wstring& text)
    {
        std::string utf8;

        if (!toUtf8(text, utf8))
            return false;

        if (utf8.size() > MAX_STRING_SIZE)
            return false;

        std::uint32_t length =
            static_cast<std::uint32_t>(utf8.size());

        if (!writeValue(file, length))
            return false;

        if (length > 0)
        {
            file.write(
                utf8.data(),
                length
            );
        }

        return file.good();
    }

    bool readString(
        std::ifstream& file,
        std::wstring& text)
    {
        std::uint32_t length = 0;

        if (!readValue(file, length))
            return false;

        if (length > MAX_STRING_SIZE)
            return false;

        std::string utf8(length, '\0');

        if (length > 0)
        {
            file.read(
                utf8.data(),
                length
            );

            if (!file.good())
                return false;
        }

        return fromUtf8(utf8, text);
    }
}

bool ProjectFileService::saveProject(
    const std::wstring& fileName,
    const std::vector<Graph>& graphs,
    std::wstring& error)
{
    error.clear();

    if (graphs.size() > MAX_GRAPHS)
    {
        error = L"Too many graphs in the project.";
        return false;
    }

    std::uint64_t totalPoints = 0;

    for (const Graph& graph : graphs)
    {
        const auto& points = graph.getPoints();

        if (points.size() > MAX_POINTS_PER_GRAPH)
        {
            error = L"Too many points in one graph.";
            return false;
        }

        if (totalPoints > MAX_TOTAL_POINTS - points.size())
        {
            error = L"Too many points in the project.";
            return false;
        }

        totalPoints += points.size();

        for (const GraphPoint& point : points)
        {
            if (!std::isfinite(point.x) ||
                (!std::isfinite(point.y) &&
                    !std::isnan(point.y)))
            {
                error = L"Invalid graph point.";
                return false;
            }
        }
    }

    std::ofstream file(
        std::filesystem::path(fileName),
        std::ios::binary | std::ios::trunc
    );

    if (!file.is_open())
    {
        error = L"Cannot create the project file.";
        return false;
    }

    file.write(
        PROJECT_MAGIC,
        sizeof(PROJECT_MAGIC)
    );

    std::uint32_t version = PROJECT_VERSION;

    std::uint32_t graphCount =
        static_cast<std::uint32_t>(graphs.size());

    if (!file.good() ||
        !writeValue(file, version) ||
        !writeValue(file, graphCount))
    {
        error = L"Cannot write project information.";
        return false;
    }

    for (const Graph& graph : graphs)
    {
        if (!writeString(file, graph.getName()) ||
            !writeString(file, graph.getExpression()))
        {
            error = L"Cannot save graph information.";
            return false;
        }

        GraphColor color = graph.getColor();

        std::uint8_t red = color.red;
        std::uint8_t green = color.green;
        std::uint8_t blue = color.blue;

        std::uint8_t visible =
            graph.isVisible() ? 1 : 0;

        if (!writeValue(file, red) ||
            !writeValue(file, green) ||
            !writeValue(file, blue) ||
            !writeValue(file, visible))
        {
            error = L"Cannot save graph settings.";
            return false;
        }

        const auto& points = graph.getPoints();

        std::uint64_t pointCount =
            static_cast<std::uint64_t>(points.size());

        if (!writeValue(file, pointCount))
        {
            error = L"Cannot save graph coordinates.";
            return false;
        }

        for (const GraphPoint& point : points)
        {
            if (!writeValue(file, point.x) ||
                !writeValue(file, point.y))
            {
                error = L"Cannot save graph coordinates.";
                return false;
            }
        }
    }

    file.flush();

    if (!file.good())
    {
        error = L"An error occurred while saving the project.";
        return false;
    }

    file.close();

    if (file.fail())
    {
        error = L"Cannot finish saving the project.";
        return false;
    }

    return true;
}

bool ProjectFileService::loadProject(
    const std::wstring& fileName,
    std::vector<Graph>& graphs,
    std::wstring& error)
{
    error.clear();

    std::ifstream file(
        std::filesystem::path(fileName),
        std::ios::binary
    );

    if (!file.is_open())
    {
        error = L"Cannot open the project file.";
        return false;
    }

    char magic[8]{};

    file.read(
        magic,
        sizeof(magic)
    );

    if (!file.good() ||
        std::memcmp(magic, PROJECT_MAGIC, sizeof(magic)) != 0)
    {
        error = L"Invalid project file.";
        return false;
    }

    std::uint32_t version = 0;
    std::uint32_t graphCount = 0;

    if (!readValue(file, version) ||
        !readValue(file, graphCount))
    {
        error = L"Cannot read project information.";
        return false;
    }

    if (version != PROJECT_VERSION)
    {
        error = L"Unsupported project file version.";
        return false;
    }

    if (graphCount > MAX_GRAPHS)
    {
        error = L"Invalid number of graphs.";
        return false;
    }

    std::vector<Graph> loadedGraphs;

    loadedGraphs.reserve(graphCount);

    std::uint64_t totalPoints = 0;

    for (std::uint32_t i = 0; i < graphCount; i++)
    {
        std::wstring name;
        std::wstring expression;

        if (!readString(file, name) ||
            !readString(file, expression))
        {
            error = L"Cannot read graph information.";
            return false;
        }

        std::uint8_t red = 0;
        std::uint8_t green = 0;
        std::uint8_t blue = 0;
        std::uint8_t visible = 0;

        if (!readValue(file, red) ||
            !readValue(file, green) ||
            !readValue(file, blue) ||
            !readValue(file, visible))
        {
            error = L"Cannot read graph settings.";
            return false;
        }

        if (visible > 1)
        {
            error = L"Invalid graph visibility setting.";
            return false;
        }

        std::uint64_t pointCount = 0;

        if (!readValue(file, pointCount))
        {
            error = L"Cannot read graph coordinates.";
            return false;
        }

        if (pointCount > MAX_POINTS_PER_GRAPH ||
            pointCount > MAX_TOTAL_POINTS - totalPoints)
        {
            error = L"Invalid number of graph points.";
            return false;
        }

        totalPoints += pointCount;

        Graph graph(name, expression);

        graph.setColor(red, green, blue);
        graph.setVisible(visible != 0);

        std::vector<GraphPoint> points;

        points.reserve(static_cast<std::size_t>(pointCount));

        for (std::uint64_t j = 0; j < pointCount; j++)
        {
            GraphPoint point{};

            if (!readValue(file, point.x) ||
                !readValue(file, point.y))
            {
                error = L"Cannot read graph coordinates.";
                return false;
            }

            if (!std::isfinite(point.x) ||
                (!std::isfinite(point.y) &&
                    !std::isnan(point.y)))
            {
                error = L"Invalid coordinate data.";
                return false;
            }

            points.push_back(point);
        }

        graph.setPoints(points);

        loadedGraphs.push_back(std::move(graph));
    }

    if (file.peek() != std::char_traits<char>::eof())
    {
        error = L"Unexpected data in the project file.";
        return false;
    }

    if (file.bad())
    {
        error = L"An error occurred while reading the project.";
        return false;
    }

    graphs = std::move(loadedGraphs);

    return true;
}
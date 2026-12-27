#include "framework.h"
#include "FileService.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <cerrno>
#include <utility>

namespace
{
    std::string trim(const std::string& text)
    {
        const std::string whitespace = " \t\r\n";

        size_t first = text.find_first_not_of(whitespace);

        if (first == std::string::npos)
            return "";

        size_t last = text.find_last_not_of(whitespace);

        return text.substr(first, last - first + 1);
    }

    bool parseNumber(
        const std::string& text,
        double& result)
    {
        std::string value = trim(text);

        if (value.empty())
            return false;

        char* end = nullptr;

        errno = 0;

        double number = std::strtod(
            value.c_str(),
            &end
        );

        if (end == value.c_str() ||
            errno == ERANGE ||
            !std::isfinite(number))
        {
            return false;
        }

        while (*end != '\0' &&
            std::isspace(static_cast<unsigned char>(*end)))
        {
            end++;
        }

        if (*end != '\0')
            return false;

        result = number;

        return true;
    }

    bool isHeaderLine(const std::string& line)
    {
        std::string value = trim(line);

        for (char& c : value)
        {
            c = static_cast<char>(
                std::tolower(static_cast<unsigned char>(c))
                );
        }

        return value == "x,y" ||
            value == "x, y" ||
            value == "x;y" ||
            value == "x; y" ||
            value == "x\ty" ||
            value == "x y";
    }

    bool parsePoint(
        const std::string& line,
        double& x,
        double& y)
    {
        char delimiter = '\0';

        if (line.find(';') != std::string::npos)
            delimiter = ';';
        else if (line.find('\t') != std::string::npos)
            delimiter = '\t';
        else if (line.find(',') != std::string::npos)
            delimiter = ',';

        std::string first;
        std::string second;

        if (delimiter != '\0')
        {
            size_t position = line.find(delimiter);

            if (position == std::string::npos)
                return false;

            if (line.find(delimiter, position + 1) !=
                std::string::npos)
            {
                return false;
            }

            first = line.substr(0, position);
            second = line.substr(position + 1);

            if (delimiter == ';')
            {
                for (char& c : first)
                {
                    if (c == ',')
                        c = '.';
                }

                for (char& c : second)
                {
                    if (c == ',')
                        c = '.';
                }
            }
        }
        else
        {
            std::istringstream stream(line);

            std::string extra;

            if (!(stream >> first >> second))
                return false;

            if (stream >> extra)
                return false;
        }

        return parseNumber(first, x) &&
            parseNumber(second, y);
    }
}

bool FileService::loadPoints(
    const std::wstring& fileName,
    std::vector<GraphPoint>& points,
    std::wstring& error)
{
    error.clear();

    std::ifstream file(
        std::filesystem::path(fileName),
        std::ios::binary
    );

    if (!file.is_open())
    {
        error = L"Cannot open the selected file.";
        return false;
    }

    std::vector<GraphPoint> loadedPoints;

    std::string line;

    size_t lineNumber = 0;

    while (std::getline(file, line))
    {
        lineNumber++;

        if (lineNumber == 1 &&
            line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF)
        {
            line.erase(0, 3);
        }

        line = trim(line);

        if (line.empty() || line[0] == '#')
            continue;

        double x = 0.0;
        double y = 0.0;

        if (!parsePoint(line, x, y))
        {
            if (loadedPoints.empty() &&
                isHeaderLine(line))
            {
                continue;
            }

            error =
                L"Invalid coordinate data at line " +
                std::to_wstring(lineNumber) +
                L".";

            return false;
        }

        loadedPoints.push_back({ x, y });
    }

    if (file.bad())
    {
        error = L"An error occurred while reading the file.";
        return false;
    }

    if (loadedPoints.size() < 2)
    {
        error = L"The file must contain at least two points.";
        return false;
    }

    points = std::move(loadedPoints);

    return true;
}
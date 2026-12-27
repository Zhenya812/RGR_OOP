#pragma once

#include <string>

class Calculation
{
public:
    static bool evaluate(
        const std::wstring& expression,
        double x,
        double& result,
        std::wstring& error
    );
};
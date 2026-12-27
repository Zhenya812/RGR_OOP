#include "framework.h"
#include "Calculation.h"

#include <cmath>
#include <cwctype>
#include <cwchar>
#include <cstdlib>
#include <cerrno>
#include <string>

namespace
{
    class Parser
    {
    private:
        const std::wstring& expression;
        size_t position = 0;
        double xValue;
        std::wstring error;

        void skipSpaces()
        {
            while (position < expression.size() &&
                iswspace(expression[position]))
            {
                position++;
            }
        }

        bool match(wchar_t symbol)
        {
            skipSpaces();

            if (position < expression.size() &&
                expression[position] == symbol)
            {
                position++;
                return true;
            }

            return false;
        }

        bool parseExpression(double& result)
        {
            if (!parseTerm(result))
                return false;

            while (true)
            {
                if (match(L'+'))
                {
                    double right;

                    if (!parseTerm(right))
                        return false;

                    result += right;
                }
                else if (match(L'-'))
                {
                    double right;

                    if (!parseTerm(right))
                        return false;

                    result -= right;
                }
                else
                {
                    break;
                }
            }

            return checkFinite(result);
        }

        bool parseTerm(double& result)
        {
            if (!parseUnary(result))
                return false;

            while (true)
            {
                if (match(L'*'))
                {
                    double right;

                    if (!parseUnary(right))
                        return false;

                    result *= right;
                }
                else if (match(L'/'))
                {
                    double right;

                    if (!parseUnary(right))
                        return false;

                    if (right == 0.0)
                    {
                        error = L"Division by zero";
                        return false;
                    }

                    result /= right;
                }
                else
                {
                    break;
                }
            }

            return checkFinite(result);
        }

        bool parseUnary(double& result)
        {
            if (match(L'+'))
                return parseUnary(result);

            if (match(L'-'))
            {
                if (!parseUnary(result))
                    return false;

                result = -result;
                return true;
            }

            return parsePower(result);
        }

        bool parsePower(double& result)
        {
            if (!parsePrimary(result))
                return false;

            if (match(L'^'))
            {
                double exponent;

                if (!parseUnary(exponent))
                    return false;

                result = std::pow(result, exponent);

                return checkFinite(result);
            }

            return true;
        }

        bool parsePrimary(double& result)
        {
            skipSpaces();

            if (match(L'('))
            {
                if (!parseExpression(result))
                    return false;

                if (!match(L')'))
                {
                    error = L"Missing closing parenthesis";
                    return false;
                }

                return true;
            }

            if (position < expression.size() &&
                (iswdigit(expression[position]) ||
                    expression[position] == L'.'))
            {
                return parseNumber(result);
            }

            if (position < expression.size() &&
                iswalpha(expression[position]))
            {
                return parseIdentifier(result);
            }

            error = L"Unexpected symbol";
            return false;
        }

        bool parseNumber(double& result)
        {
            const wchar_t* start =
                expression.c_str() + position;

            wchar_t* end = nullptr;

            errno = 0;

            result = std::wcstod(start, &end);

            if (end == start || errno == ERANGE)
            {
                error = L"Invalid number";
                return false;
            }

            position += static_cast<size_t>(end - start);

            return checkFinite(result);
        }

        bool parseIdentifier(double& result)
        {
            skipSpaces();

            size_t start = position;

            while (position < expression.size() &&
                iswalpha(expression[position]))
            {
                position++;
            }

            std::wstring name =
                expression.substr(start, position - start);

            for (wchar_t& c : name)
                c = towlower(c);

            if (name == L"x")
            {
                result = xValue;
                return true;
            }

            if (name == L"pi")
            {
                result = 3.14159265358979323846;
                return true;
            }

            if (name == L"e")
            {
                result = 2.71828182845904523536;
                return true;
            }

            if (!match(L'('))
            {
                error = L"Unknown function or variable";
                return false;
            }

            double argument;

            if (!parseExpression(argument))
                return false;

            if (!match(L')'))
            {
                error = L"Missing closing parenthesis";
                return false;
            }

            if (name == L"sin")
                result = std::sin(argument);
            else if (name == L"cos")
                result = std::cos(argument);
            else if (name == L"tan")
                result = std::tan(argument);
            else if (name == L"sqrt")
            {
                if (argument < 0)
                {
                    error = L"Square root of negative number";
                    return false;
                }

                result = std::sqrt(argument);
            }
            else if (name == L"abs")
                result = std::abs(argument);
            else if (name == L"log" || name == L"ln")
            {
                if (argument <= 0)
                {
                    error = L"Logarithm argument must be positive";
                    return false;
                }

                result = std::log(argument);
            }
            else if (name == L"exp")
                result = std::exp(argument);
            else if (name == L"asin")
                result = std::asin(argument);
            else if (name == L"acos")
                result = std::acos(argument);
            else if (name == L"atan")
                result = std::atan(argument);
            else
            {
                error = L"Unsupported function";
                return false;
            }

            return checkFinite(result);
        }

        bool checkFinite(double value)
        {
            if (!std::isfinite(value))
            {
                error = L"Invalid mathematical result";
                return false;
            }

            return true;
        }

    public:
        Parser(const std::wstring& text, double x)
            : expression(text), xValue(x)
        {
        }

        bool calculate(
            double& result,
            std::wstring& outputError)
        {
            if (!parseExpression(result))
            {
                outputError = error;
                return false;
            }

            skipSpaces();

            if (position != expression.size())
            {
                outputError = L"Unexpected characters";
                return false;
            }

            if (!checkFinite(result))
            {
                outputError = error;
                return false;
            }

            return true;
        }
    };
}

bool Calculation::evaluate(
    const std::wstring& expression,
    double x,
    double& result,
    std::wstring& error)
{
    error.clear();

    Parser parser(expression, x);

    return parser.calculate(result, error);
}
#include "framework.h"
#include "MainWindow.h"

#include "FileService.h"
#include "ProjectFileService.h"

#include <commdlg.h>
#include <algorithm>
#include <cmath>
#include <cwchar>
#include <cwctype>
#include <limits>
#include <string>
#include <vector>

#pragma comment(lib, "Comdlg32.lib")

namespace
{
    std::wstring getControlText(HWND control)
    {
        int length = GetWindowTextLengthW(control);

        std::wstring text(length + 1, L'\0');

        GetWindowTextW(
            control,
            text.data(),
            length + 1
        );

        text.resize(length);

        return text;
    }

    HWND createControl(
        HWND parent,
        const wchar_t* className,
        const wchar_t* text,
        DWORD style,
        int x,
        int y,
        int width,
        int height,
        int identifier,
        DWORD extendedStyle = 0)
    {
        HWND control = CreateWindowExW(
            extendedStyle,
            className,
            text,
            WS_CHILD | WS_VISIBLE | style,
            x,
            y,
            width,
            height,
            parent,
            reinterpret_cast<HMENU>(
                static_cast<INT_PTR>(identifier)
                ),
            GetModuleHandleW(nullptr),
            nullptr
        );

        if (control != nullptr)
        {
            SendMessageW(
                control,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(
                    GetStockObject(DEFAULT_GUI_FONT)
                    ),
                TRUE
            );
        }

        return control;
    }
}

bool MainWindow::initialize(HWND window)
{
    parentWindow = window;

    createControls();

    if (!nameEdit ||
        !expressionEdit ||
        !xMinEdit ||
        !xMaxEdit ||
        !graphList)
    {
        return false;
    }

    SetWindowTextW(nameEdit, L"Graph 1");
    SetWindowTextW(expressionEdit, L"sin(x)");

    SetWindowTextW(xMinEdit, L"-10");
    SetWindowTextW(xMaxEdit, L"10");

    graphManager.addGraph(
        L"Sin(x)",
        L"sin(x)",
        xMin,
        xMax,
        1500
    );

    refreshGraphList();

    return true;
}

void MainWindow::createControls()
{
    createControl(
        parentWindow,
        L"STATIC",
        L"Name:",
        0,
        10, 12, 45, 22, 0
    );

    nameEdit = createControl(
        parentWindow,
        L"EDIT",
        L"",
        WS_BORDER | ES_AUTOHSCROLL,
        58, 8, 125, 25,
        ID_NAME_EDIT,
        WS_EX_CLIENTEDGE
    );

    createControl(
        parentWindow,
        L"STATIC",
        L"Function:",
        0,
        195, 12, 65, 22, 0
    );

    expressionEdit = createControl(
        parentWindow,
        L"EDIT",
        L"",
        WS_BORDER | ES_AUTOHSCROLL,
        263, 8, 220, 25,
        ID_EXPRESSION_EDIT,
        WS_EX_CLIENTEDGE
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Add Function",
        BS_PUSHBUTTON,
        490, 7, 90, 28,
        ID_ADD_GRAPH
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Remove",
        BS_PUSHBUTTON,
        585, 7, 85, 28,
        ID_REMOVE_GRAPH
    );

    createControl(
        parentWindow,
        L"STATIC",
        L"X Min:",
        0,
        10, 53, 45, 22, 0
    );

    xMinEdit = createControl(
        parentWindow,
        L"EDIT",
        L"-10",
        WS_BORDER | ES_AUTOHSCROLL,
        58, 49, 65, 25,
        ID_XMIN_EDIT,
        WS_EX_CLIENTEDGE
    );

    createControl(
        parentWindow,
        L"STATIC",
        L"X Max:",
        0,
        135, 53, 45, 22, 0
    );

    xMaxEdit = createControl(
        parentWindow,
        L"EDIT",
        L"10",
        WS_BORDER | ES_AUTOHSCROLL,
        183, 49, 65, 25,
        ID_XMAX_EDIT,
        WS_EX_CLIENTEDGE
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Apply",
        BS_PUSHBUTTON,
        255, 47, 75, 29,
        ID_APPLY_RANGE
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Zoom +",
        BS_PUSHBUTTON,
        340, 47, 70, 29,
        ID_ZOOM_IN
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Zoom -",
        BS_PUSHBUTTON,
        415, 47, 70, 29,
        ID_ZOOM_OUT
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Reset",
        BS_PUSHBUTTON,
        490, 47, 70, 29,
        ID_RESET_VIEW
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Color",
        BS_PUSHBUTTON,
        10, 86, 75, 29,
        ID_CHANGE_COLOR
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Show / Hide",
        BS_PUSHBUTTON,
        90, 86, 95, 29,
        ID_TOGGLE_GRAPH
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Import CSV",
        BS_PUSHBUTTON,
        190, 86, 95, 29,
        ID_LOAD_DATA
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Save Project",
        BS_PUSHBUTTON,
        290, 86, 105, 29,
        ID_SAVE_PROJECT
    );

    createControl(
        parentWindow,
        L"BUTTON",
        L"Open Project",
        BS_PUSHBUTTON,
        400, 86, 110, 29,
        ID_OPEN_PROJECT
    );

    createControl(
        parentWindow,
        L"STATIC",
        L"Graphs:",
        0,
        10, 128, 55, 22, 0
    );

    graphList = createControl(
        parentWindow,
        L"LISTBOX",
        L"",
        WS_BORDER |
        WS_VSCROLL |
        LBS_NOTIFY |
        LBS_NOINTEGRALHEIGHT,
        70, 122, 900, 60,
        ID_GRAPH_LIST,
        WS_EX_CLIENTEDGE
    );
}

void MainWindow::resize(int width, int height)
{
    if (graphList != nullptr)
    {
        int listWidth = (std::max)(200, width - 85);

        MoveWindow(
            graphList,
            70,
            122,
            listWidth,
            60,
            TRUE
        );
    }

    InvalidateRect(parentWindow, nullptr, TRUE);
}

void MainWindow::refreshGraphList()
{
    SendMessageW(
        graphList,
        LB_RESETCONTENT,
        0,
        0
    );

    const auto& graphs = graphManager.getGraphs();

    for (const Graph& graph : graphs)
    {
        std::wstring label =
            graph.getName() +
            L" - " +
            graph.getExpression();

        if (!graph.isVisible())
            label += L" [Hidden]";

        SendMessageW(
            graphList,
            LB_ADDSTRING,
            0,
            reinterpret_cast<LPARAM>(label.c_str())
        );
    }

    if (!graphs.empty())
    {
        SendMessageW(
            graphList,
            LB_SETCURSEL,
            static_cast<WPARAM>(graphs.size() - 1),
            0
        );
    }

    InvalidateRect(parentWindow, nullptr, TRUE);
}

int MainWindow::getSelectedGraphIndex() const
{
    LRESULT selected = SendMessageW(
        graphList,
        LB_GETCURSEL,
        0,
        0
    );

    if (selected == LB_ERR)
        return -1;

    return static_cast<int>(selected);
}

bool MainWindow::readDouble(
    HWND control,
    double& value) const
{
    std::wstring text = getControlText(control);

    if (text.empty())
        return false;

    wchar_t* end = nullptr;

    double result = std::wcstod(
        text.c_str(),
        &end
    );

    if (end == text.c_str() ||
        !std::isfinite(result))
    {
        return false;
    }

    while (*end != L'\0' && iswspace(*end))
        end++;

    if (*end != L'\0')
        return false;

    value = result;

    return true;
}

void MainWindow::showError(
    const std::wstring& message) const
{
    MessageBoxW(
        parentWindow,
        message.c_str(),
        L"Function Plotter",
        MB_OK | MB_ICONERROR
    );
}

void MainWindow::addFunction()
{
    std::wstring name = getControlText(nameEdit);

    std::wstring expression =
        getControlText(expressionEdit);

    if (expression.empty())
    {
        showError(L"Enter a mathematical function.");
        return;
    }

    if (name.empty())
    {
        name = L"Graph " +
            std::to_wstring(graphManager.getCount() + 1);
    }

    graphManager.addGraph(
        name,
        expression,
        xMin,
        xMax,
        1500
    );

    refreshGraphList();
}

void MainWindow::removeFunction()
{
    int index = getSelectedGraphIndex();

    if (index < 0)
    {
        showError(L"Select a graph first.");
        return;
    }

    graphManager.removeGraph(
        static_cast<std::size_t>(index)
    );

    refreshGraphList();
}

void MainWindow::changeColor()
{
    int index = getSelectedGraphIndex();

    if (index < 0)
    {
        showError(L"Select a graph first.");
        return;
    }

    const Graph* graph =
        graphManager.getGraph(index);

    if (graph == nullptr)
        return;

    GraphColor currentColor = graph->getColor();

    static COLORREF customColors[16] = {};

    CHOOSECOLORW dialog{};

    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = parentWindow;

    dialog.rgbResult = RGB(
        currentColor.red,
        currentColor.green,
        currentColor.blue
    );

    dialog.lpCustColors = customColors;
    dialog.Flags = CC_FULLOPEN | CC_RGBINIT;

    if (ChooseColorW(&dialog))
    {
        graphManager.setGraphColor(
            index,
            GetRValue(dialog.rgbResult),
            GetGValue(dialog.rgbResult),
            GetBValue(dialog.rgbResult)
        );

        InvalidateRect(parentWindow, nullptr, TRUE);
    }
}

void MainWindow::toggleVisibility()
{
    int index = getSelectedGraphIndex();

    if (index < 0)
    {
        showError(L"Select a graph first.");
        return;
    }

    const Graph* graph =
        graphManager.getGraph(index);

    if (graph == nullptr)
        return;

    graphManager.setGraphVisibility(
        index,
        !graph->isVisible()
    );

    refreshGraphList();
}

void MainWindow::applyRange()
{
    double minimum;
    double maximum;

    if (!readDouble(xMinEdit, minimum) ||
        !readDouble(xMaxEdit, maximum))
    {
        showError(L"Enter valid X range values.");
        return;
    }

    if (maximum <= minimum)
    {
        showError(L"X Max must be greater than X Min.");
        return;
    }

    xMin = minimum;
    xMax = maximum;

    widget.setXRange(xMin, xMax);

    graphManager.recalculateAll(
        xMin,
        xMax,
        1500
    );

    InvalidateRect(parentWindow, nullptr, TRUE);
}

void MainWindow::zoomIn()
{
    const double factor = 0.8;

    double center = (xMin + xMax) / 2.0;
    double halfWidth = (xMax - xMin) * factor / 2.0;

    if (!std::isfinite(halfWidth) ||
        halfWidth < 0.000000001)
    {
        return;
    }

    xMin = center - halfWidth;
    xMax = center + halfWidth;

    widget.zoom(factor);

    graphManager.recalculateAll(
        xMin,
        xMax,
        1500
    );

    SetWindowTextW(
        xMinEdit,
        std::to_wstring(xMin).c_str()
    );

    SetWindowTextW(
        xMaxEdit,
        std::to_wstring(xMax).c_str()
    );

    InvalidateRect(parentWindow, nullptr, TRUE);
}

void MainWindow::zoomOut()
{
    const double factor = 1.25;

    double center = (xMin + xMax) / 2.0;
    double halfWidth = (xMax - xMin) * factor / 2.0;

    if (!std::isfinite(halfWidth) ||
        halfWidth > 1.0e12)
    {
        return;
    }

    xMin = center - halfWidth;
    xMax = center + halfWidth;

    widget.zoom(factor);

    graphManager.recalculateAll(
        xMin,
        xMax,
        1500
    );

    SetWindowTextW(
        xMinEdit,
        std::to_wstring(xMin).c_str()
    );

    SetWindowTextW(
        xMaxEdit,
        std::to_wstring(xMax).c_str()
    );

    InvalidateRect(parentWindow, nullptr, TRUE);
}

void MainWindow::resetView()
{
    xMin = -10.0;
    xMax = 10.0;

    widget.resetView();

    graphManager.recalculateAll(
        xMin,
        xMax,
        1500
    );

    SetWindowTextW(xMinEdit, L"-10");
    SetWindowTextW(xMaxEdit, L"10");

    InvalidateRect(parentWindow, nullptr, TRUE);
}

void MainWindow::fitToGraphs()
{
    double minX =
        (std::numeric_limits<double>::max)();

    double maxX =
        (std::numeric_limits<double>::lowest)();

    double minY =
        (std::numeric_limits<double>::max)();

    double maxY =
        (std::numeric_limits<double>::lowest)();

    bool foundPoint = false;

    for (const Graph& graph : graphManager.getGraphs())
    {
        for (const GraphPoint& point : graph.getPoints())
        {
            if (!std::isfinite(point.x) ||
                !std::isfinite(point.y))
            {
                continue;
            }

            minX = (std::min)(minX, point.x);
            maxX = (std::max)(maxX, point.x);

            minY = (std::min)(minY, point.y);
            maxY = (std::max)(maxY, point.y);

            foundPoint = true;
        }
    }

    if (!foundPoint)
        return;

    if (minX == maxX)
    {
        minX -= 1.0;
        maxX += 1.0;
    }
    else
    {
        double padding = (maxX - minX) * 0.05;

        minX -= padding;
        maxX += padding;
    }

    if (minY == maxY)
    {
        minY -= 1.0;
        maxY += 1.0;
    }
    else
    {
        double padding = (maxY - minY) * 0.05;

        minY -= padding;
        maxY += padding;
    }

    xMin = minX;
    xMax = maxX;

    widget.setViewRange(
        minX,
        maxX,
        minY,
        maxY
    );

    SetWindowTextW(
        xMinEdit,
        std::to_wstring(xMin).c_str()
    );

    SetWindowTextW(
        xMaxEdit,
        std::to_wstring(xMax).c_str()
    );
}

void MainWindow::loadData()
{
    wchar_t fileName[MAX_PATH] = {};

    OPENFILENAMEW dialog{};

    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = parentWindow;
    dialog.lpstrFile = fileName;
    dialog.nMaxFile = MAX_PATH;

    dialog.lpstrFilter =
        L"Data files (*.csv;*.txt)\0*.csv;*.txt\0"
        L"All files (*.*)\0*.*\0";

    dialog.nFilterIndex = 1;

    dialog.Flags =
        OFN_FILEMUSTEXIST |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (!GetOpenFileNameW(&dialog))
        return;

    std::vector<GraphPoint> points;
    std::wstring error;

    if (!FileService::loadPoints(
        fileName,
        points,
        error))
    {
        showError(error);
        return;
    }

    std::wstring name =
        L"Imported data " +
        std::to_wstring(graphManager.getCount() + 1);

    graphManager.addDataGraph(name, points);

    refreshGraphList();

    fitToGraphs();
}

void MainWindow::saveProject()
{
    wchar_t fileName[MAX_PATH] = {};

    OPENFILENAMEW dialog{};

    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = parentWindow;
    dialog.lpstrFile = fileName;
    dialog.nMaxFile = MAX_PATH;

    dialog.lpstrFilter =
        L"Function Plotter Project (*.gplot)\0*.gplot\0"
        L"All files (*.*)\0*.*\0";

    dialog.lpstrDefExt = L"gplot";
    dialog.nFilterIndex = 1;

    dialog.Flags =
        OFN_OVERWRITEPROMPT |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (!GetSaveFileNameW(&dialog))
        return;

    std::wstring error;

    if (!ProjectFileService::saveProject(
        fileName,
        graphManager.getGraphs(),
        error))
    {
        showError(error);
        return;
    }

    MessageBoxW(
        parentWindow,
        L"Project saved successfully.",
        L"Function Plotter",
        MB_OK | MB_ICONINFORMATION
    );
}

void MainWindow::openProject()
{
    wchar_t fileName[MAX_PATH] = {};

    OPENFILENAMEW dialog{};

    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = parentWindow;
    dialog.lpstrFile = fileName;
    dialog.nMaxFile = MAX_PATH;

    dialog.lpstrFilter =
        L"Function Plotter Project (*.gplot)\0*.gplot\0"
        L"All files (*.*)\0*.*\0";

    dialog.nFilterIndex = 1;

    dialog.Flags =
        OFN_FILEMUSTEXIST |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (!GetOpenFileNameW(&dialog))
        return;

    std::vector<Graph> loadedGraphs;
    std::wstring error;

    if (!ProjectFileService::loadProject(
        fileName,
        loadedGraphs,
        error))
    {
        showError(error);
        return;
    }

    graphManager.replaceGraphs(loadedGraphs);

    refreshGraphList();

    fitToGraphs();

    InvalidateRect(parentWindow, nullptr, TRUE);
}

bool MainWindow::handleCommand(
    WPARAM wParam,
    LPARAM lParam)
{
    int identifier = LOWORD(wParam);
    int notification = HIWORD(wParam);

    if (identifier == ID_GRAPH_LIST &&
        notification == LBN_SELCHANGE)
    {
        return true;
    }

    if (notification != BN_CLICKED)
        return false;

    switch (identifier)
    {
    case ID_ADD_GRAPH:
        addFunction();
        return true;

    case ID_REMOVE_GRAPH:
        removeFunction();
        return true;

    case ID_APPLY_RANGE:
        applyRange();
        return true;

    case ID_ZOOM_IN:
        zoomIn();
        return true;

    case ID_ZOOM_OUT:
        zoomOut();
        return true;

    case ID_RESET_VIEW:
        resetView();
        return true;

    case ID_CHANGE_COLOR:
        changeColor();
        return true;

    case ID_TOGGLE_GRAPH:
        toggleVisibility();
        return true;

    case ID_LOAD_DATA:
        loadData();
        return true;

    case ID_SAVE_PROJECT:
        saveProject();
        return true;

    case ID_OPEN_PROJECT:
        openProject();
        return true;
    }

    return false;
}

void MainWindow::draw(HDC hdc)
{
    RECT clientArea{};

    GetClientRect(
        parentWindow,
        &clientArea
    );

    RECT plotArea = clientArea;

    plotArea.top = 190;

    if (plotArea.bottom <= plotArea.top)
        return;

    widget.draw(
        hdc,
        plotArea,
        graphManager.getGraphs()
    );
}
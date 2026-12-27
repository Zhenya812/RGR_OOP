#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <string>

#include "GraphManager.h"
#include "Widget.h"

class MainWindow
{
private:
    HWND parentWindow = nullptr;

    HWND nameEdit = nullptr;
    HWND expressionEdit = nullptr;

    HWND xMinEdit = nullptr;
    HWND xMaxEdit = nullptr;

    HWND graphList = nullptr;

    GraphManager graphManager;
    Widget widget;

    double xMin = -10.0;
    double xMax = 10.0;

    static constexpr int ID_NAME_EDIT = 1001;
    static constexpr int ID_EXPRESSION_EDIT = 1002;

    static constexpr int ID_XMIN_EDIT = 1003;
    static constexpr int ID_XMAX_EDIT = 1004;

    static constexpr int ID_GRAPH_LIST = 1005;

    static constexpr int ID_ADD_GRAPH = 2001;
    static constexpr int ID_REMOVE_GRAPH = 2002;

    static constexpr int ID_APPLY_RANGE = 2003;
    static constexpr int ID_ZOOM_IN = 2004;
    static constexpr int ID_ZOOM_OUT = 2005;
    static constexpr int ID_RESET_VIEW = 2006;

    static constexpr int ID_CHANGE_COLOR = 2007;
    static constexpr int ID_TOGGLE_GRAPH = 2008;

    static constexpr int ID_LOAD_DATA = 2009;
    static constexpr int ID_SAVE_PROJECT = 2010;
    static constexpr int ID_OPEN_PROJECT = 2011;

    void createControls();

    void refreshGraphList();

    int getSelectedGraphIndex() const;

    bool readDouble(HWND control, double& value) const;

    void addFunction();

    void removeFunction();

    void changeColor();

    void toggleVisibility();

    void applyRange();

    void zoomIn();

    void zoomOut();

    void resetView();

    void loadData();

    void saveProject();

    void openProject();

    void fitToGraphs();

    void showError(const std::wstring& message) const;

public:
    bool initialize(HWND window);

    void resize(int width, int height);

    bool handleCommand(WPARAM wParam, LPARAM lParam);

    void draw(HDC hdc);
};
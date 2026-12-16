#ifndef COMMON_H
#define COMMON_H

#include <windows.h>

#define TITLE_LAB6 L"Lab6_Manager_Window"
#define TITLE_OBJ2 L"Object2_Generator_Window"
#define TITLE_OBJ3 L"Object3_Sorter_Window"

#define WM_OBJ2_READY (WM_USER + 1)
#define WM_OBJ3_START (WM_USER + 2)
#define WM_OBJ3_READY (WM_USER + 3)

struct TaskParams {
    int n;
    double minVal;
    double maxVal;
};

#endif // COMMON_H

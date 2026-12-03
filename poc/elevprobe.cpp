// Probe for src/Elevation.cpp: prints what the program would conclude about its own elevation. Starts nothing.
// Usage: elevprobe.exe [--elevated]
#include <windows.h>
#include <cstdio>
#include "../src/Elevation.h"

int wmain() {
    wprintf(L"IsElevated=%d  IsElevatedChild=%d\n", Elevation::IsElevated() ? 1 : 0, Elevation::IsElevatedChild() ? 1 : 0);
    return 0;
}

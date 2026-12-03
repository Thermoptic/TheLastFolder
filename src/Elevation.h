// Elevation: "Run as administrator". Windows cannot turn a running program into an administrator, so the program starts
// a second copy of itself with the standard "runas" verb. Windows then shows its own UAC question, and the user decides.
// Why it is needed: a normal program cannot send window messages to, or hear events from, a program running as
// administrator (UIPI). A copy running as administrator can, which is what makes the dialogs of elevated programs work.
#pragma once
#include <windows.h>

namespace Elevation {

// True if this process is running with administrator rights (an elevated token).
bool IsElevated();

// True if this copy was started by the program itself for the purpose of elevating (command-line flag). Such a copy never
// tries to elevate again, so a refused or impossible elevation can never turn into a loop.
bool IsElevatedChild();

enum class Result {
    Started,    // an elevated copy was started: the caller should quit
    Cancelled,  // the user answered "No" to the UAC question: keep running as before
    Failed,     // Windows could not start it for another reason: keep running as before
};

// Starts an elevated copy of this exe. Shows the Windows UAC question.
Result RelaunchElevated();

}  // namespace Elevation

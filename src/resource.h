// Resource ids shared by app.rc and the code.
#pragma once

#define IDI_APP 1  // application icon (16 to 256 px images); also the default tray icon

// "Settings" dialog. (IDOK = Apply and IDCANCEL = Cancel use the standard ids 1 and 2.)
#define IDD_SETTINGS 101
#define IDC_STARTUP 1104  // check box "Run at Startup"
#define IDC_ADMIN 1105    // check box "Run as administrator (...)"
#define IDC_CUSTOM 1101   // check box "Set custom icon"
#define IDC_BROWSE 1102   // button "Browse"
#define IDC_PATH 1103     // the chosen icon file, shown to the right of Browse

// SettingsDialog: the one "Settings" window. Two groups:
//   General    - check boxes "Run at Startup" and "Run as administrator"
//   Tray icon  - check box "Set custom icon", a Browse button with the chosen file shown to its right
// Apply saves everything and closes; Cancel changes nothing. Unticking "Set custom icon" means "use the built-in icon" but
// keeps the chosen file, so ticking it again brings the same file back.
#pragma once
#include <windows.h>

// Returns true if the user pressed Apply and the choices were saved; the caller then applies the icon to the tray.
// (Run at Startup is written to the registry by the dialog itself.)
// `adminTurnedOn` is set to true if "Run as administrator" was switched from off to on by this Apply: the caller then
// restarts the program elevated, because the setting should take effect now and not only at the next start.
bool ShowSettingsDialog(HINSTANCE inst, HWND owner, bool* adminTurnedOn);

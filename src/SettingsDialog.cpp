#include "SettingsDialog.h"
#include <commdlg.h>
#include <string>
#include "Autostart.h"
#include "Settings.h"
#include "TrayIcon.h"  // LoadIconFromFile, used to check that a chosen file really is an icon
#include "resource.h"

// Visual styles for the dialog's controls need common controls v6.
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

namespace {

struct State {
    std::wstring path;  // the icon file chosen with Browse (or remembered from last time); independent of the check box
    bool adminTurnedOn = false;  // result: "Run as administrator" went from off to on with this Apply
};

void Note(HWND dlg, const wchar_t* text) { MessageBoxW(dlg, text, L"Settings", MB_OK | MB_ICONINFORMATION); }

bool Ticked(HWND dlg, int id) { return IsDlgButtonChecked(dlg, id) == BST_CHECKED; }

// Browse and the file name are only live while "Set custom icon" is ticked; unticked, the remembered file stays visible
// but dimmed.
void SyncIconControls(HWND dlg, const State& s) {
    const bool on = Ticked(dlg, IDC_CUSTOM);
    EnableWindow(GetDlgItem(dlg, IDC_BROWSE), on);
    EnableWindow(GetDlgItem(dlg, IDC_PATH), on);
    SetDlgItemTextW(dlg, IDC_PATH, s.path.empty() ? L"(no file chosen)" : s.path.c_str());
}

bool Browse(HWND dlg, State& s) {
    wchar_t file[MAX_PATH * 2]{};
    wcsncpy_s(file, s.path.c_str(), _TRUNCATE);  // opens in the remembered file's folder
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = dlg;
    ofn.lpstrFile = file;
    ofn.nMaxFile = ARRAYSIZE(file);
    ofn.lpstrFilter = L"Icon files (*.ico)\0*.ico\0";
    ofn.lpstrTitle = L"Choose an icon";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_EXPLORER | OFN_NOCHANGEDIR | OFN_HIDEREADONLY;
    if (!GetOpenFileNameW(&ofn)) return false;
    s.path = file;
    return true;
}

// Apply: check everything first, then write. Stays open (with a short explanation) if something cannot work, and a
// refused Apply changes nothing at all.
void Apply(HWND dlg, State& s) {
    Settings::CustomIcon icon;
    icon.enabled = Ticked(dlg, IDC_CUSTOM);
    icon.path = s.path;  // kept even when unticked

    if (icon.enabled) {
        if (icon.path.empty()) { Note(dlg, L"Choose an icon file first: click Browse."); return; }
        HICON test = LoadIconFromFile(icon.path.c_str(), 16);
        if (!test) { Note(dlg, L"That file could not be loaded as an icon. Choose an .ico file."); return; }
        DestroyIcon(test);
    }

    const bool wasAdmin = Settings::LoadRunAsAdmin(), wantAdmin = Ticked(dlg, IDC_ADMIN);
    const bool wasStartup = Autostart::IsEnabled(), wantStartup = Ticked(dlg, IDC_STARTUP);

    // Three small writes, in order. If a later one fails, the earlier ones are put back, so a failed Apply leaves no half.
    if (wantAdmin != wasAdmin && !Settings::SaveRunAsAdmin(wantAdmin)) {
        Note(dlg, L"The administrator setting could not be saved.");
        return;
    }
    if (wantStartup != wasStartup && !Autostart::SetEnabled(wantStartup)) {
        if (wantAdmin != wasAdmin) Settings::SaveRunAsAdmin(wasAdmin);
        Note(dlg, L"The startup setting could not be changed.");
        return;
    }
    if (!Settings::SaveCustomIcon(icon)) {
        if (wantStartup != wasStartup) Autostart::SetEnabled(wasStartup);
        if (wantAdmin != wasAdmin) Settings::SaveRunAsAdmin(wasAdmin);
        Note(dlg, L"The icon setting could not be saved.");
        return;
    }
    s.adminTurnedOn = !wasAdmin && wantAdmin;
    EndDialog(dlg, IDOK);
}

INT_PTR CALLBACK DlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_INITDIALOG: {
            auto* s = reinterpret_cast<State*>(lp);
            SetWindowLongPtrW(dlg, DWLP_USER, reinterpret_cast<LONG_PTR>(s));
            const Settings::CustomIcon saved = Settings::LoadCustomIcon();
            s->path = saved.path;
            CheckDlgButton(dlg, IDC_STARTUP, Autostart::IsEnabled() ? BST_CHECKED : BST_UNCHECKED);
            CheckDlgButton(dlg, IDC_ADMIN, Settings::LoadRunAsAdmin() ? BST_CHECKED : BST_UNCHECKED);
            CheckDlgButton(dlg, IDC_CUSTOM, saved.enabled ? BST_CHECKED : BST_UNCHECKED);
            SyncIconControls(dlg, *s);
            SetForegroundWindow(dlg);  // the owner window is hidden, so make sure the dialog is in front
            return TRUE;
        }
        case WM_COMMAND: {
            auto* s = reinterpret_cast<State*>(GetWindowLongPtrW(dlg, DWLP_USER));
            if (!s) return FALSE;
            switch (LOWORD(wp)) {
                case IDC_CUSTOM:
                    if (HIWORD(wp) == BN_CLICKED) SyncIconControls(dlg, *s);
                    return TRUE;
                case IDC_BROWSE:
                    if (Browse(dlg, *s)) SyncIconControls(dlg, *s);
                    return TRUE;
                case IDOK:
                    Apply(dlg, *s);
                    return TRUE;
                case IDCANCEL:
                    EndDialog(dlg, IDCANCEL);
                    return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

}  // namespace

bool ShowSettingsDialog(HINSTANCE inst, HWND owner, bool* adminTurnedOn) {
    State state;
    const bool applied =
        DialogBoxParamW(inst, MAKEINTRESOURCEW(IDD_SETTINGS), owner, DlgProc, reinterpret_cast<LPARAM>(&state)) == IDOK;
    if (adminTurnedOn) *adminTurnedOn = applied && state.adminTurnedOn;
    return applied;
}

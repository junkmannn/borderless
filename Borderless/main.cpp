#include <iostream>
// #include <iomanip>
#include <Windows.h>
#include <Psapi.h>

using namespace std;

BOOL CALLBACK EnumWindowsProc(
  _In_ HWND   hwnd,
  _In_ LPARAM lParam
);

// debug
/*
void print_ws_style(LONG_PTR ws_style);
void print_ws_exstyle(LONG_PTR ws_exstyle);
void print_on_off(bool is_set);
*/

// void keep_window_open();

HWND game_hwnd;
char* game_executable_name;

int main(int argc, char* argv[]) {
	if (argc != 2) {
		cout << "Usage: borderless.exe processname.exe (e.g. TombRaider.exe)\n";
		return 0;
	}

	game_executable_name = argv[1];

	EnumWindows(EnumWindowsProc, NULL);

	if (game_hwnd != NULL) {
		cout << game_executable_name << " found\n";

		/*
		print_ws_style(GetWindowLongPtr(game_hwnd, GWL_STYLE));
		print_ws_exstyle(GetWindowLongPtr(game_hwnd, GWL_EXSTYLE));
		*/

		SetWindowLongPtr(game_hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
		SetWindowLongPtr(game_hwnd, GWL_EXSTYLE, WS_EX_APPWINDOW);

		HMONITOR hmonitor = MonitorFromWindow(game_hwnd, MONITOR_DEFAULTTONEAREST);
		MONITORINFO monitorinfo;
		monitorinfo.cbSize = sizeof(monitorinfo);
		GetMonitorInfo(hmonitor, &monitorinfo);
		/*
		cout << "left "   << monitorinfo.rcMonitor.left << '\n';
		cout << "top "    << monitorinfo.rcMonitor.top  << '\n';
		cout << "width "  << monitorinfo.rcMonitor.right - monitorinfo.rcMonitor.left << '\n';
		cout << "height " << monitorinfo.rcMonitor.bottom - monitorinfo.rcMonitor.top << '\n';
		*/

		SetWindowPos(
			game_hwnd,
			NULL,
			monitorinfo.rcMonitor.left,
			monitorinfo.rcMonitor.top,
			monitorinfo.rcMonitor.right - monitorinfo.rcMonitor.left,
			monitorinfo.rcMonitor.bottom - monitorinfo.rcMonitor.top,
			SWP_FRAMECHANGED);
	}
	else {
		cout << game_executable_name << " not found\n";
	}

	// keep_window_open();

	return 0;
}

BOOL CALLBACK EnumWindowsProc(
  _In_ HWND   hwnd,
  _In_ LPARAM lParam
) {
	// Get PID
	DWORD pid = 0;
	GetWindowThreadProcessId(hwnd, &pid);
	// cout << pid << '\n';

	// Get process handle
	HANDLE handle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);

	// if get handle was successful
	if (handle != NULL) {
		// cout << "get process handle succeeded\n";

		// get module base name (e.g. iw4mp.exe)
		CHAR module_base_name[256];
		DWORD read = GetModuleBaseNameA(handle, NULL, module_base_name, 256);
		if (read != 0) {
			// cout << module_base_name << '\n';

			if (strcmp(module_base_name, game_executable_name) == 0) {
			// if (strcmp(module_base_name, "iw4mp.exe") == 0) {
				game_hwnd = hwnd;
				CloseHandle(handle);
				return FALSE; // stop scanning
			}

		}

		// get module file name (e.g. D:\Steam\steamapps\common\Call of Duty Modern Warfare 2\iw4mp.exe)
		/*
		CHAR module_file_name[256];
		DWORD read = GetModuleFileNameExA(handle, NULL, module_file_name, 256);
		if (read != 0) {
			// cout << module_file_name << '\n';

			if (strcmp(module_file_name, "D:\\Steam\\steamapps\\common\\Call of Duty Modern Warfare 2\\iw4mp.exe") == 0) {
				game_hwnd = hwnd;
				CloseHandle(handle);
				return FALSE; // stop scanning
			}
		}
		*/

		// do not forget to close handle
		CloseHandle(handle);
	}
	else {
		// cout << "get process handle failed\n";
	}

	// cout << '\n';

	return TRUE;
}

/*
void print_ws_style(LONG_PTR ws_style) {
	cout << showbase << hex << ws_style << noshowbase << dec << '\n';

	cout << setw(35) << left << "WS_BORDER";
	print_on_off(ws_style & WS_BORDER);

	cout << setw(35) << left << "WS_CHILD (WS_CHILDWINDOW)";
	print_on_off(ws_style & WS_CHILD);

	cout << setw(35) << left << "WS_CLIPCHILDREN";
	print_on_off(ws_style & WS_CLIPCHILDREN);

	cout << setw(35) << left << "WS_CLIPSIBLINGS";
	print_on_off(ws_style & WS_CLIPSIBLINGS);

	cout << setw(35) << left << "WS_DISABLED";
	print_on_off(ws_style & WS_DISABLED);

	cout << setw(35) << left << "WS_DLGFRAME";
	print_on_off(ws_style & WS_DLGFRAME);

	cout << setw(35) << left << "WS_GROUP";
	print_on_off(ws_style & WS_GROUP);

	cout << setw(35) << left << "WS_HSCROLL";
	print_on_off(ws_style & WS_HSCROLL);

	cout << setw(35) << left << "WS_ICONIC (WS_MINIMIZE)";
	print_on_off(ws_style & WS_ICONIC);

	cout << setw(35) << left << "WS_MAXIMIZE";
	print_on_off(ws_style & WS_MAXIMIZE);

	cout << setw(35) << left << "WS_MAXIMIZEBOX";
	print_on_off(ws_style & WS_MAXIMIZEBOX);

	cout << setw(35) << left << "WS_MINIMIZEBOX";
	print_on_off(ws_style & WS_MINIMIZEBOX);

	cout << setw(35) << left << "WS_OVERLAPPED (WS_TILED)";
	print_on_off(ws_style & WS_OVERLAPPED);

	cout << setw(35) << left << "WS_POPUP";
	print_on_off(ws_style & WS_POPUP);

	cout << setw(35) << left << "WS_SIZEBOX (WS_THICKFRAME)";
	print_on_off(ws_style & WS_SIZEBOX);

	cout << setw(35) << left << "WS_SYSMENU";
	print_on_off(ws_style & WS_SYSMENU);

	cout << setw(35) << left << "WS_TABSTOP";
	print_on_off(ws_style & WS_TABSTOP);

	cout << setw(35) << left << "WS_VISIBLE";
	print_on_off(ws_style & WS_VISIBLE);

	cout << setw(35) << left << "WS_VSCROLL";
	print_on_off(ws_style & WS_VSCROLL);
}

void print_ws_exstyle(LONG_PTR ws_exstyle) {
	cout << showbase << hex << ws_exstyle << noshowbase << dec << '\n';

	cout << setw(35) << left << "WS_EX_ACCEPTFILES";
	print_on_off(ws_exstyle & WS_EX_ACCEPTFILES);

	cout << setw(35) << left << "WS_EX_APPWINDOW";
	print_on_off(ws_exstyle & WS_EX_APPWINDOW);

	cout << setw(35) << left << "WS_EX_CLIENTEDGE";
	print_on_off(ws_exstyle & WS_EX_CLIENTEDGE);

	cout << setw(35) << left << "WS_EX_COMPOSITED";
	print_on_off(ws_exstyle & WS_EX_COMPOSITED);

	cout << setw(35) << left << "WS_EX_CONTEXTHELP";
	print_on_off(ws_exstyle & WS_EX_CONTEXTHELP);

	cout << setw(35) << left << "WS_EX_CONTROLPARENT";
	print_on_off(ws_exstyle & WS_EX_CONTROLPARENT);

	cout << setw(35) << left << "WS_EX_DLGMODALFRAME";
	print_on_off(ws_exstyle & WS_EX_DLGMODALFRAME);

	cout << setw(35) << left << "WS_EX_LAYERED";
	print_on_off(ws_exstyle & WS_EX_LAYERED);

	cout << setw(35) << left << "WS_EX_LAYOUTRTL";
	print_on_off(ws_exstyle & WS_EX_LAYOUTRTL);

	cout << setw(35) << left << "WS_EX_LEFT";
	print_on_off(ws_exstyle & WS_EX_LEFT);

	cout << setw(35) << left << "WS_EX_LEFTSCROLLBAR";
	print_on_off(ws_exstyle & WS_EX_LEFTSCROLLBAR);

	cout << setw(35) << left << "WS_EX_LTRREADING";
	print_on_off(ws_exstyle & WS_EX_LTRREADING);

	cout << setw(35) << left << "WS_EX_MDICHILD";
	print_on_off(ws_exstyle & WS_EX_MDICHILD);

	cout << setw(35) << left << "WS_EX_NOACTIVATE";
	print_on_off(ws_exstyle & WS_EX_NOACTIVATE);

	cout << setw(35) << left << "WS_EX_NOINHERITLAYOUT";
	print_on_off(ws_exstyle & WS_EX_NOINHERITLAYOUT);

	cout << setw(35) << left << "WS_EX_NOPARENTNOTIFY";
	print_on_off(ws_exstyle & WS_EX_NOPARENTNOTIFY);

	cout << setw(35) << left << "WS_EX_NOREDIRECTIONBITMAP";
	print_on_off(ws_exstyle & WS_EX_NOREDIRECTIONBITMAP);

	cout << setw(35) << left << "WS_EX_RIGHT";
	print_on_off(ws_exstyle & WS_EX_RIGHT);

	cout << setw(35) << left << "WS_EX_RIGHTSCROLLBAR";
	print_on_off(ws_exstyle & WS_EX_RIGHTSCROLLBAR);

	cout << setw(35) << left << "WS_EX_RTLREADING";
	print_on_off(ws_exstyle & WS_EX_RTLREADING);

	cout << setw(35) << left << "WS_EX_STATICEDGE";
	print_on_off(ws_exstyle & WS_EX_STATICEDGE);

	cout << setw(35) << left << "WS_EX_TOOLWINDOW";
	print_on_off(ws_exstyle & WS_EX_TOOLWINDOW);

	cout << setw(35) << left << "WS_EX_TOPMOST";
	print_on_off(ws_exstyle & WS_EX_TOPMOST);

	cout << setw(35) << left << "WS_EX_TRANSPARENT";
	print_on_off(ws_exstyle & WS_EX_TRANSPARENT);

	cout << setw(35) << left << "WS_EX_WINDOWEDGE";
	print_on_off(ws_exstyle & WS_EX_WINDOWEDGE);
}

void print_on_off(bool is_set) {
	if (is_set) cout << "ON\n";
	else        cout << "OFF\n";
}
*/

/*
void keep_window_open() {
	cin.clear();
	cout << "Please enter a character to exit\n";
	char ch;
	cin >> ch;
}
*/

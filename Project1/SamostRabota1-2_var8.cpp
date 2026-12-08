#include <windows.h>
#include <tchar.h>

LRESULT CALLBACK task1_2_var8_WndProc(HWND, UINT, WPARAM, LPARAM);

LPCTSTR g_lpszClassName = TEXT("task1_2_var8");
LPCTSTR g_lpszAplicationTitle = TEXT("Галоўнае вакно прыкладання. "
	"Праграміст Kakhanouskaya Katsiaryna");
HINSTANCE g_hInst;

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	LPTSTR lpszCmdLine, int nCmdShow)
{
	WNDCLASSEX wc;
	MSG msg;
	HWND hWnd;

	memset(&wc, 0, sizeof(WNDCLASSEX));
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpszClassName = g_lpszClassName;
	wc.lpfnWndProc = task1_2_var8_WndProc;
	wc.style = CS_VREDRAW | CS_HREDRAW;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(NULL, MAKEINTRESOURCE(IDI_APPLICATION));
	wc.hCursor = LoadCursor(NULL, MAKEINTRESOURCE(IDC_ARROW));
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.lpszMenuName = NULL;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	if (!RegisterClassEx(&wc))
	{
		MessageBox(NULL, TEXT("Памылка пры рэгістрацыя класа вакна!"),
			TEXT("Памылка"), MB_OK | MB_ICONERROR);
		return FALSE;
	}
	hWnd = CreateWindowEx(NULL, g_lpszClassName, g_lpszAplicationTitle,
		WS_OVERLAPPEDWINDOW,
		600,
		100,
		600,
		600,
		NULL,
		NULL,
		hInstance,
		NULL
	);
	if (!hWnd)
	{
		MessageBox(NULL, TEXT("Вакно не створана!"),
			TEXT("Памылка"), MB_OK | MB_ICONERROR);
		return FALSE;
	}
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
	while (GetMessage(&msg, NULL, 0, 0))
	{
		DispatchMessage(&msg);
	}
	return msg.wParam;
}
LRESULT CALLBACK task1_2_var8_WndProc(HWND hWnd, UINT msg,
	WPARAM wParam, LPARAM lParam)
{
	HDC hDC;
	static HWND hButtonExit;

	switch (msg)
	{
	case WM_CREATE:
		#define IDC_BTN_EXIT	150
		if (!(hButtonExit = CreateWindowEx(0L, L"Button", L"Выхад",
			WS_CHILD | WS_BORDER | WS_VISIBLE,
			20, 20, 80, 24, hWnd, (HMENU)(IDC_BTN_EXIT),
			g_hInst, NULL))) return (-1);
		return 0;
	case WM_COMMAND:
	{
		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam);

		switch (wmId)
		{
		case IDC_BTN_EXIT: 
			DestroyWindow(hWnd);
			break;

		default:
			return DefWindowProc(hWnd, msg, wParam, lParam);
		}
	}
	break;

	case WM_PAINT:

		RECT rc;
		if (!GetClientRect(hWnd, &rc))
		{
			MessageBox(NULL, TEXT("Каардынаты не атрыманыя!"),
				TEXT("Памылка"), MB_OK | MB_ICONERROR);
			return FALSE;
		}		
		TCHAR buffer[64]; 
		wsprintf(buffer, TEXT("(%d, %d) (%d, %d)"), rc.left, rc.top, rc.right, rc.bottom);
		PAINTSTRUCT ps;
		hDC = BeginPaint(hWnd, &ps);
		DrawText(hDC, buffer, -1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		EndPaint(hWnd, &ps);
		break;
	case WM_DESTROY:		
		PostQuitMessage(0);
		break;
	default:
		return(DefWindowProc(hWnd, msg, wParam, lParam));
	}
	return 0;
}
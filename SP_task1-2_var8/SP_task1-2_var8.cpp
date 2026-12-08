#include <windows.h>

LRESULT CALLBACK task1_2_var8_WndProc(HWND, UINT, WPARAM, LPARAM);

LPCTSTR g_lpszClassName = TEXT("task1_2_var8");
LPCTSTR g_lpszAplicationTitle = TEXT("Галоўнае вакно прыкладання."
	"Праграміст Kakhanouskaya Katsiaryna");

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
	switch (msg)
	{
	case WM_PAINT: 
		PAINTSTRUCT ps;
		hDC = BeginPaint(hWnd, &ps); 
		TextOut(hDC, 10, 10, TEXT("Hello, World!"), 13); 
		EndPaint(hWnd, &ps); 
		break;
	case WM_DESTROY: 
		MessageBox(NULL, TEXT("Апрацоўшчык WM_DESTROY"),
			TEXT("WM_DESTROY"), MB_OK);
		PostQuitMessage(0); 
		break;
	default: 
		return(DefWindowProc(hWnd, msg, wParam, lParam));
	}
	return 0;
}
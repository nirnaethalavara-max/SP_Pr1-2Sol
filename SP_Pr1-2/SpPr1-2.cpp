#include <windows.h>
#include <tchar.h>

//-- Prototypes -------------------
LRESULT CALLBACK Pr2_WndProc(HWND, UINT, WPARAM, LPARAM);

//-- Global Variables ------------
LPCTSTR g_lpszClassName = TEXT("sp_pr2_class");
LPCTSTR g_lpszAplicationTitle = TEXT("Главное окно приложения."
	" Програмист <Фамилилия, имя>");
HINSTANCE g_hInst;

// Стартовая функция
int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	LPTSTR lpszCmdLine, int nCmdShow)
{
	WNDCLASSEX wc;
	MSG msg;
	HWND hWnd;
	g_hInst = hInstance;

	memset(&wc, 0, sizeof(WNDCLASSEX));
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpszClassName = g_lpszClassName;
	wc.lpfnWndProc = Pr2_WndProc;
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
		MessageBox(NULL, TEXT("Ошибка регистрации класса окна!"),
			TEXT("Ошибка"), MB_OK | MB_ICONERROR);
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
		MessageBox(NULL, TEXT("Окно не создано!"),
			TEXT("Ошибка"), MB_OK | MB_ICONERROR);
		return FALSE;
	}
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return msg.wParam;
}
// Оконная процедура
LRESULT CALLBACK Pr2_WndProc(HWND hWnd, UINT msg,
	WPARAM wParam, LPARAM lParam)
{   
	static HWND hButtonSave;
	static HWND hButtonAdd;
	static HWND hButtonExit;
	static HWND hEdit;
	static HWND hListBox;
	HDC hDC;
	switch (msg)
	{
	case WM_CREATE:
	{
		LPCTSTR lpszMessageCreate = TEXT("Обработка сообщения WM_CREATE");
		MessageBox(NULL, lpszMessageCreate,
			TEXT("WM_CREATE"), MB_OK);


		#define IDC_BTN_SAVE	150
		#define IDC_BTN_ADD		151
		#define IDC_EDIT1		152
		#define IDC_LISTBOX		153

		
			if (!(hEdit = CreateWindowExW(0L, L"Edit", L"Редактор",
				WS_CHILD | WS_BORDER | WS_VISIBLE,
				20, 50, 160, 40, hWnd, (HMENU)(IDC_EDIT1),
				g_hInst, NULL))) return (-1);

			if (!(hListBox = CreateWindowEx(0L, L"ListBox",
				L"Список", WS_CHILD | WS_BORDER | WS_VISIBLE,
				200, 50, 160, 180, hWnd, (HMENU)(IDC_LISTBOX),
				g_hInst, NULL))) return (-1);

			if (!(hButtonSave = CreateWindowEx(0L, L"Button", L"В буфер",
				WS_CHILD | WS_BORDER | WS_VISIBLE,
				20, 240, 80, 24, hWnd, (HMENU)(IDC_BTN_SAVE),
				g_hInst, NULL))) return (-1);

			if (!(hButtonAdd = CreateWindowEx(0L, L"Button", L"В список",
				WS_CHILD | WS_BORDER | WS_VISIBLE,
				120, 240, 80, 24, hWnd, (HMENU)(IDC_BTN_ADD),
				g_hInst, NULL))) return (-1);

			if (!(hButtonExit = CreateWindowEx(0L, L"Button", L"Выход",
				WS_CHILD | WS_BORDER | WS_VISIBLE,
				220, 240, 80, 24, hWnd, (HMENU)(IDCANCEL),
				g_hInst, NULL))) return (-1);


	} return 0;   //return -1;
	//====================================================
	case WM_COMMAND:
	{

		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam);
		static TCHAR pszTextBuff[500];

		switch (wmId)
		{
		case IDCANCEL://Нажата кнопка "Выход"
		{
			DestroyWindow(hWnd);
		}break; 

		case IDC_BTN_SAVE:
		{
			int cch;
			cch = SendMessage(hEdit, WM_GETTEXT, (WPARAM)500,
				(LPARAM)pszTextBuff);
			if (cch == 0)
				MessageBoxW(hWnd, L"Введите текст", L"Читаем Edit", MB_OK);
			else
			{
				TCHAR Buff1[500] = { 0 };
				SYSTEMTIME st;
				GetLocalTime(&st);
				wsprintf(Buff1, TEXT("Время : %d ч %d мин %d сек\n"), st.wHour,
					st.wMinute, st.wSecond);
				lstrcat(Buff1, TEXT("Текст в памяти: "));
				lstrcat(Buff1, pszTextBuff);
				MessageBox(hWnd, Buff1, TEXT("Содержимое буфера"), MB_OK);
			}
		}
		break;
		case IDC_BTN_ADD:
		{ int ind;
		ind = SendMessage(hListBox, LB_ADDSTRING,
			(WPARAM)0, (LPARAM)pszTextBuff);
		if (ind == LB_ERR)
			MessageBox(hWnd, TEXT("Ошибка в списке"),
				TEXT(""), MB_OK);
		}
		break; // end IDC_BTN_ADD
		default: //обработка по умолчанию для WM_COMMAND
			return DefWindowProc(hWnd, msg, wParam, lParam);

		} // end switch(wmId)




	}break;

	//======================================================
	case WM_LBUTTONDOWN:
	{ HDC hdc;
	int x, y;
	x = (int)(short)LOWORD(lParam);
	y = (int)(short)HIWORD(lParam);
		LPCTSTR lpszMessage = TEXT("Обработка сообщения WM_LBUTTONDOWN,"
			" которое посылается в окно при щелчке 	левой кнопки мыши");
		hdc = GetDC(hWnd);
		TextOut(hdc, x, y, lpszMessage, lstrlen(lpszMessage));
		ReleaseDC(hWnd, hdc);
	}break;


	//==============================================
	case WM_PAINT: // Вывод при обновлении окна
		PAINTSTRUCT ps;
		hDC = BeginPaint(hWnd, &ps); // Получение контекста для
		// обновления окна
		TextOut(hDC, 10, 10, TEXT("Hello, World!"), 13); // Вывод в контекст
		EndPaint(hWnd, &ps); // Завершение обновления окна
		break;

	case WM_DESTROY: // Завершение работы приложения
		MessageBox(NULL, TEXT("Обработчик WM_DESTROY"),
			TEXT("WM_DESTROY"), MB_OK);
		PostQuitMessage(0); // Посылка WM_QUIT приложению
		break;
	default: // Вызов "Обработчика по умолчанию"
		return(DefWindowProc(hWnd, msg, wParam, lParam));
	}
	return 0;// Для ветвей с "break"
}
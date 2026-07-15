// Perlin_Noise_Flow_Fields.cpp : Определяет точку входа для приложения.
//

#include "framework.h"
#include "Perlin_Noise_Flow_Fields.h"
#include <math.h>

#define MAX_LOADSTRING 100

// Глобальные переменные:
HINSTANCE hInst;                                // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна
HWND hWnd;
RECT clientRect;


#define WINDOW_WIDTH 416
#define WINDOW_HEIGHT 459
#define CANVAS_WIDTH (WINDOW_WIDTH - 16)
#define CANVAS_HEIGHT (WINDOW_HEIGHT - 59)
unsigned char* pixels = NULL;
unsigned char* background = NULL;
#define PARTICLES_COUNT 1000
POINT particles[PARTICLES_COUNT];
#define NOISE_SCALE 0.01
#define PI 3.14159265358979323846F
#define TAU 2 * PI
#define ALPHA_CHANEL 10 // 10 % прозрачности
unsigned seed = 0;

// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);


typedef struct {
    float x, y;
} vector2;

// Пример шума Перлина в координатах x, y
float Perlin(float x, float y, unsigned seed);
void Noise();
void DrawParticles();


int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // -----
    // pixels = malloc(CANVAS_WIDTH * CANVAS_HEIGHT * 4);
    // Noise();

    srand(time(NULL));

    // Инициализация частиц
    for (int i = 0; i < PARTICLES_COUNT; i++) {
        particles[i].x = rand() % CANVAS_WIDTH;
        particles[i].y = rand() % CANVAS_HEIGHT;
    }
    

    // -----

    // Инициализация глобальных строк
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_PERLINNOISEFLOWFIELDS, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Выполнить инициализацию приложения:
    if (!InitInstance (hInstance, nCmdShow)) {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_PERLINNOISEFLOWFIELDS));

    MSG msg;

    GetClientRect(hWnd, &clientRect);

    // Цикл основного сообщения:
    while (TRUE) {
        if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        
        Sleep(10);
        DrawParticles();
    }

    //free(pixels);
    free(background);

    return (int) msg.wParam;
}



//
//  ФУНКЦИЯ: MyRegisterClass()
//
//  ЦЕЛЬ: Регистрирует класс окна.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_PERLINNOISEFLOWFIELDS));
    wcex.hCursor        = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_PERLINNOISEFLOWFIELDS);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   ФУНКЦИЯ: InitInstance(HINSTANCE, int)
//
//   ЦЕЛЬ: Сохраняет маркер экземпляра и создает главное окно
//
//   КОММЕНТАРИИ:
//
//        В этой функции маркер экземпляра сохраняется в глобальной переменной, а также
//        создается и выводится главное окно программы.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Сохранить маркер экземпляра в глобальной переменной

   hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, WINDOW_WIDTH, WINDOW_HEIGHT, NULL, NULL, hInstance, NULL);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_SIZE:
        GetClientRect(hWnd, &clientRect);
        break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Разобрать выбор в меню:
            switch (wmId)
            {
            
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_LBUTTONDOWN:
        seed++;
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            
            // HDC hdc = GetDC(hWnd);
            BITMAPINFO BitMapInfo;
            ZeroMemory(&BitMapInfo, sizeof(BitMapInfo));
            BitMapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            BitMapInfo.bmiHeader.biWidth = CANVAS_WIDTH;
            BitMapInfo.bmiHeader.biHeight = CANVAS_HEIGHT;
            BitMapInfo.bmiHeader.biPlanes = 1;
            BitMapInfo.bmiHeader.biBitCount = 32; // 32 бита на пиксель (RGBA)
            BitMapInfo.bmiHeader.biCompression = BI_RGB;
            
            StretchDIBits(hdc, 0, 0, CANVAS_WIDTH, CANVAS_HEIGHT,
                0, 0, CANVAS_WIDTH, CANVAS_HEIGHT,
                pixels, &BitMapInfo, DIB_RGB_COLORS, SRCCOPY);
            
            ReleaseDC(hWnd, hdc);

            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обработчик сообщений для окна "О программе".
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

static vector2 RandomGradient(int ix, int iy, unsigned seed)
{
    // Отсутствие предварительно вычисленных градиентов означает, что это работает для любого количества координат сетки.
    const unsigned w = 8 * sizeof(unsigned);
    const unsigned s = w / 2;
    unsigned a = ix ^ seed, b = iy ^ seed;
    a *= 3284157443;

    b ^= a << s | a >> w - s;
    b *= 1911520717;

    a ^= b << s | b >> w - s;
    a *= 2048419325;
    float random = a * (3.14159265 / ~(~0u >> 1)); // in [0, 2*Pi] 

    // Создайте вектор из угла.
    vector2 v;
    v.x = sin(random);
    v.y = cos(random);

    return v;
}

// Вычисляет скалярное произведение векторов расстояния и градиента.
static float DotGridGradient(int ix, int iy, float x, float y, unsigned seed)
{
    // Получение градиента из целочисленных координат
    vector2 gradient = RandomGradient(ix, iy, seed);

    // Вычислите вектор расстояния
    float dx = x - (float)ix;
    float dy = y - (float)iy;

    // Вычислите скалярное произведение.
    return (dx * gradient.x + dy * gradient.y);
}

static float CubicInterpolation(float a0, float a1, float w)
{
    return (a1 - a0) * (3.0 - w * 2.0) * w * w + a0;
}

float Perlin(float x, float y, unsigned seed)
{
    // Определите координаты углов ячеек сетки.
    int x0 = (int)x;
    int y0 = (int)y;
    int x1 = x0 + 1;
    int y1 = y0 + 1;

    // Вычислить весовые коэффициенты интерполяции
    float sx = x - (float)x0;
    float sy = y - (float)y0;

    // Вычислите и интерполируйте два верхних угла.
    float n0 = DotGridGradient(x0, y0, x, y, seed);
    float n1 = DotGridGradient(x1, y0, x, y, seed);
    float ix0 = CubicInterpolation(n0, n1, sx);

    // Вычислите и интерполируйте два нижних угла.
    n0 = DotGridGradient(x0, y1, x, y, seed);
    n1 = DotGridGradient(x1, y1, x, y, seed);
    float ix1 = CubicInterpolation(n0, n1, sx);

    // Заключительный шаг: интерполировать значение между двумя ранее интерполированными значениями, теперь уже по оси Y.
    float value = CubicInterpolation(ix0, ix1, sy);

    return value;
}

void Noise()
{
    const int GRID_SIZE = 400;

    for (int x = 0; x < CANVAS_WIDTH; x++) {
        for (int y = 0; y < CANVAS_HEIGHT; y++) {
            int index = (y * CANVAS_WIDTH + x) * 4;


            float val = 0;

            float freq = 1; // scale(размер)
            float amp = 1;

            for (int i = 0; i < 12; i++) {
                val += Perlin(x * freq / GRID_SIZE, y * freq / GRID_SIZE, 0) * amp;

                freq *= 2;
                amp /= 2;

            }

            // Контраст
            val *= 1.2;

            // Срез
            if (val > 1.F)
                val = 1.F;
            else if (val < -1.F)
                val = -1.F;

            // Преобразовать 1 в -1 в 255 в 0
            int color = (int)(((val + 1.F) * 0.5F) * 255);

            // Установить цвет пикселя
            pixels[index] = color;
            pixels[index + 1] = color;
            pixels[index + 2] = color;
            pixels[index + 3] = 255;
        }
    }
}

static Background()
{
    if (!background) {
        size_t size = CANVAS_WIDTH * CANVAS_HEIGHT * 4;
        background = malloc(size);
        for (size_t i = 0; i < size; i += 4) {
            background[i] = 0;
            background[i + 1] = 0;
            background[i + 2] = 0;
            background[i + 3] = ALPHA_CHANEL;
        }
    }
}

static BOOL OnScreen(const POINT* p) {
    return p->x >= 0 && p->x <= CANVAS_WIDTH && p->y >= 0 && p->y <= CANVAS_HEIGHT;
}

void DrawParticles()
{
    HDC hdc = GetDC(hWnd);
    // Задний фон
    Background();

    HDC memdc = CreateCompatibleDC(hdc);
    LONG cx = clientRect.right - clientRect.left;
    LONG cy = clientRect.bottom - clientRect.top;

    HBITMAP hbitmap = CreateBitmap(cx, cy, 1, 32, background);
    SelectObject(memdc, hbitmap);

    BLENDFUNCTION blendFunc = {0};
    blendFunc.BlendOp = AC_SRC_OVER;
    blendFunc.BlendFlags = 0;
    blendFunc.SourceConstantAlpha = 0xff; // общая прозрачность
    blendFunc.AlphaFormat = AC_SRC_ALPHA; // Используем альфа-канал из изображения

    BOOL err = AlphaBlend(hdc, 0, 0, cx, cy, memdc, 0, 0, cx,cy, blendFunc);

    DeleteObject(hbitmap);
    
    HBITMAP membm = CreateCompatibleBitmap(hdc, cx, cy);
    SelectObject(memdc, membm);

    BitBlt(memdc, 0, 0, cx, cy, hdc, 0, 0, SRCCOPY);

    for (size_t i = 0; i < PARTICLES_COUNT; i++) {
        POINT* p = &particles[i];
        SetPixel(memdc, p->x, p->y, RGB(255, 255, 255));
        float n = Perlin((float)p->x * NOISE_SCALE, (float)p->y * NOISE_SCALE, seed);
        float a = TAU * n;
        float x = roundf(cosf(a));
        float y = roundf(sinf(a));
        p->x += (LONG)x;
        p->y += (LONG)y;
        if (!OnScreen(p)) {
            p->x = rand() % CANVAS_WIDTH;
            p->y = rand() % CANVAS_HEIGHT;
        }       
    }
    BitBlt(hdc, 0, 0, cx, cy, memdc, 0, 0, SRCCOPY);
    DeleteDC(memdc);
    DeleteObject(membm);
}

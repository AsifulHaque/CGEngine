// CGEngine.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <Windows.h>

int nScreenWidth = 120;
int nScreenHeight = 30;

// Custom Vector 2D to represent x and y location values
struct Vector2D {
    int x;
    int y;
};
// Helper function to get screen console buffer position from World Position
int worldToScreen(Vector2D worldPos) {
    // Boundary check (prevent buffer overflow)
    if (worldPos.x < 0 || worldPos.x >= nScreenWidth || worldPos.y < 0 || worldPos.y >= nScreenHeight) return -1;
    return worldPos.y * nScreenWidth + worldPos.x;
}

int main()
{
    HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    if (hConsole == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to create screen buffer!\n";
        return 1;
    }
    DWORD dwBytesWritten = 0;

    // Set font
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 8; // Font width
    cfi.dwFontSize.Y = 16; // Font height
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"Consolas"); // Standard console font
    SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);
    
    // Clamp dimensions
    COORD maxWindow = GetLargestConsoleWindowSize(hConsole);
    if (nScreenWidth > maxWindow.X) nScreenWidth = maxWindow.X;
    if (nScreenHeight > maxWindow.Y) nScreenHeight = maxWindow.Y;

    // Dynamically allocate Screen Buffer based on clamped dimensions
    wchar_t* screen = new wchar_t[nScreenWidth * nScreenHeight];

    // Fixed window size
    // First set a minimum physical size so ScreenBuffer can shrink
    SMALL_RECT windowSize = { 0, 0, 1, 1 };
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
    // Set the screen buffer size
    COORD bufferSize = { (short)nScreenWidth, (short)nScreenHeight };
    SetConsoleScreenBufferSize(hConsole, bufferSize);
    // Set the physical window size
    windowSize = { 0, 0, (short)(nScreenWidth - 1), (short)(nScreenHeight - 1) };
    if (!SetConsoleWindowInfo(hConsole, TRUE, &windowSize)) {
        // If it still fails, print the Windows error code instead of vanishing silently
        std::cerr << "SetConsoleWindowInfo failed with Win32 Error: " << GetLastError() << "\n";
        std::cerr << "Attempted size: " << nScreenWidth << "x" << nScreenHeight << "\n";
        delete[] screen;
        system("pause");
        return 1;
    }

    // Disable resizing and maximizing
    HWND consoleWindow = GetConsoleWindow();
    LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
    style &= ~WS_MAXIMIZEBOX;
    style &= ~WS_THICKFRAME;
    SetWindowLong(consoleWindow, GWL_STYLE, style);

    SetWindowPos(consoleWindow, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
    // Assign the screen buffer to the console
    SetConsoleActiveScreenBuffer(hConsole);
    // Init Objects
    Vector2D playerPos = { 10, 10};

    while (true) {
        // Input
        if (GetAsyncKeyState((unsigned short)'A') & 0x8000) playerPos.x--;
        if (GetAsyncKeyState((unsigned short)'D') & 0x8000) playerPos.x++;
        if (GetAsyncKeyState((unsigned short)'W') & 0x8000) playerPos.y--;
        if (GetAsyncKeyState((unsigned short)'S') & 0x8000) playerPos.y++;
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) break;
        // Update
        // Boundary collision
        if (playerPos.x < 0) playerPos.x = 0;
        if (playerPos.x >= nScreenWidth) playerPos.x = nScreenWidth - 1;
        if (playerPos.y < 0) playerPos.y = 0;
        if (playerPos.y >= nScreenHeight) playerPos.y = nScreenHeight - 1;
        
        // Display
        // Clear the screen
        for (int i = 0; i < nScreenWidth * nScreenHeight; i++) screen[i] = L' ';
        // Draw screen border (test)
        for (int i = 0; i < nScreenWidth; i++) {
            screen[i] = L'=';
            screen[(nScreenHeight - 1) * nScreenWidth + i] = L'=';
        }
        int playerScreenPos = worldToScreen(playerPos);
        if (playerScreenPos != -1) screen[playerScreenPos] = L'@';

        WriteConsoleOutputCharacter(hConsole, screen, nScreenWidth * nScreenHeight, { 0,0 }, &dwBytesWritten);

        // Frame limit
        Sleep(50);
    }
    delete[] screen;
    return 0;
}
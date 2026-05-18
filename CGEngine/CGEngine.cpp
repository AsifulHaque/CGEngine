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
    if (worldPos.x < 0 || worldPos.x > nScreenWidth || worldPos.y < 0 || worldPos.y > nScreenHeight) return 0;
    return worldPos.y * nScreenWidth + worldPos.x;
}

int main()
{
    // Screen Buffer
    wchar_t* screen = new wchar_t[nScreenWidth * nScreenHeight];
    HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    // Fixed window size
    COORD bufferSize = { (short)nScreenWidth, (short)nScreenHeight };
    SetConsoleScreenBufferSize(hConsole, bufferSize);
    SMALL_RECT windowSize = { 0, 0, (short)(nScreenWidth - 1), (short)nScreenHeight - 1 };
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
    
    SetConsoleActiveScreenBuffer(hConsole);
    DWORD dwBytesWritten = 0;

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
        screen[worldToScreen(playerPos)] = L'@';

        WriteConsoleOutputCharacter(hConsole, screen, nScreenWidth * nScreenHeight, { 0,0 }, &dwBytesWritten);

        // Frame limit
        Sleep(50);
    }
    return 0;
}
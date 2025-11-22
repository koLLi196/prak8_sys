#include <iostream>
#include <windows.h>
#include <locale>
using namespace std;



volatile int positions[10] = { 0 };
volatile bool finished[10] = { false };
volatile int winner = 0;
volatile bool endRace = false;

DWORD WINAPI Move(LPVOID num) {
    int turtleId = (int)num;
    srand(GetTickCount64() * (turtleId + 1));
    int index = 0;

    while (!endRace) {
        int gap = rand() % 3;
        int secDelay = 1000 + rand() % 2001;

        index += gap;
        if (index > 49) {
            index = 49;
        }

        positions[turtleId] = index;

        if (index >= 49 && !finished[turtleId]) {
            finished[turtleId] = true;
            if (winner == 0) {
                winner = turtleId;
                cout << "\nЧерепаха: " << winner << " победила в гонке!" << endl;
            }

            bool allFinished = true;
            for (int i = 0; i < 10; i++) {
                if (!finished[i]) {
                    allFinished = false;
                    break;
                }
            }
            if (allFinished) {
                endRace = true;
            }
        }
        Sleep(secDelay);
    }
    return 0;
}

void DrawRoad() {
    char track[50];

    while (!endRace) {
        for (int i = 0; i < 50; i++) {
            track[i] = '*';
        }

        for (int i = 0; i < 10; i++) {
            if (positions[i] < 50) {
                track[positions[i]] = '0' + i;
            }
        }

        system("cls");

        cout << "|";
        for (int i = 0; i < 50; i++) {
            cout << track[i];
        }
        cout << "|" << endl;

        if (winner != 0) {
            cout << "\n Черепаха под номером " << winner << " победила в гонке!" << endl;
        }
        Sleep(100);
    }
}


int main()
{
    setlocale(LC_ALL, "Russian");

    HANDLE hThread[10];
    DWORD IDThread[10];

    for (int i = 0; i < 10; i++) {
        hThread[i] = CreateThread(NULL, 0, Move, (LPVOID)i, 0, &IDThread[i]);

        if (hThread[i] == NULL) {
            return GetLastError();
        }
    }

    DrawRoad();

    WaitForMultipleObjects(10, hThread, TRUE, INFINITE);

    for (int i = 0; i < 10; i++) {
        CloseHandle(hThread[i]);
    }

    return 0;
}


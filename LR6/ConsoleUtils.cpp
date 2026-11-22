#include "ConsoleUtils.h"
#include "CommonLib.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>

using namespace std;

const int FRAME_WIDTH = 61;

int SymbolCount(const char* text) {
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        // Байты вида 10xxxxxx продолжают предыдущий символ
        if ((text[i] & 0xC0) != 0x80) {
            count++;
        }
    }
    return count;
}

static void PrintRow(const char* text, char border) {
    cout << border << " " << text;
    for (int i = SymbolCount(text); i < FRAME_WIDTH; i++) {
        cout << " ";
    }
    cout << " " << border << "\n";
}

void PrintFrame(const char* text) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n";
    PrintRow(text, '|');
    cout << "╰───────────────────────────────────────────────────────────────╯\n";
}

void PrintError(const char* text) {
    cout << "╭───────────────────────────────────────────────────────────────╮\n";
    PrintRow(text, '!');
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";
}

void StopIfInputEnded(istream& input) {
    if (input.peek() == EOF) {
        cout << "\n";
        PrintFrame("Ввод завершён, программа остановлена");
        exit(0);
    }
}

int ReadMenuChoice(int lastChoice) {
    cout << "╭────╮\n| ";
    StopIfInputEnded(cin);
    int choice = ReadChoice(lastChoice);
    cout << "╰────╯\n\n";
    // Убираем символ новой строки, который остался после числа
    ClearInput();
    return choice;
}

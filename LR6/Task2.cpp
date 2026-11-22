// Задание 2, вариант 13.
// Напечатать слова так, чтобы последняя буква каждого слова совпадала
// с первой буквой следующего. Если все слова так напечатать нельзя,
// найти цепочку из наибольшего количества слов.

#include "Lab6.h"
#include "ConsoleUtils.h"

#include <iostream>

using namespace std;

// Ищет слово, начиная с байта begin. Слово лежит в байтах [begin, end).
// Слово состоит из букв, внутри допускаются дефис и апостроф.
bool NextWord(const char* text, int& begin, int& end) {
    int i = begin;
    while (text[i] != '\0' && !IsLetter(text, i)) {
        i += SymbolBytes(text, i);
    }
    if (text[i] == '\0') {
        return false;
    }
    begin = i;
    end = i;
    while (text[i] != '\0') {
        bool letter = IsLetter(text, i);
        if (!letter && text[i] != '-' && text[i] != '\'') {
            break;
        }
        i += SymbolBytes(text, i);
        if (letter) {
            end = i;        // дефис в конце в слово не попадает
        }
    }
    return true;
}

int CountWords(const char* text) {
    int count = 0;
    int begin = 0;
    int end = 0;
    while (NextWord(text, begin, end)) {
        count++;
        begin = end;
    }
    return count;
}

// Раскладывает текст в двумерный массив символов
void SplitWords(const char* text, char** words, int count) {
    int begin = 0;
    int end = 0;
    for (int w = 0; w < count && NextWord(text, begin, end); w++) {
        words[w] = new char[end - begin + 1];
        for (int i = begin; i < end; i++) {
            words[w][i - begin] = text[i];
        }
        words[w][end - begin] = '\0';
        begin = end;
    }
}

void FreeWords(char** words, int count) {
    for (int i = 0; i < count; i++) {
        delete[] words[i];
    }
    delete[] words;
}

int FirstLetter(const char* word) {
    return LowerSymbolCode(word, 0);
}

int LastLetter(const char* word) {
    int last = 0;
    for (int i = 0; word[i] != '\0'; i += SymbolBytes(word, i)) {
        last = i;
    }
    return LowerSymbolCode(word, last);
}

bool HasSameFirstLetters(char** words, int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (FirstLetter(words[i]) == FirstLetter(words[j])) {
                return true;
            }
        }
    }
    return false;
}

// Строит цепочку от слова start. Первые буквы у всех слов разные,
// поэтому следующее слово всегда определяется однозначно.
int BuildChain(char** words, int count, int start, int* chain) {
    bool* used = new bool[count];
    for (int i = 0; i < count; i++) {
        used[i] = false;
    }

    int length = 0;
    int current = start;
    while (current != -1) {
        chain[length] = current;
        length++;
        used[current] = true;

        int next = -1;
        for (int i = 0; i < count; i++) {
            if (!used[i] && FirstLetter(words[i]) == LastLetter(words[current])) {
                next = i;
            }
        }
        current = next;
    }

    delete[] used;
    return length;
}

int FindLongestChain(char** words, int count, int* bestChain) {
    int* chain = new int[count];
    int bestLength = 0;
    for (int start = 0; start < count; start++) {
        int length = BuildChain(words, count, start, chain);
        if (length > bestLength) {
            bestLength = length;
            for (int i = 0; i < length; i++) {
                bestChain[i] = chain[i];
            }
        }
    }
    delete[] chain;
    return bestLength;
}

void Task2(char* text) {
    char** words = nullptr;
    int count = 0;
    while (true) {
        ReadText(text, MAX_SYMBOLS);
        count = CountWords(text);
        if (count == 0) {
            PrintError("Ошибка: В тексте нет слов");
            continue;
        }
        words = new char*[count];
        SplitWords(text, words, count);
        if (!HasSameFirstLetters(words, count)) {
            break;
        }
        PrintError("Ошибка: Есть слова, начинающиеся одинаковыми буквами");
        FreeWords(words, count);
    }

    int* chain = new int[count];
    int length = FindLongestChain(words, count, chain);

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Исходный текст и результат                                    |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| Текст: " << text << "\n";
    if (length == count) {
        cout << "| В цепочку вошли все слова (" << count << ")\n";
    } else {
        cout << "| Все слова в цепочку поставить нельзя\n"
                "| Самая длинная цепочка: " << length << " из " << count << "\n";
    }
    cout << "| ";
    for (int i = 0; i < length; i++) {
        cout << words[chain[i]] << (i + 1 < length ? " -> " : "\n");
    }
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";

    delete[] chain;
    FreeWords(words, count);
}

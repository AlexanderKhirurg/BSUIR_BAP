#pragma once

#ifdef TASK2LIB_EXPORTS
#define TASK2LIB_API __declspec(dllexport)
#else
#define TASK2LIB_API __declspec(dllimport)
#endif

extern "C" {
    int menu();
    void ClearInput();
    int ReadChoice();
    long long ReadLongLong();
    bool check(long long* A, int l, int r);
    int ReadSize();
    void Culc();

}

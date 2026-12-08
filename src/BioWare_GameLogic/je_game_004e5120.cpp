// Function: je_game_004e5120
// Address:  0x004e5120 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:50:33.416Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e5120
/*
 * Notes:
 * Func (sub_004e5120) is a BioWare GameLogic helper used by backup/restore logic. It takes (this, grid*, row, col): asserts if grid is null (CGem.cpp line 722), reads an integer count from grid[row][col], then an int from col+1 and a float-bits int from col+2. If count>0 it validates row against this->count (asserting CBackup_BioWare.cpp line 1835 on failure) and push_backs a 16-byte record {count, intVal, intVal, floatBits} into a per-row vector located at this->field8 + row*92 + 0x44. this->field0 is the row count; this->field8 is a pointer to an array of 92-byte structs. Callees: sub_658500 (int grid lookup), sub_658410 (float grid lookup), sub_4E4C10 (vector push_back of 4 dwords). Modders can hook this to intercept or alter backup resource records; the global assert manager (g_mgr) must be non-null in any replacement.
 */

#include "je_common.h"

struct ResGrid {
    int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11;
    int GetInt(int row, int col, int* out);
    int GetFloat(int row, int col, int* out);
};

struct Vec4 {
    int count;
    int capacity;
    int* buffer;
    int* Push(const int* src);
};

struct ThisType {
    int count;
    int field4;
    char* field8;
    int Func(int a2, int a3, int a4);
};

struct AssertObj { void Assert(int a1, const char* s, int a3); };
struct GlobalMgr { int f0, f4; AssertObj* assertObj; };
extern GlobalMgr* g_mgr;

int ThisType::Func(int a2, int a3, int a4)
{
    int v8;
    int v9;
    int v10[4];

    if (a2 == 0)
        g_mgr->assertObj->Assert(722, "CGem.cpp", 0);

    int v5 = a3;
    int v6 = a4;
    void* grid = (void*)a2;

    int count;
    ((ResGrid*)grid)->GetInt(v5, v6, &count);
    ((ResGrid*)grid)->GetInt(v5, v6 + 1, &v8);
    ((ResGrid*)grid)->GetFloat(v5, v6 + 2, &v9);

    int result = count;
    if (count > 0)
    {
        v10[0] = count;
        v10[1] = v8;
        v10[2] = v8;
        v10[3] = v9;
        if (v5 < 0 || v5 >= this->count)
            g_mgr->assertObj->Assert(1835, "CBackup_BioWare.cpp", 0);
        int t = v5 + v5 * 2;
        t = t + t;
        t = t + t;
        t = t + t;
        t = t - v5;
        int* arg = v10;
        return (int)((Vec4*)(this->field8 + t * 4 + 0x44))->Push(arg);
    }
    return result;
}

// Function: je_crt_004bf680
// Address:  0x004bf680 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:16.790Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bf680
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall append method CExoArrayList<uint16_t>::Add (VA 0x004BF680, 87 bytes, ret 0x4) on a 12-byte dynamic array container (+0x00 signed int32_t num, +0x04 signed int32_t array_size, +0x08 uint16_t* element). First checks the signed invariant num > array_size (jle skip); if violated, logs an assertion at source line 0x77C (1916) via [g_pAssertSystem+0x8]->Report(0x77c, g_szAssertFile, 0). Next checks num == array_size; when full, doubles array_size if non-zero (array_size != 0 ? array_size * 2 : 16) or initializes capacity to 16 via Allocate(int32_t) (je_crt_004b9520). Finally dereferences the const uint16_t& parameter ([esp+0x8]), writes the 16-bit value to element[num], and increments num by 1.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

template <typename T>
class CExoArrayList {
public:
    int32_t num;
    int32_t array_size;
    T *element;

    void Allocate(int32_t size);
    void sub_004bf680(const T &item);
};

template <typename T>
void CExoArrayList<T>::sub_004bf680(const T &item) {
    if (num > array_size) {
        g_pAssertSystem->logger->Report(0x77c, g_szAssertFile, 0);
    }
    if (num == array_size) {
        Allocate(array_size != 0 ? array_size * 2 : 16);
    }
    element[num++] = item;
}

template void CExoArrayList<uint16_t>::sub_004bf680(const uint16_t &item);

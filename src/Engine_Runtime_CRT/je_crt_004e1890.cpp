// Function: je_crt_004e1890
// Address:  0x004e1890 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:38:22.933Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1890
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall lookup method (VA 0x004E1890, 80 bytes, 0 stack args, plain ret) on an object whose 16-bit unsigned identifier resides at offset +0x00. The function dereferences a global double-pointer to reach an inner state object and binds a reference to its embedded sub-state at offset +0x04 (esi = *g_ppState + 4). If the signed 32-bit count/state field at sub-state +0x00 is <= 12 (0x0C), it invokes the global assertion logger ([g_pAssertSystem+0x08]) to report source line 1835 (0x72B) with a null expression pointer. Regardless of the check, it loads the reader pointer from sub-state +0x08 (edx), fetches the table lookup object pointer at reader +0x30 (ecx), widens the 16-bit ID via GetId(), and calls je_res_00658500(id, 7, &val) to query column 7 into an uninitialized stack slot [esp+0x8]. Using branchless neg eax; sbb eax, eax; and eax, [esp+0x8], it returns val on a non-zero lookup result or 0 on failure.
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

struct TableObj {
    int32_t Lookup(uint32_t row, uint32_t col, int32_t *outVal);
};

struct TableReader {
    uint32_t pad[12];
    TableObj *table;
};

struct SubState {
    int32_t count;
    uint32_t pad04;
    TableReader *reader;
};

struct InnerState {
    uint32_t pad00;
    SubState sub;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern InnerState **g_ppState;

struct ItemRef {
    uint16_t m_wId;
    uint32_t GetId() { return m_wId; }
    int32_t sub_004e1890();
};

int32_t ItemRef::sub_004e1890() {
    SubState &s = (*g_ppState)->sub;
    if (s.count <= 12) {
        g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
    }
    int32_t val;
    TableObj *tbl = s.reader->table;
    uint32_t id = GetId();
    return tbl->Lookup(id, 7, &val) ? val : 0;
}

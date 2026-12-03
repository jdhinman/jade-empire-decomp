// Function: je_crt_00519a20
// Address:  0x00519a20 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:15:54.773Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519a20
/*
 * Notes:
 * Purpose: sub_00519a20 (VA 0x00519a20, 193 bytes, Engine_Runtime_CRT.cpp) is a reset/shutdown helper invoked from initialization and teardown paths (callers je_crt_0040ac40 and je_crt_0040c5c0). It destroys two global polymorphic 20-byte container instances via their virtual scalar deleting destructors (vtable slot 0 with flag 1) and nulls both global pointers. When the boolean bShutdown parameter is false (0), it immediately allocates and constructs fresh instances of both containers via global operator new(0x14) (je_crt_006b27aa); when bShutdown is true (non-zero), both globals remain NULL.
 * 
 * Struct Layout & Offsets (sizeof == 0x14 / 20 bytes):
 * - +0x00: vtable pointer (virtual destructor at slot 0, invoked as deleting destructor with parameter 1)
 * - +0x04: void* m_pData (initialized to 0 / NULL)
 * - +0x08: void* m_pAux (initialized to 0 / NULL)
 * - +0x0C: int32_t m_nCount (initialized to 0)
 * - +0x10: int32_t m_nGrow (initialized to 1)
 * 
 * ABI & MSVC 2003 Codegen Rationale:
 * - Declared as a non-static member function (__thiscall, 1-byte boolean stack argument at [esp+0x1c] after frame setup, callee cleanup ret 0x4; ECX is unused and immediately overwritten with the first global pointer).
 * - Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc), the container constructor takes default parameters (nInitialSize = 0, nGrow = 1) with an allocation branch guarded by if (nInitialSize > 0). Because the constructor body contains a potentially throwing expression, the C++ frontend emits an fs:0 C++ EH frame with 8 bytes of local unwind slots (sub esp, 0x8) covering both new expressions. During backend optimization, inlining and constant propagation fold the nInitialSize > 0 branch away and dead-store-eliminate the EH try-level entry writes, while preserving the fs:0 registration, the 8-byte stack frame, and the intermediate EH state reset (mov DWORD PTR [esp+0x18], 0xffffffff) between the two allocations.
 * 
 * Edge Cases & Modding Notes:
 * - Both deletions guard against NULL pointers and only write NULL back inside the non-null branch, avoiding redundant global writes when already torn down.
 * - If operator new returns NULL on allocation failure, each placement path skips field initialization via xor eax, eax and stores NULL cleanly into the corresponding global pointer without crashing.
 * - Modders extending or hooking these global tables must ensure any replacement object preserves the 0x14-byte layout and places a compatible virtual deleting destructor at vtable[0].
 */

#include "je_common.h"

class CResourceTable {
public:
    void* m_pData;
    void* m_pAux;
    int32_t m_nCount;
    int32_t m_nGrow;

    CResourceTable(int32_t nInitialSize = 0, int32_t nGrow = 1)
        : m_pData(0), m_pAux(0), m_nCount(0), m_nGrow(nGrow) {
        if (nInitialSize > 0) {
            m_pData = new int32_t[nInitialSize];
            m_nCount = nInitialSize;
        }
    }
    virtual ~CResourceTable();
};

extern CResourceTable* g_pTableA;
extern CResourceTable* g_pTableB;

class CResourceSystem {
public:
    void sub_00519a20(bool bShutdown);
};

void CResourceSystem::sub_00519a20(bool bShutdown) {
    if (g_pTableA) {
        delete g_pTableA;
        g_pTableA = 0;
    }
    if (g_pTableB) {
        delete g_pTableB;
        g_pTableB = 0;
    }
    if (!bShutdown) {
        g_pTableA = new CResourceTable();
        g_pTableB = new CResourceTable();
    }
}

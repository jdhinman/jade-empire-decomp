// Function: je_crt_0042a150
// Address:  0x0042a150 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:49.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042a150
/*
 * Notes:
 * Purpose: Teardown helper method on HostObj (0x0042a150, 87 bytes, called from AI and UI cleanup paths) that releases two owned member subobjects and a global manager pointer, resetting each pointer to null.
 * 
 * Struct Offsets & Globals:
 * - this+0x120: SubObj120* m_pObj120 (polymorphic type with virtual ~SubObj120(), destroyed via vtable slot 0 scalar deleting destructor with argument 1).
 * - this+0x238: SubObj238* m_pObj238 (non-polymorphic type with out-of-line non-virtual ~SubObj238(), destroyed via direct __thiscall destructor call followed by operator delete).
 * - Global pointer g_pGlobalObj: GlobalObj* (polymorphic type with virtual ~GlobalObj(), destroyed via vtable slot 0 scalar deleting destructor with argument 1).
 * 
 * ABI & Codegen Rationale:
 * Uses implicit __thiscall (this in ECX, 0 stack arguments, plain ret, void return). Under MSVC .NET 2003 /O2 /Oy, the compiler hoists zero into EBX (xor ebx, ebx) for all null checks and pointer clears, interleaves loading [esi+0x120] before storing 0 to [esi+0x238], and schedules the final global store after pop edi; pop esi.
 * 
 * Edge Cases:
 * Each C++ delete safely guards against null pointers before dispatching the destructor/deallocator, and all three pointers are unconditionally zeroed afterwards to prevent dangling references or double-free bugs if cleanup runs more than once.
 */

#include "je_common.h"

struct SubObj238 {
    ~SubObj238();
};

struct SubObj120 {
    virtual ~SubObj120();
};

struct GlobalObj {
    virtual ~GlobalObj();
};

extern GlobalObj* g_pGlobalObj;

class HostObj {
public:
    uint8_t m_pad0[0x120];
    SubObj120* m_pObj120;
    uint8_t m_pad1[0x238 - 0x124];
    SubObj238* m_pObj238;

    void sub_0042a150();
};

void HostObj::sub_0042a150() {
    delete m_pObj238;
    m_pObj238 = 0;
    delete m_pObj120;
    m_pObj120 = 0;
    delete g_pGlobalObj;
    g_pGlobalObj = 0;
}

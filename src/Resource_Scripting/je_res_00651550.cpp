// Function: je_res_00651550
// Address:  0x00651550 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:41.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651550
/*
 * Notes:
 * Purpose: Virtual destructor for a CRes-derived scripting resource object in Resource_Scripting.cpp. When destroyed, it restores its own vtable pointer at offset +0x00 and inspects the 32-bit flag/state field at offset +0x98. If +0x98 is zero, the resource owns seven heap-allocated buffers stored at offsets +0x70, +0x64, +0x5c, +0x54, +0x4c, +0x44, and +0x40 (interleaved with adjacent 32-bit metadata/count fields at +0x48, +0x50, +0x58, +0x60, +0x68, +0x6c and padding through +0x97). Each buffer is freed in descending offset order via delete[] (calling je_crt_006b2306) and immediately cleared to NULL. If +0x98 is non-zero, the resource delegates teardown to a dedicated member cleanup routine (je_res_006504c0) instead of directly freeing those seven buffers. Finally, both paths invoke the base class destructor CResBase::~CResBase (je_res_00657e60).
 * 
 * Struct layout: +0x00 vtable pointer (inherited from 0x40-byte CResBase); +0x40..+0x70 seven owned buffer pointers (+0x40, +0x44, +0x4c, +0x54, +0x5c, +0x64, +0x70) with intervening 32-bit fields; +0x98 external/managed cleanup mode flag.
 * 
 * ABI and codegen rationale: Compiled as a __thiscall virtual destructor under MSVC .NET 2003 (/O2 /EHsc). Because CleanupExternal (je_res_006504c0) is a potentially throwing C++ call while the base subobject CResBase has a non-trivial destructor, MSVC installs an FS:[0] SEH frame (state 0 during the body, reset to -1 right before calling ~CResBase) and spills `this` to [esp+0x8]. Under /O2, the seven consecutive __cdecl delete[] calls coalesce their stack cleanup into a single `add esp, 0x1c`, with the next pointer load/push scheduled ahead of nulling the previous slot.
 * 
 * Edge cases: NULL buffer pointers in the +0x40..+0x70 slots are safe because delete[] is a no-op on NULL, and clearing each slot to NULL prevents dangling pointers if any base-class teardown inspects them. Modders extending or hooking this resource type must maintain the +0x98 ownership invariant to avoid double-frees or leaks.
 */

#include "je_common.h"

class CResBase {
public:
    virtual ~CResBase();
    uint8_t m_basePad[0x3c];
};

class sub_00651550 : public CResBase {
public:
    virtual ~sub_00651550();
    void CleanupExternal();

    uint8_t* m_p40;
    uint8_t* m_p44;
    uint32_t m_n48;
    uint8_t* m_p4c;
    uint32_t m_n50;
    uint8_t* m_p54;
    uint32_t m_n58;
    uint8_t* m_p5c;
    uint32_t m_n60;
    uint8_t* m_p64;
    uint32_t m_n68;
    uint32_t m_n6c;
    uint8_t* m_p70;
    uint8_t m_pad74[0x24];
    uint32_t m_bExternal;
};

sub_00651550::~sub_00651550() {
    if (m_bExternal == 0) {
        delete[] m_p70;
        m_p70 = 0;
        delete[] m_p64;
        m_p64 = 0;
        delete[] m_p5c;
        m_p5c = 0;
        delete[] m_p54;
        m_p54 = 0;
        delete[] m_p4c;
        m_p4c = 0;
        delete[] m_p44;
        m_p44 = 0;
        delete[] m_p40;
        m_p40 = 0;
    } else {
        CleanupExternal();
    }
}

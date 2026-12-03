// Function: je_res_00661ab0
// Address:  0x00661ab0 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:38.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661ab0
/*
 * Notes:
 * Purpose: Default constructor for a script-related resource class in Resource_Scripting.cpp (149 bytes, called by je_res_00662010), derived from a virtual base resource class (CResBase).
 * 
 * Struct Layout & Offsets (total initialized size >= 0x3C bytes):
 * - +0x00: vftable pointer (first set to CResBase vtable during inlined base construction, then overwritten with the derived class vtable).
 * - +0x04..+0x0F (12 bytes): embedded base sub-object constructed by je_crt_00653480 with a non-trivial destructor.
 * - +0x10 (uint16_t): m_nDemands (zeroed as WORD).
 * - +0x14, +0x18, +0x1C (uint32_t each): base resource state/metadata fields (zeroed in order +0x18, +0x10, +0x14, +0x1C).
 * - +0x20 (void*): m_pData pointer (initialized to 0 in CResBase, re-checked after constructing the +0x28 member, and cleared again to 0).
 * - +0x24 (uint32_t): m_nSize (initialized to 0 in CResBase).
 * - +0x28..+0x33 (12 bytes): derived class embedded sub-object of the same 12-byte type, constructed by je_crt_00653480.
 * - +0x34, +0x38 (uint32_t each): derived script resource fields zeroed at the end of construction.
 * 
 * ABI & Codegen Rationale: Uses standard MSVC 7.1 __thiscall constructor ABI (this in ECX, returned in EAX) with /EHsc C++ exception handling (fs:0 frame saving this at [esp+0x8]). EH state starts at -1, transitions to 0 after the inlined CResBase constructor completes (guarding ~CResBase), and transitions to 1 (via byte store) after the +0x28 member finishes constructing (guarding ~CResourceNode before ~CResBase). Because je_crt_00653480 is an external call, the optimizer cannot prove m_pData (+0x20) remained zero across it, preserving the guard branch.
 * 
 * Edge Cases: If m_pData (+0x20) is non-null after constructing the +0x28 sub-object, the constructor invokes the debug/assert logger at g_pExoBase->m_pDebug (offset +0x8 of the global pointer) with line 0xBD5 (3029) and two static strings before resetting all scalar fields to zero. Modders extending this class should preserve the vtable slot order and the 12-byte sub-object alignments at +0x04 and +0x28.
 */

#include "je_common.h"

struct CResourceNode {
    void* m_pHead;
    int32_t m_nCount;
    int32_t m_nCapacity;
    CResourceNode();
    ~CResourceNode();
};

struct CExoDebug {
    void LogAssert(int32_t line, const char* file, const char* msg);
};

struct CExoBase {
    uint32_t m_nPad0;
    uint32_t m_nPad4;
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CResBase {
public:
    CResourceNode m_baseNode;
    uint16_t m_nDemands;
    uint16_t m_nPad12;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    void* m_pData;
    uint32_t m_nSize;

    CResBase() : m_pData(0), m_nSize(0) {}
    virtual ~CResBase();
};

class sub_00661ab0 : public CResBase {
public:
    CResourceNode m_scriptNode;
    uint32_t m_nField34;
    uint32_t m_nField38;

    sub_00661ab0();
    virtual ~sub_00661ab0();
};

sub_00661ab0::sub_00661ab0()
{
    if (m_pData != 0) {
        g_pExoBase->m_pDebug->LogAssert(0xbd5, "Resource_Scripting.cpp", "m_pData == NULL");
    }
    m_nField18 = 0;
    m_nDemands = 0;
    m_nField14 = 0;
    m_nField1C = 0;
    m_pData = 0;
    m_nField34 = 0;
    m_nField38 = 0;
}

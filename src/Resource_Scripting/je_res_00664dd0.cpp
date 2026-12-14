// Function: je_res_00664dd0
// Address:  0x00664dd0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:43:04.748Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664dd0
/*
 * Notes:
 * Role & Subsystem: Default constructor for a derived BioWare Aurora resource handler class (modeled as CResDialogScript in Resource_Scripting.cpp), part of the CRes resource-loader hierarchy sharing the 0x28-byte CResBase base class.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, returns this in EAX, 0 stack arguments).
 * - +0x00..+0x27 (40 B): CResBase base subobject (vtable pointer at +0x00, initialized by CResBase::CResBase at 0x006554a0).
 * - +0x28 (4 B): m_pParsedData — initialized to 0.
 * - +0x2C (4 B): m_nDataSize — initialized to 0.
 * - +0x30 (4 B): m_nLoadedFlag — initialized to 0.
 * - Derived vtable pointer installed at +0x00: 0x007116a4.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes the CResBase default constructor at 0x006554a0.
 * 2. Zero-initializes the three derived DWORD fields at +0x28, +0x2C, and +0x30.
 * 3. Installs the derived class vtable pointer at [esi] and returns this in EAX.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Preserves ESI across the base constructor call; marking CResBase::CResBase() throw() omits SEH unwinding boilerplate.
 * - MSVC 7.1 (/O2) schedules the non-aliasing vtable store mov DWORD PTR [esi], <vtable> after the three EAX=0 field stores.
 */

#include "je_common.h"

class CResBase {
public:
    unsigned char m_pad04[0x24];
    CResBase() throw();
    virtual ~CResBase();
};

class CResDialogScript : public CResBase {
public:
    uint32_t m_pParsedData;
    uint32_t m_nDataSize;
    uint32_t m_nLoadedFlag;

    CResDialogScript();
    virtual ~CResDialogScript();
};

CResDialogScript::CResDialogScript() {
    m_pParsedData = 0;
    m_nDataSize = 0;
    m_nLoadedFlag = 0;
}

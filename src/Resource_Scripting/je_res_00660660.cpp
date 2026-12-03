// Function: je_res_00660660
// Address:  0x00660660 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:10.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660660
/*
 * Notes:
 * Purpose: Releases/unloads a scripting resource instance (CRes-derived class in Resource_Scripting.cpp) and returns 1 (success). Struct layout and offsets: +0x18 (m_pData, pointer to an owned sub-object destroyed via je_res_0065b670 and freed via operator delete je_crt_006b2306), +0x1c (m_nDemands, signed 32-bit demand reference count checked with jl against 1, triggering an assert at line 0x96c / 2412 through global g_pExoBase->m_pcExoDebug at +0x8), and +0x20 (m_bLoaded, 32-bit loaded flag). ABI and codegen rationale: Non-static __thiscall member function receiving `this` in ECX with 0 stack arguments and plain `ret`. MSVC 2003 /O2 preserves `this` in ESI, shrink-wraps EDI push/pop inside the `if (m_bLoaded)` branch, and folds the explicit `if (m_pData)` guard with C++ `delete`'s internal null check into a single `test edi, edi; je` before clearing m_pData and m_bLoaded. Edge cases: unloading with active demands (m_nDemands >= 1) raises a debug assertion but continues; if m_bLoaded is 0, m_pData is left untouched; if m_bLoaded is nonzero with null m_pData, m_bLoaded is still cleared to 0.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMsg);
};

struct CExoBase {
    uint32_t m_pad0;
    uint32_t m_pad4;
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

struct CScriptResourceData {
    ~CScriptResourceData();
};

class CResScript {
public:
    uint8_t m_pad[0x18];
    CScriptResourceData* m_pData;
    int32_t m_nDemands;
    int32_t m_bLoaded;

    int32_t sub_00660660();
};

int32_t CResScript::sub_00660660() {
    if (m_nDemands >= 1) {
        g_pExoBase->m_pcExoDebug->Assert(0x96c, "Resource_Scripting.cpp", "m_nDemands == 0");
    }
    if (m_bLoaded) {
        if (m_pData) {
            delete m_pData;
            m_pData = 0;
        }
        m_bLoaded = 0;
    }
    return 1;
}

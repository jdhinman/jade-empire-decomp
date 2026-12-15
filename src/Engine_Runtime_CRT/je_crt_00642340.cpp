// Function: je_crt_00642340
// Address:  0x00642340 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:54:54.678Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642340
/*
 * Notes:
 * Role and Subsystem:
 * Destructor for BioWare's Aurora resource handle wrapper class CResHelper (compiled into Engine_Runtime_CRT.cpp / resource management runtime). CResHelper manages an owned reference to a CRes resource object registered with the global CExoResMan singleton (g_pExoResMan), handling automatic demand/release pairing and safe reference-counted destruction.
 * 
 * Parameters and Data Layout:
 * - this (CResHelper*, ECX via __thiscall):
 *   - +0x00: vftable pointer (restored to CResHelper's vtable at destructor entry)
 *   - +0x04: int32_t m_bAutoRequest (non-zero if the helper currently holds an active demand/load lock on m_pRes)
 *   - +0x08: CRes* m_pRes (pointer to the underlying resource object, or NULL if unbound)
 * - Global state: g_pExoResMan (CExoResMan* global singleton used by exoresman.cpp).
 * 
 * Algorithm and Side Effects:
 * Restores the CResHelper vftable pointer and checks whether m_pRes is non-null. If m_bAutoRequest is set, invokes m_pRes->Release() to balance the prior demand and clears m_bAutoRequest to 0. It then calls g_pExoResMan->ReleaseResObject(m_pRes) to decrement the resource manager's reference count. When ReleaseResObject returns 0 (indicating no remaining owners), the destructor deletes m_pRes via its virtual scalar deleting destructor (vtable slot 0 with flag 1) and nulls m_pRes.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) as a __thiscall virtual destructor. The compiler loads m_pRes into ECX before storing the vftable pointer into [esi], reusing ECX directly for the conditional m_pRes->Release() call, and emits the standard MSVC null-checked virtual delete sequence (`test ecx, ecx; je; mov edx, [ecx]; push 1; call [edx]`).
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void Release();
};

class CExoResMan {
public:
    int32_t ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    virtual ~CResHelper();

    int32_t m_bAutoRequest;
    CRes* m_pRes;
};

CResHelper::~CResHelper() {
    if (m_pRes != 0) {
        if (m_bAutoRequest) {
            m_pRes->Release();
            m_bAutoRequest = 0;
        }
        if (!g_pExoResMan->ReleaseResObject(m_pRes)) {
            if (m_pRes != 0) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }
}

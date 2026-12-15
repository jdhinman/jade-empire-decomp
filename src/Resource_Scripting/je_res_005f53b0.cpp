// Function: je_res_005f53b0
// Address:  0x005f53b0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:52:48.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f53b0
/*
 * Notes:
 * CResHelper::~CResHelper (VA 0x005f53b0, 76 bytes, Resource_Scripting.cpp) is the virtual destructor for a BioWare Aurora Engine resource helper wrapper that manages the lifetime and asynchronous request state of a CRes resource object.
 * 
 * Object Layout (__thiscall, this in ECX, 0 stack args):
 * - +0x00 vtable pointer: reset to the CResHelper vtable (0x0070BAD0) on destructor entry.
 * - +0x04 m_bAutoRequest (int): flag indicating whether an asynchronous resource load request is currently active on m_pRes.
 * - +0x08 m_pRes (CRes*): pointer to the underlying managed resource object.
 * 
 * Algorithm & Side Effects:
 * 1. If m_pRes is non-null:
 *    a. If m_bAutoRequest is non-zero, calls m_pRes->CancelRequest() (VA 0x00657890) and clears m_bAutoRequest to 0.
 *    b. Calls g_pExoResMan->ReleaseResObject(m_pRes) (global resource manager pointer at VA 0x0076AD7C, method at VA 0x00657DD0).
 *    c. If ReleaseResObject returns 0 (indicating the resource was not retained/destroyed by the resource manager), invokes the virtual scalar deleting destructor on m_pRes (delete m_pRes, vtable slot +0x00 with delete flag 1) and sets m_pRes = NULL.
 * 2. If m_pRes is already null, the destructor returns immediately after restoring the vtable pointer.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * When ReleaseResObject returns non-zero, m_pRes is left untouched without deleting it (the resource manager owns or freed it). MSVC 7.1 (/O2 /Oy) preserves this in ESI, interleaves the vtable store between test ecx, ecx and je, and emits a standard null-guarded virtual deleting destructor call for delete m_pRes, matching all 26 instructions with zero stack delta.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
};

class CExoResMan {
public:
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    virtual ~CResHelper();

    int m_bAutoRequest;
    CRes* m_pRes;
};

CResHelper::~CResHelper() {
    if (m_pRes != 0) {
        if (m_bAutoRequest != 0) {
            m_pRes->CancelRequest();
            m_bAutoRequest = 0;
        }
        if (!g_pExoResMan->ReleaseResObject(m_pRes)) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}

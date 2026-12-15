// Function: je_crt_00642980
// Address:  0x00642980 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:54:47.975Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642980
/*
 * Notes:
 * CResBinaryHelper::~CResBinaryHelper (VA 0x00642980, 76 bytes, Engine_Runtime_CRT.cpp) is the virtual destructor for a CResHelper template specialization (invoked by its scalar deleting destructor or derived destructor at je_crt_006429d0) that releases an owned BioWare Aurora Engine CRes resource object.
 * 
 * Object Layout (__thiscall, this in ECX, 0 stack args):
 * - +0x00 vtable pointer: restored to the specialization's vtable at VA 0x0070E950 on entry.
 * - +0x04 m_bAutoRequest (int): flag indicating whether an asynchronous resource load request is active on m_pRes.
 * - +0x08 m_pRes (CRes*): pointer to the underlying managed CRes resource.
 * 
 * Algorithm & Side Effects:
 * 1. If m_pRes is null, restores the vtable pointer and returns immediately.
 * 2. If m_bAutoRequest is non-zero, calls m_pRes->CancelRequest() (VA 0x00657890) and clears m_bAutoRequest to 0.
 * 3. Calls g_pExoResMan->ReleaseResObject(m_pRes) through the global resource manager singleton at VA 0x0076AD7C (method at VA 0x00657DD0).
 * 4. If ReleaseResObject returns 0 (indicating the resource manager did not own or retain the object), invokes the virtual scalar deleting destructor on m_pRes (vtable slot +0x00 with delete flag 1) and sets m_pRes = NULL.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Oy) preserves this in ESI, schedules the vtable store between test ecx, ecx and je, and emits the standard null-checked virtual deleting destructor sequence for delete m_pRes, matching all 26 instructions with zero stack delta.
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

class CResBinaryHelper {
public:
    virtual ~CResBinaryHelper();

    int m_bAutoRequest;
    CRes* m_pRes;
};

CResBinaryHelper::~CResBinaryHelper() {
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

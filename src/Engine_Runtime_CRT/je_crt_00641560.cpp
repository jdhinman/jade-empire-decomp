// Function: je_crt_00641560
// Address:  0x00641560 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:53:49.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641560
/*
 * Notes:
 * CResTextureHelper::~CResTextureHelper (VA 0x00641560, 76 bytes, Engine_Runtime_CRT.cpp) is a virtual destructor for a CResHelper template specialization used by renderer and runtime resource owners (called from je_render_005d6d30 and je_crt_00641800) to release an owned BioWare Aurora Engine CRes resource object.
 * 
 * Object Layout (__thiscall, this in ECX, 0 stack args):
 * - +0x00 vtable pointer: restored to the specialization's vtable at VA 0x0070E928 upon destructor entry.
 * - +0x04 m_bAutoRequest (int): boolean flag tracking whether an asynchronous resource load request is active on m_pRes.
 * - +0x08 m_pRes (CRes*): pointer to the underlying managed CRes instance.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether m_pRes is non-null; if null, restores the vtable and returns immediately.
 * 2. If m_bAutoRequest is non-zero, invokes m_pRes->CancelRequest() (VA 0x00657890) and resets m_bAutoRequest to 0.
 * 3. Calls g_pExoResMan->ReleaseResObject(m_pRes) via the global resource manager pointer at VA 0x0076AD7C (method at VA 0x00657DD0).
 * 4. If ReleaseResObject returns 0 (the resource manager did not take/retain ownership), deletes m_pRes through its virtual scalar deleting destructor (vtable +0x00 with delete flag 1) and nulls m_pRes.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Oy) preserves this in ESI, interleaves the vtable assignment between test ecx, ecx and je, and emits a null-checked virtual deleting destructor call for delete m_pRes, matching all 26 instructions with zero stack delta.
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

class CResTextureHelper {
public:
    virtual ~CResTextureHelper();

    int m_bAutoRequest;
    CRes* m_pRes;
};

CResTextureHelper::~CResTextureHelper() {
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

// Function: je_crt_0065e840
// Address:  0x0065e840 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:41:02.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e840
/*
 * Notes:
 * CResHelper::~CResHelper (0x0065e840, 75 bytes, Engine_Runtime_CRT.cpp) is the virtual base destructor for Aurora Engine typed resource handles (CResHelper<T, ResType>). It cleanly detaches a managed CRes object from the global resource manager (g_pExoResMan) and frees the resource if it is no longer tracked or referenced.
 * 
 * Parameters and ABI:
 * - __thiscall on CResHelper (this in ECX, 0 stack arguments, plain ret).
 * 
 * Struct layout and offsets:
 * - CResHelper+0x00: vtable pointer (restored to CResHelper's vtable at 0x00710c00 on entry to the destructor).
 * - CResHelper+0x04 (int m_bAutoRequest): flag indicating whether an asynchronous/auto resource request is active on m_pRes.
 * - CResHelper+0x08 (CRes* m_pRes): pointer to the underlying managed resource object (polymorphic, virtual destructor at vtable slot 0).
 * - Global g_pExoResMan (0x0076ad7c): singleton CExoResMan* pointer managing resource lifetimes.
 * 
 * Algorithm and side effects:
 * - Sets the object's vtable to CResHelper's vtable and checks whether m_pRes is non-null; if null, returns immediately.
 * - If m_bAutoRequest is non-zero, invokes m_pRes->CancelRequest() (0x00657890) and clears m_bAutoRequest to 0.
 * - Calls g_pExoResMan->Release(m_pRes) (0x00657dd0). If Release returns 0 (indicating the resource is unowned/untracked by the manager), invokes the virtual deleting destructor on m_pRes (delete m_pRes, pushing flag 1 to vtable[0]) and nulls m_pRes.
 * 
 * Compiler codegen notes:
 * - MSVC 7.1 (/O2) hoists the initial load of m_pRes into ECX before storing the vtable pointer so that if m_bAutoRequest is non-zero, ECX already holds this for m_pRes->CancelRequest().
 * - Re-reads m_pRes after Release() because CancelRequest() and Release() could theoretically alias or mutate fields through this.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
};

class CExoResMan {
public:
    int Release(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    int m_bAutoRequest;
    CRes* m_pRes;

    virtual ~CResHelper();
};

CResHelper::~CResHelper() {
    if (m_pRes != 0) {
        if (m_bAutoRequest != 0) {
            m_pRes->CancelRequest();
            m_bAutoRequest = 0;
        }
        if (g_pExoResMan->Release(m_pRes) == 0) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}

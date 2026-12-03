// Function: je_game_0065f9d0
// Address:  0x0065f9d0 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:29.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f9d0
/*
 * Notes:
 * Function je_game_0065f9d0 (sub_0065f9d0) is the virtual destructor of a BioWare Aurora/Odyssey-derived resource helper class (inheriting CResHelper) in BioWare_GameLogic.cpp. Struct layout: +0x00 vtable pointer; +0x04 int32_t m_bAutoRequest (tracks whether a pending async request must be cancelled); +0x08 CRes* m_pRes (managed resource object); +0x0c CResRef m_cResRef (16-byte resource reference); +0x1c int32_t padding/field; +0x20 int32_t m_bLoaded (non-zero when derived buffers are active); +0x2c char* m_pData1 and +0x30 char* m_pData2 (heap buffers freed via delete[]). Execution flow: installs standard MSVC /EHsc frame (fs:0) with unwind state 0 protecting the CResHelper base subobject, restores derived vtable, and if m_bLoaded != 0 invokes m_pRes vtable slot 6 (+0x18), clears m_bLoaded, and frees m_pData1 and m_pData2 with delete[] (which compiles to two __cdecl operator delete calls with merged add esp, 8). It then unconditionally clears m_pData1 = 0, transitions unwind state to -1, restores the CResHelper vtable, and runs the inlined base destructor: if m_pRes != NULL, cancels an active request via je_res_00657890 when m_bAutoRequest != 0, calls g_pExoResMan->Release(m_pRes) (je_res_00657dd0), and if Release returns 0 destroys m_pRes via its virtual scalar deleting destructor (slot 0, flag 1) and nulls m_pRes. Edge cases: safely no-ops when m_bLoaded == 0 or m_pRes == NULL, and preserves m_pRes when the resource manager still owns/retains it (Release != 0); note m_pData2 is not nulled after deletion.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void OnResourceFreed();

    void CancelRequest();
};

class CExoResMan {
public:
    int32_t Release(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    int32_t m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;
    int32_t m_nField1C;

    virtual ~CResHelper() {
        if (m_pRes != 0) {
            if (m_bAutoRequest != 0) {
                m_pRes->CancelRequest();
                m_bAutoRequest = 0;
            }
            if (!g_pExoResMan->Release(m_pRes)) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

class sub_0065f9d0 : public CResHelper {
public:
    int32_t m_bLoaded;
    int32_t m_nField24;
    int32_t m_nField28;
    char* m_pData1;
    char* m_pData2;

    virtual ~sub_0065f9d0();
};

sub_0065f9d0::~sub_0065f9d0() {
    if (m_bLoaded != 0) {
        m_pRes->OnResourceFreed();
        m_bLoaded = 0;
        delete[] m_pData1;
        delete[] m_pData2;
    }
    m_pData1 = 0;
}

// Function: je_ui_0052be60
// Address:  0x0052be60 (653 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:03:55.938Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052be60
/*
 * Notes:
 * Purpose: maps an index (0..8) into a global 9-entry menu/state descriptor table and applies the corresponding UI state transition. Each record is 48 bytes with a uint32 id at offset 0; the id is dispatched to a state code: 0x00->0x26, 0x70->0x3, 0x72->0x8, 0x7c->0x4, 0xc0->0x13, 0x133a->0x23, 0x15f2->0x24, 0x161d->0x53, 0x161e->0x1b, 0x19cc->0x31, 0x1f0c->0x37. Out-of-range indices (negative or >=9) are reported through the error manager with codes 0x309/0x30a and the file name, but execution continues (assert-style, no abort). The state code is written into the incoming stack argument slot and the SetState call is a tail jump, so the callee's ret 4 cleans the frame. Unknown ids fall through to a bare ret 4. This is menu/animation state plumbing for the GUI layer; the 0x30-byte stride and the id values suggest the table is shared with other UI dispatchers. Register mapping: this in ecx (unused beyond the member call shape), index in esi, table base via lea edx,[esi+esi*2]; shl edx,4.
 */

#include "je_common.h"

struct ErrObj {
    void Error(int code, const char* file, int value);
};
struct ErrMgr {
    uint32_t m_nPad0;
    uint32_t m_nPad4;
    ErrObj* m_pError;
};
extern ErrMgr* g_pErrMgr;

struct TargetObj {
    void SetState(int32_t state);
};
struct TargetMgr {
    uint8_t m_pad00[0xb4];
    TargetObj* m_pObj;
};
extern TargetMgr* g_pTargetMgr;

struct StateRec {
    uint32_t m_nId;
    uint8_t m_pad04[44];
};
extern StateRec g_stateTable[9];

struct CMenuDispatch {
    void sub_0052be60(int32_t nIndex);
};

void CMenuDispatch::sub_0052be60(int32_t nIndex) {
    if (nIndex < 0) {
        g_pErrMgr->m_pError->Error(0x309, "UI_GUI_Menus.cpp", 0);
    }
    if ((uint32_t)nIndex >= 9) {
        g_pErrMgr->m_pError->Error(0x30a, "UI_GUI_Menus.cpp", 0);
    }
    switch (g_stateTable[nIndex].m_nId) {
    case 0x70:
        return g_pTargetMgr->m_pObj->SetState(0x3);
    case 0x7c:
        return g_pTargetMgr->m_pObj->SetState(0x4);
    case 0x72:
        return g_pTargetMgr->m_pObj->SetState(0x8);
    case 0xc0:
        return g_pTargetMgr->m_pObj->SetState(0x13);
    case 0x00:
        return g_pTargetMgr->m_pObj->SetState(0x26);
    case 0x133a:
        return g_pTargetMgr->m_pObj->SetState(0x23);
    case 0x161d:
        return g_pTargetMgr->m_pObj->SetState(0x53);
    case 0x15f2:
        return g_pTargetMgr->m_pObj->SetState(0x24);
    case 0x161e:
        return g_pTargetMgr->m_pObj->SetState(0x1b);
    case 0x1f0c:
        return g_pTargetMgr->m_pObj->SetState(0x37);
    case 0x19cc:
        return g_pTargetMgr->m_pObj->SetState(0x31);
    }
}

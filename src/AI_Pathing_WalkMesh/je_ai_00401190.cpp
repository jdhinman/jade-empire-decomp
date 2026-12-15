// Function: je_ai_00401190
// Address:  0x00401190 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:24:11.385Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401190
/*
 * Notes:
 * OnWalkMeshEvent (AI_Pathing_WalkMesh.cpp, 0x00401190) handles walkmesh/AI event notifications that clear a cached state field (+0x58) on referenced game objects when specific event IDs arrive in mode 1.
 * 
 * Parameters & Key Struct Offsets:
 * - pState (CWalkState*): m_nKey8 (+0x08) and m_nKeyC (+0x0c) are object-ID keys passed by pointer to CWalkManager::Lookup (0x461950); m_nMode (+0x10) gates both event handlers when equal to 1.
 * - pEvent (CWalkEvent*): m_wEventId (+0x00, uint16_t) identifies the event type (7 or 0x2c).
 * - g_pGameApp (0x76c924): m_pWalkManager (+0xa0) points to the CWalkManager/object lookup table.
 * - CWalkNode: virtual GetSub() at vtable offset +0x7c returns CWalkSub*, whose m_nField58 (+0x58) is zeroed when non-null.
 * 
 * Algorithm & Side Effects:
 * First checks `pState->m_nMode == 1 && pEvent != 0 && pEvent->m_wEventId == 7`. When true, resolves the object for `&pState->m_nKey8` via `g_pGameApp->m_pWalkManager->Lookup`, verifies both the node and `node->GetSub()` are non-null, and sets `node->GetSub()->m_nField58 = 0`; repeats the same lookup-and-clear sequence for `&pState->m_nKeyC`. Then independently checks `pState->m_nMode == 1 && pEvent != 0 && pEvent->m_wEventId == 0x2c`; when true, performs the lookup-and-clear sequence for `&pState->m_nKeyC`.
 * 
 * Compiler Codegen Notes:
 * Writing two separate top-level `if` statements (rather than wrapping both in an outer `if (pState->m_nMode == 1)`) prevents MSVC 7.1 (/O2) from shrink-wrapping `push ebp` and `push esi` into the guarded branch while still jump-threading the first `m_nMode != 1` check straight to the epilogue. Caching `CWalkManager* pMgr = g_pGameApp->m_pWalkManager;` before each `Lookup` aligns the `eax/ecx/edx` scratch register phase to match all 72 instructions exactly.
 */

typedef int int32_t;
typedef unsigned short uint16_t;

class CWalkSub {
public:
    char m_pad00[0x58];
    int32_t m_nField58;
};

class CWalkNode {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E();
    virtual CWalkSub* GetSub();
};

class CWalkManager {
public:
    CWalkNode* Lookup(void* pKey);
};

struct CGameApp {
    char m_pad00[0xa0];
    CWalkManager* m_pWalkManager;
};

extern CGameApp* g_pGameApp;

struct CWalkState {
    char m_pad00[8];
    int32_t m_nKey8;
    int32_t m_nKeyC;
    int32_t m_nMode;
};

struct CWalkEvent {
    uint16_t m_wEventId;
};

void __stdcall OnWalkMeshEvent(CWalkState* pState, CWalkEvent* pEvent)
{
    if (pState->m_nMode == 1 && pEvent != 0 && pEvent->m_wEventId == 7) {
        CWalkManager* pMgr = g_pGameApp->m_pWalkManager;
        CWalkNode* pNode = pMgr->Lookup(&pState->m_nKey8);
        if (pNode != 0 && pNode->GetSub() != 0) {
            pNode->GetSub()->m_nField58 = 0;
        }
        CWalkManager* pMgr2 = g_pGameApp->m_pWalkManager;
        CWalkNode* pNode2 = pMgr2->Lookup(&pState->m_nKeyC);
        if (pNode2 != 0 && pNode2->GetSub() != 0) {
            pNode2->GetSub()->m_nField58 = 0;
        }
    }
    if (pState->m_nMode == 1 && pEvent != 0 && pEvent->m_wEventId == 0x2c) {
        CWalkManager* pMgr3 = g_pGameApp->m_pWalkManager;
        CWalkNode* pNode3 = pMgr3->Lookup(&pState->m_nKeyC);
        if (pNode3 != 0 && pNode3->GetSub() != 0) {
            pNode3->GetSub()->m_nField58 = 0;
        }
    }
}

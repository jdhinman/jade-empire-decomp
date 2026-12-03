// Function: je_game_00508730
// Address:  0x00508730 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:01:03.767Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508730
/*
 * Notes:
 * Purpose: CLogicHandler::sub_00508730 (0x00508730, BioWare_GameLogic.cpp) validates a CGameObject* and non-null context argument, casts the object to CCreature* via vtable slot 6 (+0x18), reads stat index 0x23 (35) via je_game_004b8210, looks up column 6 of 2DA table 0x33 (51) at that row via g_pAppManager->GetResManager()->GetTable(0x33)->GetEntry(row, 6, &entryValue) (je_crt_0065e030 / je_res_00658500), dispatches je_crt_005039c0(m_handle, entryValue, 0), and updates stat 0x23 with (0x23, 0, -1, 2.0f) (0x40000000) via je_crt_004be030 before returning g_DefaultResult.
 * 
 * Struct offsets: CGameObject vtable +0x18 (slot 6) is AsCreature(); CCreature +0x08 holds a 4-byte CObjectHandle whose copy constructor checks this != &other before copying m_id; CAppManager +0x00 holds CResManager* m_pResManager.
 * 
 * ABI and codegen rationale (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR-): Uses __thiscall with two stack parameters (ret 0x8) and unused this in ecx. After the second AsCreature() call, dead parameter slot [esp+0x8] is reused by MSVC stack coloring for the address-taken local entryValue (zeroed via mov DWORD PTR [esp+0x14], 0 while pushing GetEntry arguments). Capturing row = pCreature->GetStat(0x23) before GetEntry ensures the exact call order, and invoking the inline CAppManager::GetResManager() getter binds g_pAppManager to ecx before dereferencing [ecx], resolving the ecx/edx allocation with &entryValue. Passing CObjectHandle by value to the __cdecl callee je_crt_005039c0 (add esp, 0xc) emits push ecx and the inlined self-check copy constructor.
 * 
 * Edge cases: If pObj is null, AsCreature() returns null, or pContext is null, no lookups or mutations occur and g_DefaultResult is returned immediately. If the 2DA lookup leaves entryValue unmodified, it remains 0; the final UpdateStat call hardcodes 0x23, 0, -1, and 2.0f.
 */

#include "je_common.h"

struct CObjectHandle {
    uint32_t m_id;
    CObjectHandle(const CObjectHandle& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
};

struct CCreature {
    uint32_t m_pad0;
    uint32_t m_pad4;
    CObjectHandle m_handle;

    int32_t GetStat(int32_t statId);
    void UpdateStat(int32_t statId, int32_t arg1, int32_t arg2, float value);
};

struct CGameObject {
    virtual void ReservedVFunc0();
    virtual void ReservedVFunc1();
    virtual void ReservedVFunc2();
    virtual void ReservedVFunc3();
    virtual void ReservedVFunc4();
    virtual void ReservedVFunc5();
    virtual CCreature* AsCreature();
};

struct C2DATable {
    void GetEntry(int32_t row, int32_t col, int32_t* outValue);
};

struct CResManager {
    C2DATable* GetTable(int32_t tableId);
};

struct CAppManager {
    CResManager* m_pResManager;
    CResManager* GetResManager() { return m_pResManager; }
};

extern CAppManager* g_pAppManager;
extern uint32_t g_DefaultResult;
extern void __cdecl ApplyCreatureEffect(CObjectHandle handle, int32_t value, int32_t flags);

struct CLogicHandler {
    uint32_t sub_00508730(CGameObject* pObj, void* pContext);
};

uint32_t CLogicHandler::sub_00508730(CGameObject* pObj, void* pContext) {
    if (pObj && pObj->AsCreature() && pContext) {
        CCreature* pCreature = pObj->AsCreature();
        int32_t row = pCreature->GetStat(0x23);
        int32_t entryValue = 0;
        g_pAppManager->GetResManager()->GetTable(0x33)->GetEntry(row, 6, &entryValue);
        ApplyCreatureEffect(pCreature->m_handle, entryValue, 0);
        pCreature->UpdateStat(0x23, 0, -1, 2.0f);
    }
    return g_DefaultResult;
}

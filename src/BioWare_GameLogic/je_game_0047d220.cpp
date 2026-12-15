// Function: je_game_0047d220
// Address:  0x0047d220 (502 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:44:19.622Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d220
/*
 * Notes:
 * NWScript VM command handler `VirtualMachineCommands::ExecuteCommandActionStartConversation(int nCommandId, int nParameters)` (502 B, action ID 0x0d / 13).
 * 
 * Parameters & VM stack popping:
 * - Pops from `g_pClientApp->m_pScriptVM` (+0x9c): `oidTarget` (object), `sDialog` (12-byte `ExoString`), and five required integers `nParam2..nParam6`, plus an optional eighth integer `nParam7` (default 1) when `nParameters > 7`. Any stack pop failure destroys `sDialog` and returns `-100` (`0xffffff9c`, VM stack underflow).
 * - Inverts `nParam5` (`nParam5 = (nParam5 == 0)`) and clamps `nParam2` and `nParam3` to `>= 0`.
 * 
 * Action enqueueing & side effects:
 * - If `m_bValidObjectReport` (+0x4) == 1, resolves `m_oidObjectRunScript` (+0x8) via `g_pClientApp->GetGameWorld()->GetGameObject(oidSelf)`.
 * - When the object exists and `CanAddAction()` succeeds, ensures it is registered in `g_pClientApp->m_pActiveObjectList` (+0xa8) if `!IsInActiveList()`, then calls `AddAction(13, 0xFFFF, ...)` with typed parameter pairs `(3, &oidTarget)`, `(4, &sDialog)`, and six `(1, &nParamK)` entries followed by four zero pairs.
 * 
 * Codegen: separate `if (!StackPop...) return -100;` checks keep the error epilogue inline at L77, and inline `GetGameWorld()` aligns `edx`/`eax` at L98.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString(const char* szText);
    ~ExoString();
};

struct ScriptVM {
    int StackPopObject(uint32_t* pOid);
    int StackPopString(ExoString* pStr);
    int StackPopInteger(int32_t* pInt);
};

struct ActionObject {
    int CanAddAction();
    int IsInActiveList();
    void AddAction(
        uint32_t nActionId, uint32_t nGroupId,
        uint32_t nType1, void* pParam1,
        uint32_t nType2, void* pParam2,
        uint32_t nType3, void* pParam3,
        uint32_t nType4, void* pParam4,
        uint32_t nType5, void* pParam5,
        uint32_t nType6, void* pParam6,
        uint32_t nType7, void* pParam7,
        uint32_t nType8, void* pParam8,
        uint32_t nType9, void* pParam9,
        uint32_t nType10, void* pParam10,
        uint32_t nType11, void* pParam11,
        uint32_t nType12, void* pParam12);
};

struct GameWorld {
    ActionObject* GetGameObject(const uint32_t& oid);
};

struct ActiveObjectList {
    void AddObject(ActionObject* pObj, int bFlag);
};

struct ClientApp {
    uint8_t m_pad00[0x9c];
    ScriptVM* m_pScriptVM;
    GameWorld* m_pGameWorld;
    uint8_t m_padA4[0x04];
    ActiveObjectList* m_pActiveObjectList;

    GameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern ClientApp* g_pClientApp;

struct VirtualMachineCommands {
    uint32_t m_pad00;
    uint32_t m_bValidObjectReport;
    uint32_t m_oidObjectRunScript;

    int ExecuteCommandActionStartConversation(int nCommandId, int nParameters);
};

int VirtualMachineCommands::ExecuteCommandActionStartConversation(int nCommandId, int nParameters) {
    ScriptVM* pVM = g_pClientApp->m_pScriptVM;
    ExoString sDialog("");
    uint32_t oidTarget;
    int32_t nParam2;
    int32_t nParam3 = 0;
    int32_t nParam4 = 0;
    int32_t nParam5 = 0;
    int32_t nParam6 = 0;
    int32_t nParam7 = 1;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopString(&sDialog)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam2)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam3)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam4)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam5)) {
        return -100;
    }

    nParam5 = (nParam5 == 0);

    if (!pVM->StackPopInteger(&nParam6)) {
        return -100;
    }

    if (nParameters > 7) {
        if (!pVM->StackPopInteger(&nParam7)) {
            return -100;
        }
    }

    if (nParam2 < 0) {
        nParam2 = 0;
    }
    if (nParam3 < 0) {
        nParam3 = 0;
    }

    if (m_bValidObjectReport == 1) {
        uint32_t oidSelf = m_oidObjectRunScript;
        ActionObject* pObj = g_pClientApp->GetGameWorld()->GetGameObject(oidSelf);
        if (pObj && pObj->CanAddAction()) {
            if (!pObj->IsInActiveList()) {
                g_pClientApp->m_pActiveObjectList->AddObject(pObj, 1);
            }
            pObj->AddAction(
                13, 0xFFFF,
                3, &oidTarget,
                4, &sDialog,
                1, &nParam2,
                1, &nParam3,
                1, &nParam4,
                1, &nParam5,
                1, &nParam6,
                1, &nParam7,
                0, 0,
                0, 0,
                0, 0,
                0, 0);
        }
    }

    return 0;
}

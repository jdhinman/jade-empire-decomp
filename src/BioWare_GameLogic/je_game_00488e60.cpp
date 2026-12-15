// Function: je_game_00488e60
// Address:  0x00488e60 (336 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:56:09.474Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488e60
/*
 * Notes:
 * NWScript VM command handler `VirtualMachineCommands::ExecuteCommandGetJournalEntryFlag(int nCommandId, int nParameters)` (336 B).
 * 
 * Parameters & VM stack popping:
 * - Pops `sName` (12-byte `ExoString`), `nParam1` (int), and `nParam2` (int) from `g_pClientApp->m_pScriptVM` (+0x9c). Any stack pop failure destroys `sName` and returns `-100` (`0xffffff9c`).
 * - Converts `sName` to a 16-byte `ExoResRef` (`char m_resRef[16]`) via `ExoResRef::operator=(const ExoString&)` returning `ExoResRef` by value.
 * 
 * Journal lookup & return value:
 * - Defaults `nResult` to `1`.
 * - If `g_pClientApp->m_pGameWorld` (+0xa0) and `GetPlayer()` are non-null, fetches `PlayerCharacter::GetJournal()` (+0x7f0), calls `FindEntry(resRef)`, then `GetSubEntry(nParam1, nParam2)`, and reads bit 0 (`m_bFlag : 1` at `+0x59`) into `nResult`.
 * - Pushes `nResult` onto the VM stack via `StackPushInteger`; returns `-99` (`0xffffff9d`) on push failure or `0` on success.
 * 
 * Codegen: `char m_resRef[16]` in `ExoResRef` triggers the exact VC7.1 `/GS` stack cookie at `-0x10`, `operator=` returning by value creates the 16-byte hidden temp at `-0x30`, and inline `GetJournal()` loads `+0x7f0` directly into `ecx`.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString();
    ~ExoString();
};

struct ExoResRef {
    char m_resRef[16];

    ExoResRef();
    ExoResRef operator=(const ExoString& sStr);
};

struct ScriptVM {
    int StackPopString(ExoString* pStr);
    int StackPopInteger(int32_t* pInt);
    int StackPushInteger(int32_t nVal);
};

struct JournalSubEntry {
    uint8_t m_pad00[0x59];
    uint8_t m_bFlag : 1;
};

struct JournalEntry {
    JournalSubEntry* GetSubEntry(int32_t nParam1, int32_t nParam2);
};

struct JournalSystem {
    JournalEntry* FindEntry(const ExoResRef& resRef);
};

struct PlayerCharacter {
    uint8_t m_pad000[0x7f0];
    JournalSystem* m_pJournal;

    JournalSystem* GetJournal() { return m_pJournal; }
};

struct GameWorld {
    PlayerCharacter* GetPlayer();
};

struct ClientApp {
    uint8_t m_pad00[0x9c];
    ScriptVM* m_pScriptVM;
    GameWorld* m_pGameWorld;
};

extern ClientApp* g_pClientApp;

struct VirtualMachineCommands {
    int ExecuteCommandGetJournalEntryFlag(int nCommandId, int nParameters);
};

int VirtualMachineCommands::ExecuteCommandGetJournalEntryFlag(int nCommandId, int nParameters) {
    ExoString sName;
    ExoResRef resRef;
    int32_t nParam1;
    int32_t nParam2;

    ScriptVM* pVM = g_pClientApp->m_pScriptVM;
    int32_t nResult = 1;

    if (!pVM->StackPopString(&sName)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam2)) {
        return -100;
    }

    resRef = sName;

    if (g_pClientApp->m_pGameWorld && g_pClientApp->m_pGameWorld->GetPlayer()) {
        JournalSystem* pJournal = g_pClientApp->m_pGameWorld->GetPlayer()->GetJournal();
        if (pJournal) {
            JournalEntry* pEntry = pJournal->FindEntry(resRef);
            if (pEntry) {
                JournalSubEntry* pSub = pEntry->GetSubEntry(nParam1, nParam2);
                if (pSub) {
                    nResult = pSub->m_bFlag;
                }
            }
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }

    return 0;
}

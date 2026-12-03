// Function: je_game_0047afa0
// Address:  0x0047afa0 (579 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:05:38.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047afa0
/*
 * Notes:
 * NWScript virtual machine command handler (CScriptCommands::sub_0047afa0, BioWare_GameLogic.cpp). Purpose: pops a target object ID (je_crt_00694ca0), an integer value (je_crt_006948f0), and a mode index (je_crt_006948f0) from the VM stack; remaps script mode values 0..4 to engine enum values {0, 1, 2, 3, 5}; resolves the executing runner object and validates the target object via CGameObjectArray (je_game_00461950); downcasts the runner to CCreature via vtable slot 6 (+0x18); checks creature eligibility (je_crt_00479bc0); invokes the creature action (je_game_004d0ea0); and logs status/error strings through the __cdecl logger (je_game_00654070). Struct offsets: CScriptCommands +0x04 m_bObjectValid (int32_t, compared to 1), +0x08 m_oidRunner (uint32_t); CAppManager (g_pAppManager) +0x9c m_pVirtualMachine, +0xa0 m_pObjectArray; CScriptLogger (g_pScriptLogger) +0x08 m_pStream; CGameObject vtable +0x18 AsCreature(). ABI & codegen notes: MSVC .NET 2003 __thiscall with two unused stack parameters (ret 0x8) and a 0x14-byte local frame (5 dwords: mode at [esp+0x08], targetId at [esp+0x0c], two lookup temporaries at [esp+0x10]/[esp+0x14], value at [esp+0x18]). Three separate if (!pop) return -100 statements keep the shared -100 (0xffffff9c) return block inline at L25-L29 instead of sinking it to the epilogue. Defining CGameObjectArray::FindObject(uint32_t) as an inline member wrapper calling GetGameObject(&objId) reproduces both stack temporary slots and the exact edx/eax register allocation at both lookup sites. Edge cases: VM stack underflow returns -100; mode > 4 (unsigned) returns 0 without logging; missing target object logs an error and returns 0; failed creature eligibility returns 0 without logging; invalid runner or non-creature runner skips action execution and falls through to the trailing log call, as does successful action execution.
 */

#include "je_common.h"

class CCreature {
public:
    int32_t IsValidForAction();
    void ExecuteAction(int32_t param, uint32_t targetId, int32_t mode);
};

class CGameObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual CCreature* AsCreature();
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* outObjId);
    int32_t StackPopInteger(int32_t* outValue);
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(uint32_t* objId);
    inline CGameObject* FindObject(uint32_t objId) {
        return GetGameObject(&objId);
    }
};

struct CAppManager {
    uint8_t pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

struct CScriptLogger {
    uint8_t pad00[0x08];
    void* m_pStream;
};

extern CAppManager* g_pAppManager;
extern CScriptLogger* g_pScriptLogger;

void LogMessage(void* stream, const char* text);

class CScriptCommands {
public:
    uint8_t pad00[0x04];
    int32_t m_bObjectValid;
    uint32_t m_oidRunner;

    int32_t sub_0047afa0(int32_t commandId, int32_t numParams);
};

int32_t CScriptCommands::sub_0047afa0(int32_t commandId, int32_t numParams) {
    CVirtualMachine* vm = g_pAppManager->m_pVirtualMachine;
    int32_t value;
    uint32_t targetId;
    int32_t mode;

    if (!vm->StackPopObject(&targetId)) {
        return -100;
    }
    if (!vm->StackPopInteger(&value)) {
        return -100;
    }
    if (!vm->StackPopInteger(&mode)) {
        return -100;
    }

    switch (mode) {
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 5;
        break;
    default:
        return 0;
    }

    CGameObject* runner = g_pAppManager->m_pObjectArray->FindObject(m_oidRunner);
    if (m_bObjectValid == 1 && runner != 0) {
        if (g_pAppManager->m_pObjectArray->FindObject(targetId) == 0) {
            LogMessage(g_pScriptLogger->m_pStream, "Invalid target object");
            return 0;
        }
        CCreature* creature = runner->AsCreature();
        if (creature != 0) {
            if (!creature->IsValidForAction()) {
                return 0;
            }
            creature->ExecuteAction(value, targetId, mode);
            LogMessage(g_pScriptLogger->m_pStream, "Action executed");
        }
    }

    LogMessage(g_pScriptLogger->m_pStream, "Command complete");
    return 0;
}

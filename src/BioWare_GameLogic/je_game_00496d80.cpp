// Function: je_game_00496d80
// Address:  0x00496d80 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:56.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496d80
/*
 * Notes:
 * BioWare_GameLogic.cpp NWScript VM command handler (VA 0x00496D80, 181 bytes, __thiscall with 2 unused stack arguments `nCommandId` and `nParameters`, ret 0x8). Purpose: pops a 12-byte managed string/value object (`CGameString`: default ctor at 0x00653480, copy ctor at 0x00653540, dtor at 0x005A1A50) from the scripting virtual machine stack via `CVirtualMachine::StackPopString` (0x00694AF0) and dispatches it by value to a subsystem method at 0x00567960. Struct offsets: dereferences the global application manager pointer (`g_pAppManager`), caching the virtual machine pointer at offset +0x9C into a local pointer (`esi`) before constructing the local 12-byte object; after a successful stack pop, reloads `g_pAppManager` and reads the target AI/game subsystem pointer at offset +0xB4. ABI and codegen notes: compiled under MSVC .NET 2003 with `/EHsc`, creating an `fs:0x0` SEH frame with `0x10` bytes of local stack storage (12 bytes for `strValue` plus a 4-byte compiler temporary holding `esp` during by-value argument copy construction) and tracking EH unwind state `0` around the stack pop and dispatch calls, resetting to `-1` before both destructor paths. Edge cases: if `StackPopString` returns 0 (stack underflow or type mismatch), the local string object is destroyed cleanly and the handler returns `-100` (`0xFFFFFF9C`, BioWare VM stack error code) without invoking the subsystem handler; otherwise it destroys the local string and returns `0`.
 */

#include "je_common.h"

struct CGameString {
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;
    CGameString();
    CGameString(const CGameString& other);
    ~CGameString();
};

struct CVirtualMachine {
    int32_t StackPopString(CGameString* outValue);
};

struct CGameSubsystem {
    void HandleAction(CGameString value);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_padA0[0x14];
    CGameSubsystem* m_pSubsystem;
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t sub_00496d80(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_00496d80(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameString strValue;
    if (!pVM->StackPopString(&strValue)) {
        return -100;
    }
    g_pAppManager->m_pSubsystem->HandleAction(strValue);
    return 0;
}

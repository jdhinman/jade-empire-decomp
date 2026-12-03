// Function: je_game_00498070
// Address:  0x00498070 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:16.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498070
/*
 * Notes:
 * Purpose: je_game_00498070 (sub_00498070 in BioWare_GameLogic.cpp) is a script/virtual-machine command handler using __stdcall (two unused 32-bit stack arguments, ret 0x8). It default-constructs a 12-byte local ScriptValue object (je_crt_00653480), attempts to pop a value into it from the active virtual machine (je_crt_00694af0), and if successful forwards the value to a global script host/state manager (je_crt_0066d3f0).
 * 
 * Struct offsets & layout: AppManager stores a pointer to the VirtualMachine subsystem at offset +0x9c (m_pVirtualMachine). On the stack, the 12-byte ScriptValue resides at [esp+0x00..0x0b], with the MSVC /EHsc exception registration record directly above it (saved fs:0 link at [esp+0x0c], handler pointer at [esp+0x10], and unwind state at [esp+0x14], or [esp+0x18] while an argument is pushed).
 * 
 * ABI & codegen rationale: MSVC .NET 2003 (/O2 /EHsc /GS) omits a /GS stack cookie because ScriptValue contains only 32-bit scalar fields, while generating standard SEH prologue/epilogue and unwind state transitions (0 after construction, -1 before each destructor call to je_render_005a1a50). Routing the global loads through inline GetAppManager()/GetVirtualMachine() accessors causes cl.exe to load g_pAppManager into eax and [eax+0x9c] into ecx, naturally allocating edx for &value in the first call and eax in the second call for a 100% match.
 * 
 * Edge cases: If StackPop returns 0 (e.g., VM stack underflow or type mismatch), the handler destroys the local ScriptValue and returns -100 (0xffffff9c). On non-zero return, ApplyValue is called, ScriptValue is destroyed, and 0 is returned. Neither g_pAppManager, m_pVirtualMachine, nor g_pScriptHost is null-checked, so callers/mods must ensure the game app and VM singletons are initialized.
 */

#include "je_common.h"

struct ScriptValue {
    uint32_t m_nType;
    uint32_t m_nValue;
    uint32_t m_nExtra;
    ScriptValue();
    ~ScriptValue();
};

struct VirtualMachine {
    int StackPop(ScriptValue* pOut);
};

struct AppManager {
    uint8_t m_pad[0x9c];
    VirtualMachine* m_pVirtualMachine;
    inline VirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
};

struct ScriptHost {
    void ApplyValue(ScriptValue* pValue);
};

extern AppManager* g_pAppManager;
extern ScriptHost* g_pScriptHost;

inline AppManager* GetAppManager() { return g_pAppManager; }
inline ScriptHost* GetScriptHost() { return g_pScriptHost; }

int __stdcall sub_00498070(int nCommandId, int nParameters) {
    ScriptValue value;
    if (!GetAppManager()->GetVirtualMachine()->StackPop(&value)) {
        return -100;
    }
    GetScriptHost()->ApplyValue(&value);
    return 0;
}

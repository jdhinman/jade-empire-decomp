// Function: je_game_0048ab00
// Address:  0x0048ab00 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:30.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ab00
/*
 * Notes:
 * Purpose: Script command executor method (`__thiscall`, 2 unused 32-bit stack parameters `commandId` and `paramCount`, `ret 0x8`) in Jade Empire's BioWare game logic subsystem. It pops a 12-byte managed string object (`ScriptParamString`, default-constructed by `je_crt_00653480`, destroyed by `je_render_005a1a50`, C-string extracted by `je_crt_00653f10`) from the script virtual machine and dispatches the extracted string to a virtual handler interface on the currently active game entity.
 * 
 * Struct offsets & vtable layout:
 * - Global manager pointer (`g_pGameManager`): `+0x9c` holds `VirtualMachine*` (calls `je_crt_00694af0` with `&value`, returning non-zero on success); `+0xa0` holds `GameWorld*` (calls `je_game_004246d0` to fetch the active entity).
 * - Active entity (`ActiveEntity`): `+0x1c8` holds `HandlerProvider*`, whose vtable slot 1 (`+0x4`, `GetTargetHandler`) returns `TargetHandler*`.
 * - `TargetHandler`: vtable slot 3 (`+0xc`, `ApplyValue`) accepts the 32-bit value returned by `ScriptParamString::GetCStr()`.
 * 
 * ABI, SEH & codegen rationale:
 * - Standard MSVC 2003 `/EHsc` synchronous exception handling generates the `fs:0x0` unwind frame for the 12-byte local `ScriptParamString` (`sub esp, 0xc`), transitioning the unwind state to `0` after construction and back to `-1` (`0xffffffff`) prior to both early-exit and normal-exit destructor invocations.
 * - Binding intermediate dereferences (`vm`, `world`, `entity`, `provider`, `handler`) to local variables reproduces MSVC 2003's exact register selection (`mov eax, ds:<addr>` at both global reloads and direct `mov ecx, [eax+0x1c8]` into `this` before vtable dispatch) as well as shrink-wrapped `push esi`/`push edi` only along the success path.
 * 
 * Edge cases:
 * - If the virtual machine fails to pop the string argument (`PopString` returns `0`), the local string object is destroyed cleanly via its destructor and the function returns `-100` (`0xffffff9c`), the engine's script-command error status, without touching the world or entity subsystems.
 * - Null checks are not performed on `g_pGameManager`, `m_pVM`, `m_pWorld`, the active entity, `m_pProvider`, or the returned `TargetHandler*`; callers and mod scripts must ensure the global manager and active entity subsystem are initialized before invoking this script command.
 */

#include "je_common.h"

struct ScriptParamString {
    char* m_sText;
    uint32_t m_nLength;
    uint32_t m_nCapacity;
    ScriptParamString();
    ~ScriptParamString();
    const char* GetCStr() const;
};

struct VirtualMachine {
    int32_t PopString(ScriptParamString& outValue);
};

struct TargetHandler {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void ApplyValue(const char* value);
};

struct HandlerProvider {
    virtual void Reserved0();
    virtual TargetHandler* GetTargetHandler();
};

struct ActiveEntity {
    uint8_t m_pad0[0x1c8];
    HandlerProvider* m_pProvider;
};

struct GameWorld {
    ActiveEntity* GetActiveEntity();
};

struct GameManager {
    uint8_t m_pad0[0x9c];
    VirtualMachine* m_pVM;
    GameWorld* m_pWorld;
};

extern GameManager* g_pGameManager;

struct ScriptCommandExecutor {
    int32_t sub_0048ab00(int32_t commandId, int32_t paramCount);
};

int32_t ScriptCommandExecutor::sub_0048ab00(int32_t commandId, int32_t paramCount) {
    ScriptParamString value;
    VirtualMachine* vm = g_pGameManager->m_pVM;
    if (!vm->PopString(value)) {
        return -100;
    }
    GameWorld* world = g_pGameManager->m_pWorld;
    ActiveEntity* entity = world->GetActiveEntity();
    HandlerProvider* provider = entity->m_pProvider;
    TargetHandler* handler = provider->GetTargetHandler();
    handler->ApplyValue(value.GetCStr());
    return 0;
}

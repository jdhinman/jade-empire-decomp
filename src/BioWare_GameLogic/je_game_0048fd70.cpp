// Function: je_game_0048fd70
// Address:  0x0048fd70 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:21.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fd70
/*
 * Notes:
 * Purpose: Script virtual machine command handler in BioWare_GameLogic.cpp (sub_0048fd70, 172 bytes). It pops a string argument from the NWScript/Odyssey virtual machine stack, converts that string into a 16-byte resource reference (ResRef-sized value without a char array trigger), and forwards the resource reference pointer to a game/resource controller subsystem.
 * 
 * Struct & Global Offsets:
 * - Global application/engine manager pointer (`g_pAppManager`) holds two subsystem pointers:
 *   - `+0x9c`: Virtual machine pointer (`VirtualMachine*`), invoked via `je_crt_00694af0` (`StackPopString(BioString*)`) returning a non-zero 32-bit integer on success and 0 on underflow/failure.
 *   - `+0xb4`: Target resource/game controller pointer (`ResourceController*`), invoked via `je_game_0047a3e0` (`ApplyResRef(const BioResRef*)`).
 * - Local stack frame (`0x1c` = 28 bytes below the 12-byte `/EHsc` SEH record at `[esp+0x1c..esp+0x27]`):
 *   - `[esp+0x00]` (12 bytes): `BioString value`, default-constructed via `je_crt_00653480` and destroyed via `je_render_005a1a50` on both exit paths (SEH state `0` during body, reset to `-1` prior to destructor).
 *   - `[esp+0x0c]` (16 bytes): `BioResRef resRef`, constructed from `value` via `je_res_00656be0` with a trivial destructor (no SEH state transition to 1).
 * 
 * ABI & Codegen Rationale:
 * - Non-static member function (`__thiscall`) taking two unused 32-bit stack arguments (`commandId`, `paramCount`), emitting `ret 0x8`.
 * - Declaring `BioResRef` with `uint32_t m_nData[4]` rather than `char[16]` avoids MSVC 2003 `/GS` stack cookie emission (which would enlarge the frame to `0x20` and emit a cookie check).
 * - Storing `g_pAppManager->m_pVirtualMachine` and `g_pAppManager->m_pController` in local pointer variables causes VC7.1 to load the global into `eax` at L9 (`mov eax, ds:<addr>; mov ecx, [eax+0x9c]`) and `ecx` at L29 (`mov ecx, ds:<addr>; mov ecx, [ecx+0xb4]`), matching all `eax`/`edx` `lea` address computations exactly.
 * 
 * Edge Cases & Return Values:
 * - Returns `-100` (`0xffffff9c`, standard VM stack pop error code) if `StackPopString` returns 0, cleanly unwinding and destroying `value` before restoring `fs:0x0`.
 * - Returns `0` (`xor eax, eax`) after constructing `resRef`, invoking the `+0xb4` controller method, and destroying `value`.
 */

#include "je_common.h"

struct BioString {
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;
    BioString();
    ~BioString();
};

struct BioResRef {
    uint32_t m_nData[4];
    BioResRef(const BioString& str);
};

struct VirtualMachine {
    int32_t StackPopString(BioString* outStr);
};

struct ResourceController {
    void ApplyResRef(const BioResRef* resRef);
};

struct AppManager {
    uint8_t m_pad0[0x9c];
    VirtualMachine* m_pVirtualMachine;
    uint8_t m_pad1[0x14];
    ResourceController* m_pController;
};

extern AppManager* g_pAppManager;

struct ScriptCommands {
    int32_t sub_0048fd70(int32_t commandId, int32_t paramCount);
};

int32_t ScriptCommands::sub_0048fd70(int32_t commandId, int32_t paramCount) {
    BioString value;
    VirtualMachine* vm = g_pAppManager->m_pVirtualMachine;
    if (!vm->StackPopString(&value)) {
        return -100;
    }
    BioResRef resRef(value);
    ResourceController* ctrl = g_pAppManager->m_pController;
    ctrl->ApplyResRef(&resRef);
    return 0;
}

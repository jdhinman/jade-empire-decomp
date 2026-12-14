// Function: je_render_00648270
// Address:  0x00648270 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:26:17.908Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648270
/*
 * Notes:
 * Function role and subsystem:
 * Interface-adjusting forwarding method `CAuroraDx9SubInterface::SubmitGeometryBatch` in the Aurora D3D9 renderer subsystem (adjacent to `Dx9_State.h` state-management routines). It adjusts `this` back by `-0x29C` bytes (`0xFFFFFD64`) to the enclosing `CAuroraDx9Device` object and dispatches the geometry-batch call with mode `3`.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraDx9SubInterface*`, embedded at offset `+0x29C` inside `CAuroraDx9Device`) in `ecx`, and three 32-bit integer parameters `nArg0` (`[esp+0x4]`), `nArg1` (`[esp+0x8]`), and `nArg2` (`[esp+0xC]`), cleaned up by the callee (`ret 0xC`).
 * 
 * Algorithm and side effects:
 * 1. Loads `nArg2` into `eax` and `nArg1` into `edx`, pushes constant `3` (`nMode`) and `nArg2`.
 * 2. Loads `nArg0` into `eax`, pushes `nArg1` and `nArg0`.
 * 3. Adjusts `ecx` by `-0x29C` (`add ecx, 0xfffffd64`) and calls `CAuroraDx9Device::SubmitGeometryBatchInternal` (at VA 0x005AF430), returning its result in `eax`.
 * 
 * Edge cases and compiler codegen:
 * Under MSVC 7.1 `/O2 /Oy`, subtracting `0x29C` from `(char*)this` emits `add ecx, 0xfffffd64` directly before the member call, yielding a frameless 10-instruction forwarding thunk.
 */

class CAuroraDx9Device {
public:
    int SubmitGeometryBatchInternal(int nArg0, int nArg1, int nArg2, int nMode);
};

class CAuroraDx9SubInterface {
public:
    int SubmitGeometryBatch(int nArg0, int nArg1, int nArg2);
};

int CAuroraDx9SubInterface::SubmitGeometryBatch(int nArg0, int nArg1, int nArg2) {
    CAuroraDx9Device* pDevice = (CAuroraDx9Device*)((char*)this - 0x29C);
    return pDevice->SubmitGeometryBatchInternal(nArg0, nArg1, nArg2, 3);
}

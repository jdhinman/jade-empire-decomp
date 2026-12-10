// Function: je_crt_00694a70
// Address:  0x00694a70 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:11:14.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694a70
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's NWScript virtual machine (`CVirtualMachine::StackPushVector` in `Engine_Runtime_CRT.cpp`). Pushes a 3D `Vector3` value onto the NWScript evaluation stack as three consecutive 32-bit float slots (`x`, `y`, `z`) tagged with VM stack type `4` (`FLOAT`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CVirtualMachine*` in `ecx` (preserved in `edi`); `vValue` (`Vector3`, 12 bytes by value) on stack (`ret 0xc`).
 * - `+0x190` (`m_oStack`, `CVirtualMachineStack`): embedded stack descriptor (`+0x190` = `m_nStackPointer`, `+0x1a0` = `int* m_pnStackData`), with `AddToTopOfStack(int nType)` at `0x693f50`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls inlined `StackPushFloat(vValue.x)`, `StackPushFloat(vValue.y)`, and `StackPushFloat(vValue.z)` in order.
 * 2. Each `StackPushFloat` invokes `m_oStack.AddToTopOfStack(4)` to reserve/grow the stack and tag the new slot as float (`4`), then writes the raw 32-bit IEEE-754 representation (`*(int*)&fValue`) to `m_pnStackData[m_nStackPointer - 1]`.
 * 3. Always returns `1` (success).
 * 
 * Modding & Codegen Notes:
 * NWScript represents vectors on the VM stack as three scalar floats pushed in `x, y, z` order (and popped in reverse `z, y, x` order). Taking the address of the inlined `float fValue` parameter (`*(int*)&fValue`) forces MSVC 7.1 to allocate a 4-byte scratch slot (`push ecx`) and transfer all three components via integer `mov` instructions instead of x87 `fld`/`fstp`.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    unsigned char m_pad04[0xC];
    int* m_pnStackData;

    void AddToTopOfStack(int nType);
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x190];
    CVirtualMachineStack m_oStack;

    int StackPushFloat(float fValue) {
        m_oStack.AddToTopOfStack(4);
        m_oStack.m_pnStackData[m_oStack.m_nStackPointer - 1] = *(int*)&fValue;
        return 1;
    }

    int StackPushVector(Vector3 vValue);
};

int CVirtualMachine::StackPushVector(Vector3 vValue) {
    StackPushFloat(vValue.x);
    StackPushFloat(vValue.y);
    StackPushFloat(vValue.z);
    return 1;
}

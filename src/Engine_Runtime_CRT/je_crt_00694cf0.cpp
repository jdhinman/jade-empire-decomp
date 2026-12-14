// Function: je_crt_00694cf0
// Address:  0x00694cf0 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:33:07.714Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694cf0
/*
 * Notes:
 * CVirtualMachine::StackPushObject (Engine_Runtime_CRT.cpp) pushes a 32-bit Aurora game object ID onto the NWScript virtual machine's execution stack as an OBJECT value (VM type tag 6).
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CVirtualMachine instance embedding CVirtualMachineStack m_cStack at byte offset +0x190.
 * - CVirtualMachineStack layout (at +0x190 relative to CVirtualMachine):
 *   - m_nStackPointer (int) at +0x00 (+0x190): current top-of-stack element count.
 *   - m_nBasePointer (int) at +0x04 (+0x194): current call-frame base pointer.
 *   - m_nTotalSize (int) at +0x08 (+0x198): allocated stack capacity (grown in 0x100-entry chunks by AddToTopOfStack).
 *   - m_pchAuxFlags (unsigned char*) at +0x0C (+0x19C): parallel array of VM type tags.
 *   - m_pStackNodes (uint32_t*) at +0x10 (+0x1A0): parallel array of 32-bit stack slot payloads.
 * - oidObject (uint32_t, stack arg [esp+0x4]): 32-bit object ID (or OBJECT_INVALID) to push.
 * 
 * Algorithm and side effects:
 * - Calls m_cStack.AddToTopOfStack(6), which grows the stack buffers if needed, records type tag 6, and increments m_nStackPointer.
 * - Writes oidObject into m_cStack.m_pStackNodes[m_cStack.m_nStackPointer - 1] and unconditionally returns 1 (success).
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /Oy), keeping this in ESI and &m_cStack in EDI, the compiler reloads m_nStackPointer from [edi] and m_pStackNodes from [esi+0x1a0], writes the slot via "mov DWORD PTR [ecx+eax*4-0x4], edx", and returns 1, matching all 15 instructions exactly.
 */

#include "je_common.h"

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    unsigned char* m_pchAuxFlags;
    uint32_t* m_pStackNodes;

    void AddToTopOfStack(int nVarType);
};

class CVirtualMachine {
public:
    unsigned char m_pad0[0x190];
    CVirtualMachineStack m_cStack;

    int StackPushObject(uint32_t oidObject);
};

int CVirtualMachine::StackPushObject(uint32_t oidObject) {
    m_cStack.AddToTopOfStack(6);
    m_cStack.m_pStackNodes[m_cStack.m_nStackPointer - 1] = oidObject;
    return 1;
}

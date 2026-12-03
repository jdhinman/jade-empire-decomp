// Function: je_render_00624810
// Address:  0x00624810 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:23:34.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00624810
/*
 * Notes:
 * sub_00624810 (Aurora_Renderer_D3D9.cpp, 140 bytes, called by je_render_00626090, je_render_00626e60, je_render_00626f60, and je_render_0062f3a0) performs type-dispatched D3D9 resource release/invalidation on an AuroraRenderObject. Struct layout: +0x00 uint32_t m_typeId (runtime type identifier compared sequentially against five global uint32_t type tokens), +0x3c RenderBufferState m_bufferState (embedded subobject with a 1-arg __thiscall reset helper je_render_005a1e00(0) and a uint32_t m_count at subobject +0x04 / object +0x40 zeroed after the call), and +0x76 uint16_t m_keepStateFlag. Dispatch behavior: for types A (je_render_0059d160) and B (je_render_0059d150), it retrieves the sub-resource pointer, invokes je_render_00622570(), and resets m_bufferState only when m_keepStateFlag (+0x76) is zero; for types C (je_render_0059d010) and E (je_render_0059d0e0), it retrieves the sub-resource pointer and directly tail-calls je_render_00622570() without modifying m_bufferState; for type D (je_render_0059d100), it invokes je_render_00622570() and unconditionally resets m_bufferState regardless of +0x76. ABI and codegen (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope): __thiscall member function (this in ECX preserved in ESI, zero stack args, plain ret). The first branch reuses ECX directly for je_render_0059d160, while later else-if blocks reload ECX from ESI. Tail-merging combines type B into type A's call/flag check, merges type D's reset into the shared m_bufferState reset block (advancing dead ESI via add esi, 0x3c so m_count writes to [esi+0x4]), and turns types C and E into sibling tail jumps (pop esi; jmp). Edge cases: unknown m_typeId values safely no-op, non-zero +0x76 preserves m_bufferState for types A/B only, and accessors are assumed to return non-null pointers when their type token matches.
 */

#include "je_common.h"

extern uint32_t g_typeIdA;
extern uint32_t g_typeIdB;
extern uint32_t g_typeIdC;
extern uint32_t g_typeIdD;
extern uint32_t g_typeIdE;

class RenderResource {
public:
    void ReleaseDeviceData();
};

class RenderBufferState {
public:
    uint32_t m_data;
    uint32_t m_count;

    void ClearSlots(uint32_t value);
    void Reset() {
        ClearSlots(0);
        m_count = 0;
    }
};

class AuroraRenderObject {
public:
    uint32_t m_typeId;
    uint8_t m_pad04[0x38];
    RenderBufferState m_bufferState;
    uint8_t m_pad44[0x32];
    uint16_t m_keepStateFlag;

    RenderResource* AsTypeA();
    RenderResource* AsTypeB();
    RenderResource* AsTypeC();
    RenderResource* AsTypeD();
    RenderResource* AsTypeE();

    void sub_00624810();
};

void AuroraRenderObject::sub_00624810() {
    uint32_t typeId = m_typeId;
    if (typeId == g_typeIdA) {
        AsTypeA()->ReleaseDeviceData();
        if (m_keepStateFlag == 0) {
            m_bufferState.Reset();
        }
    } else if (typeId == g_typeIdB) {
        AsTypeB()->ReleaseDeviceData();
        if (m_keepStateFlag == 0) {
            m_bufferState.Reset();
        }
    } else if (typeId == g_typeIdC) {
        AsTypeC()->ReleaseDeviceData();
    } else if (typeId == g_typeIdD) {
        AsTypeD()->ReleaseDeviceData();
        m_bufferState.Reset();
    } else if (typeId == g_typeIdE) {
        AsTypeE()->ReleaseDeviceData();
    }
}

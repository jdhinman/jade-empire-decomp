// Function: je_render_0059e0a0
// Address:  0x0059e0a0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-28T13:42:58.035Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059e0a0
/*
 * Notes:
 * Purpose: Copies transform and state properties from a linked source object (`m_pSource` at `this+0x04`) into `this` (`Aurora_Renderer_D3D9.cpp`). Struct offsets: `this+0x04` holds `SourceState*`; `this+0x08` (`Vector3`, 12 B) receives `src+0x10`; `this+0x14` (`Quaternion`, 16 B) receives `src+0x1c`; `this+0x24` (`uint32_t`) receives `src+0x34`; `this+0x44`, `+0x48`, `+0x4c` receive `src+0x50`, `+0x54`, and `+0x4c` respectively. ABI & codegen: `__thiscall` non-static member function (`this` in `ECX`, plain `ret`). Assigning the 4-byte `uint32_t` fields first keeps them in `EAX`/`EDX` before pushing `ESI`/`EDI` for the 12-byte and 16-byte struct copies (`LEA` + dword `MOV` sequences), and using integer 32-bit types avoids x87 `fld`/`fstp` generation. Edge cases: No null check is performed on `m_pSource`, so callers must ensure `this+0x04` is valid before invoking.
 */

#include "je_common.h"

struct SourceState {
    uint8_t pad0[0x10];
    Vector3 position;
    Quaternion orientation;
    uint8_t pad2c[0x8];
    uint32_t field_34;
    uint8_t pad38[0x14];
    uint32_t field_4c;
    uint32_t field_50;
    uint32_t field_54;
};

struct RendererNode {
    uint32_t vtbl;
    SourceState* m_pSource;
    Vector3 m_position;
    Quaternion m_orientation;
    uint32_t m_field24;
    uint8_t pad28[0x1c];
    uint32_t m_field44;
    uint32_t m_field48;
    uint32_t m_field4c;

    void sub_0059e0a0();
};

void RendererNode::sub_0059e0a0() {
    SourceState* src = m_pSource;
    m_field44 = src->field_50;
    m_field4c = src->field_4c;
    m_field48 = src->field_54;
    m_position = src->position;
    m_orientation = src->orientation;
    m_field24 = src->field_34;
}

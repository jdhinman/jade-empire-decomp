// Function: je_game_00685d80
// Address:  0x00685d80 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:42.146Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685d80
/*
 * Notes:
 * Purpose: Virtual destructor for a polymorphic game-logic object in BioWare_GameLogic.cpp (VA 0x00685d80, 157 bytes). It restores the class vtable pointer at +0x00, tears down two owned heap-allocated polymorphic subobjects, and destroys three embedded member subobjects in reverse declaration order.
 * 
 * Struct Layout & Offsets:
 * - +0x00: vtable pointer (written on entry before destructor body executes).
 * - +0x10: owned pointer to a polymorphic object with a virtual destructor at vtable slot 0; deleted via scalar deleting destructor (flag 1) and cleared to 0 if non-null.
 * - +0x2C: second owned pointer to a polymorphic object; deleted via vtable slot 0 (flag 1) and cleared to 0 if non-null.
 * - +0x54: 12-byte dynamic buffer/array container (data pointer at +0x54, count at +0x58, capacity at +0x5C, matching BioWare's CExoArrayList layout) whose inlined destructor checks m_pData != 0 and releases it via operator delete (je_crt_006b2306).
 * - +0x60: second 12-byte dynamic buffer/array container (data pointer at +0x60) with the same inlined null-checked operator delete teardown.
 * - +0x70: embedded audio subobject destroyed via an out-of-line __thiscall destructor call to je_audio_006766e0 with ecx = this + 0x70.
 * 
 * ABI & Codegen Rationale:
 * - Implicit __thiscall (this in ECX, 0 stack arguments, plain ret) under MSVC .NET 2003 (/TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope).
 * - Standard /EHsc SEH frame (fs:0x0) saves this on the stack and tracks 3 member unwind states: state 2 during the body, stepped down via byte stores to 1 before +0x70 and 0 during +0x60's inlined destructor, and finally dword store -1 during +0x54's inlined destructor (which reuses esi for the loaded pointer once this is dead).
 * 
 * Edge Cases & Modding Guidance:
 * - Null pointers at +0x10, +0x2C, +0x54, and +0x60 are safely skipped without invoking virtual destructors or CRT deallocation.
 * - Hooks or custom subclasses must keep the exact field offsets (+0x10, +0x2C, +0x54, +0x60, +0x70), ensure objects at +0x10/+0x2C provide a virtual destructor at vtable[0], and allocate +0x54/+0x60 buffers with the matching CRT heap allocator.
 */

#include "je_common.h"

struct VirtualObj {
    virtual ~VirtualObj();
};

struct AudioMember {
    ~AudioMember();
};

struct BufMember {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    ~BufMember() {
        if (m_pData) {
            operator delete(m_pData);
        }
    }
};

class sub_00685d80 {
public:
    uint8_t m_pad04[0x0c];
    VirtualObj* m_pObj10;
    uint8_t m_pad14[0x18];
    VirtualObj* m_pObj2C;
    uint8_t m_pad30[0x24];
    BufMember m_buf54;
    BufMember m_buf60;
    uint32_t m_field6C;
    AudioMember m_audio70;

    virtual ~sub_00685d80();
};

sub_00685d80::~sub_00685d80() {
    if (m_pObj10) {
        delete m_pObj10;
        m_pObj10 = 0;
    }
    if (m_pObj2C) {
        delete m_pObj2C;
        m_pObj2C = 0;
    }
}

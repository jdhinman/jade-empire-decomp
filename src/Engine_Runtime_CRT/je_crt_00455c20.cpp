// Function: je_crt_00455c20
// Address:  0x00455c20 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:26.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00455c20
/*
 * Notes:
 * Purpose: Constructor for a derived animation/spatial node class (size 0x44 bytes) that initializes its polymorphic base class via je_game_00454310(arg4, arg3), sets its vtable pointer, stores a 16-bit identifier, queries the node's initial position via je_anim_00455650, seeds two position/interpolation vectors with that starting position, and copies a caller-supplied target 3D vector.
 * 
 * Struct layout and offsets:
 * - 0x00..0x17: Polymorphic base subobject (vftable at 0x00, 5 dwords of base state at 0x04..0x17), constructed by je_game_00454310(arg4, arg3) and torn down by a virtual destructor on exception unwind.
 * - 0x18 (uint16_t m_id): 16-bit identifier assigned from stack parameter 1.
 * - 0x1A..0x1F: Alignment padding / uninitialized 4-byte field at 0x1C.
 * - 0x20..0x2B (ZeroVec3 m_vec20): Current/start 3D vector, default-zeroed then set to GetPosition().
 * - 0x2C..0x37 (ZeroVec3 m_vec2c): Secondary/previous 3D vector, default-zeroed then set via chained assignment from GetPosition().
 * - 0x38..0x43 (ZeroVec3 m_vec38): Target 3D vector, default-zeroed then copied from const reference parameter 2.
 * 
 * ABI and codegen rationale: Uses MSVC __thiscall (this in ECX, 4 stack args, callee cleanup ret 0x10, returning this in EAX). Because the base class has a non-trivial virtual destructor and je_anim_00455650 may throw under /EHsc, MSVC installs a standard fs:0 SEH frame with local frame 0x10 (4 bytes saving this for unwind plus 12 bytes for the hidden struct-return buffer of GetPosition). Default-constructing the three ZeroVec3 members emits the nine xor-zeroed stores (0x20..0x40) and shares EAX=0 to set SEH state=0 before invoking GetPosition. Writing m_id = id in the constructor body rather than the initializer list matches the exact scheduling of mov [esi+0x18], dx right before the call, and chaining m_vec2c = m_vec20 = GetPosition() reproduces the exact double dereference of EAX without spilling to EDI.
 * 
 * Edge cases: If je_anim_00455650 throws an exception, the SEH unwind handler invokes ~CBaseAnimNode() using the saved this pointer on the stack. Parameter 2 is passed by const reference (non-null pointer assumed); passing a null pointer would fault when copying m_vec38.
 */

#include "je_common.h"

struct ZeroVec3 {
    float x;
    float y;
    float z;
    ZeroVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CBaseAnimNode {
public:
    CBaseAnimNode(uint32_t arg4, uint32_t arg3);
    virtual ~CBaseAnimNode();
    ZeroVec3 GetPosition();

    uint32_t m_pad04[5];
};

class sub_00455c20 : public CBaseAnimNode {
public:
    sub_00455c20(uint16_t id, const ZeroVec3& target, uint32_t arg3, uint32_t arg4);
    virtual ~sub_00455c20();

    uint16_t m_id;
    uint16_t m_pad1a;
    uint32_t m_pad1c;
    ZeroVec3 m_vec20;
    ZeroVec3 m_vec2c;
    ZeroVec3 m_vec38;
};

sub_00455c20::sub_00455c20(uint16_t id, const ZeroVec3& target, uint32_t arg3, uint32_t arg4)
    : CBaseAnimNode(arg4, arg3)
{
    m_id = id;
    m_vec2c = m_vec20 = GetPosition();
    m_vec38 = target;
}

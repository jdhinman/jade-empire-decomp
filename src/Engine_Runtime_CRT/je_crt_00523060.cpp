// Function: je_crt_00523060
// Address:  0x00523060 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:11.820Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00523060
/*
 * Notes:
 * Purpose: Default __thiscall constructor (sub_00523060) for a polymorphic derived UI/runtime class inheriting from CGrandBase (constructed via je_crt_00521e70) through an inlined intermediate base CMidBase. It initializes base state, installs the derived vftable, constructs three embedded UI subobjects, and sets default scalar configuration values before returning `this` in EAX.
 * 
 * Struct Layout & Offsets:
 * - 0x00..0x97: Polymorphic base CGrandBase (vftable pointer at 0x00 plus 0x94 bytes of base state; constructed by je_crt_00521e70, unwound when EH state >= 0).
 * - 0x98..0xa7: Four 32-bit fields (0x98, 0x9c, 0xa0, 0xa4) zero-initialized by the inlined CMidBase constructor.
 * - 0xa8..0xbb: Derived scalar fields set in the constructor body after member construction: 0xa8 = 0, 0xac = 0, uint8_t flag/mode at 0xb0 = 4 (3 bytes padding at 0xb1..0xb3), int32_t sentinel/index at 0xb4 = -1, and an uninitialized 4-byte field at 0xb8.
 * - 0xbc..0x17f: First CUiMemberA subobject (size 0xc4, constructed via je_ui_00528630; advances EH state to 1).
 * - 0x180..0x243: Second CUiMemberA subobject (size 0xc4, constructed via je_ui_00528630; advances EH state to 2).
 * - 0x244+: Trailing CUiMemberB subobject (constructed via je_ui_00527270).
 * 
 * ABI & Codegen Rationale:
 * Compiled under MSVC .NET 2003 (/O2 /Ob2 /Oy /EHsc), the constructor establishes a standard fs:0x0 SEH frame (initial state -1, saved `this` at [esp+0x8]). Because 0x98..0xa4 live in the inlined intermediate base CMidBase, MSVC emits their four zero stores (reusing xor edi,edi) after je_crt_00521e70 and strictly before setting EH state 0 and writing the derived vftable at [esi]. After the final potentially throwing subobject constructor (je_ui_00527270 at 0x244), MSVC overlaps reloading the previous SEH link from [esp+0xc] with the non-throwing scalar stores at 0xa8..0xb4 before unlinking fs:0x0 and returning `this`.
 * 
 * Edge Cases & Modding Notes:
 * If any subobject constructor throws, the SEH unwind table destroys already-constructed members and the base class in reverse order (0x180 -> 0xbc -> base). Offset 0xb8 is intentionally left untouched here. When hooking or extending this class, preserve the 0xc4 stride between the two CUiMemberA instances (0xbc, 0x180) and the 0x244 offset of CUiMemberB.
 */

#include "je_common.h"

struct CGrandBase {
    uint8_t m_pad[0x94];
    CGrandBase();
    virtual ~CGrandBase();
};

struct CMidBase : public CGrandBase {
    int32_t m_field98;
    int32_t m_field9c;
    int32_t m_fielda0;
    int32_t m_fielda4;
    CMidBase() : CGrandBase(), m_field98(0), m_field9c(0), m_fielda0(0), m_fielda4(0) {}
};

struct CUiMemberA {
    uint8_t m_pad[0xc4];
    CUiMemberA();
    ~CUiMemberA();
};

struct CUiMemberB {
    uint8_t m_pad[0x10];
    CUiMemberB();
    ~CUiMemberB();
};

class sub_00523060 : public CMidBase {
public:
    int32_t m_fielda8;
    int32_t m_fieldac;
    uint8_t m_fieldb0;
    int32_t m_fieldb4;
    int32_t m_fieldb8;
    CUiMemberA m_memberBc;
    CUiMemberA m_member180;
    CUiMemberB m_member244;

    sub_00523060();
    virtual ~sub_00523060();
};

sub_00523060::sub_00523060()
    : CMidBase()
    , m_memberBc()
    , m_member180()
    , m_member244()
{
    m_fielda8 = 0;
    m_fieldac = 0;
    m_fieldb0 = 4;
    m_fieldb4 = -1;
}

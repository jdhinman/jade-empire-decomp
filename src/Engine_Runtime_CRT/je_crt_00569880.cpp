// Function: je_crt_00569880
// Address:  0x00569880 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:40:18.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569880
/*
 * Notes:
 * Subsystem & Role:
 * Default constructor for a tagged event/node structure (`CGameEventNode`, type tag `9`) in Engine_Runtime_CRT.cpp. Initializes an embedded sub-structure at offset +0x10 and resets the node's own identifier, flags, and type tag fields.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CGameEventNode` being constructed; returned in `eax`.
 *   - Offset +0x00 (`int m_nEventType`): Node/event type discriminator, set to `9`.
 *   - Offset +0x04 (`int m_nSourceId`): Initialized to `-1`.
 *   - Offset +0x08 (`int m_nTargetId`): Initialized to `-1`.
 *   - Offset +0x0c (`int m_nFlags`): Initialized to `0`.
 *   - Offset +0x10..+0x20 (`CEffectSubData m_SubData`): Embedded subobject whose inline constructor sets +0x10 = `-1`, +0x14 = `0`, +0x18 = `0`, +0x1c = `0`, and byte +0x20 = `0`.
 *   - Offset +0x60 (`int m_nLinkedId`): Initialized to `-1`.
 * 
 * Algorithm & Side Effects:
 * 1. Runs `m_SubData`'s inline constructor before the outer constructor body, initializing offsets `+0x10` through `+0x20`.
 * 2. Sets `m_nSourceId = -1`, `m_nTargetId = -1`, `m_nFlags = 0`, `m_nLinkedId = -1`, and finally `m_nEventType = 9`.
 * 3. Returns `this` in `eax`.
 * 
 * Edge Cases & Codegen Details:
 * - MSVC 7.1 (/O2) hoists constants `0` (`xor ecx, ecx`) and `-1` (`or edx, 0xffffffff`) into registers once before the store sequence to minimize code size, and preserves the exact store order dictated by member subobject construction followed by body assignments.
 * - Padding bytes between `+0x21` and `+0x5f` are left untouched by this constructor.
 */

struct CEffectSubData {
    int m_nSubId;
    int m_nParam0;
    int m_nParam1;
    int m_nParam2;
    unsigned char m_bActive;

    CEffectSubData()
        : m_nSubId(-1), m_nParam0(0), m_nParam1(0), m_nParam2(0), m_bActive(0) {}
};

class CGameEventNode {
public:
    int m_nEventType;
    int m_nSourceId;
    int m_nTargetId;
    int m_nFlags;
    CEffectSubData m_SubData;
    unsigned char m_pad24[0x3c];
    int m_nLinkedId;

    CGameEventNode();
};

CGameEventNode::CGameEventNode() {
    m_nSourceId = -1;
    m_nTargetId = -1;
    m_nFlags = 0;
    m_nLinkedId = -1;
    m_nEventType = 9;
}

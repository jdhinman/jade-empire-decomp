// Function: je_render_00607e40
// Address:  0x00607e40 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:16:04.368Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607e40
/*
 * Notes:
 * Function role and subsystem:
 * Virtual member method `CAuroraRenderObject::OrLastAttachmentFlags` in the Aurora D3D9 renderer subsystem (referenced in three renderer vtables at VAs 0x00707220, 0x0070A9B8, and 0x0070F190). It updates bitmask flags on the most recently appended attachment/sub-object entry in the render object's internal pointer array.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CAuroraRenderObject*`) in `ecx` and a single 32-bit `unsigned int nFlags` bitmask argument on the stack (`[esp+0x4]`, callee-cleaned via `ret 0x4`).
 * - `this + 0x268`: `CAuroraAttachmentEntry** m_pAttachments` (dynamic array of attachment pointers).
 * - `this + 0x26C`: `int m_nNumAttachments` (current element count).
 * - `entry + 0x14`: `unsigned int m_nFlags` (bitmask flags on the attachment entry).
 * 
 * Algorithm and side effects:
 * 1. Loads `m_nNumAttachments` from `[ecx+0x26C]` and subtracts 1 to compute `nLastIndex`.
 * 2. If `nLastIndex < 0` (`js` taken, i.e., the array is empty), returns immediately with no side effects.
 * 3. Otherwise loads the array base pointer `m_pAttachments` from `[ecx+0x268]`, indexes `m_pAttachments[nLastIndex]`, and bitwise-ORs `nFlags` into `entry->m_nFlags` at offset `+0x14`.
 * 
 * Edge cases and compiler codegen:
 * Empty arrays (`m_nNumAttachments == 0`) are safely guarded by the signed `sub eax, 1; js` check. Under MSVC 7.1 `/O2 /Oy`, no callee-saved registers or stack frame are needed, yielding a compact 8-instruction leaf method.
 */

struct CAuroraAttachmentEntry {
    unsigned char m_pad00[0x14];
    unsigned int m_nFlags;
};

class CAuroraRenderObject {
public:
    unsigned char m_pad00[0x268];
    CAuroraAttachmentEntry** m_pAttachments;
    int m_nNumAttachments;

    void OrLastAttachmentFlags(unsigned int nFlags);
};

void CAuroraRenderObject::OrLastAttachmentFlags(unsigned int nFlags) {
    int nLastIndex = m_nNumAttachments - 1;
    if (nLastIndex >= 0) {
        m_pAttachments[nLastIndex]->m_nFlags |= nFlags;
    }
}

// Function: je_render_0063e5b0
// Address:  0x0063e5b0 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:50:39.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e5b0
/*
 * Notes:
 * CShaderBank::SelectShaderVariant selects the appropriate precompiled `CVertexShaderProgram*` from the shader bank based on a material/render feature bitmask and a special-path enable flag.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CShaderBank`, storing 11 contiguous `CVertexShaderProgram*` slots from `+0xb8` to `+0xe0`:
 *   - Unlit variants: base (`+0xb8`), mode 1..4 (`+0xbc..+0xc8`).
 *   - Lit variants (`nFlags & 0x1`): base (`+0xcc`), mode 1..4 (`+0xd0..+0xdc`).
 *   - Special variant (`nFlags & 0x2`): `m_pSpecialShader` (`+0xe0`).
 * - Stack arguments (`__thiscall`, `ret 0x8`): `unsigned int nFlags`, `bool bAllowSpecial`.
 * 
 * Algorithm & Side Effects:
 * - Pure read-only lookup with no side effects or external calls.
 * - Requires bit `0x10`; otherwise returns null.
 * - When bit `0x2` is set, returns `m_pSpecialShader` only if `bAllowSpecial` is true and neither bit `0x1` nor any of `0xf000` is set; otherwise returns null.
 * - Otherwise dispatches on bit `0x1` (lit vs unlit) and selects mode 1..4 in priority order `0x1000`, `0x2000`, `0x4000`, `0x8000`, falling back to the base variant.
 * 
 * Compiler Codegen:
 * - Structuring the top-level dispatch as an `if / else if / else` chain keeps the shared `xor eax, eax; ret 0x8` block inline at L3 right after `test al, 0x10; jne` (`53/53`).
 */

#include "je_common.h"

class CVertexShaderProgram;

class CShaderBank {
public:
    CVertexShaderProgram* SelectShaderVariant(unsigned int nFlags, bool bAllowSpecial);

    unsigned char m_pad[0xb8];
    CVertexShaderProgram* m_pUnlitBase;
    CVertexShaderProgram* m_pUnlitMode1;
    CVertexShaderProgram* m_pUnlitMode2;
    CVertexShaderProgram* m_pUnlitMode3;
    CVertexShaderProgram* m_pUnlitMode4;
    CVertexShaderProgram* m_pLitBase;
    CVertexShaderProgram* m_pLitMode1;
    CVertexShaderProgram* m_pLitMode2;
    CVertexShaderProgram* m_pLitMode3;
    CVertexShaderProgram* m_pLitMode4;
    CVertexShaderProgram* m_pSpecialShader;
};

CVertexShaderProgram* CShaderBank::SelectShaderVariant(unsigned int nFlags, bool bAllowSpecial) {
    if (!(nFlags & 0x10)) {
        return 0;
    } else if (nFlags & 0x2) {
        if (bAllowSpecial && !(nFlags & 0x1) && !(nFlags & 0xf000)) {
            return m_pSpecialShader;
        }
        return 0;
    } else if (nFlags & 0x1) {
        if (nFlags & 0x1000) return m_pLitMode1;
        else if (nFlags & 0x2000) return m_pLitMode2;
        else if (nFlags & 0x4000) return m_pLitMode3;
        else if (nFlags & 0x8000) return m_pLitMode4;
        else return m_pLitBase;
    } else {
        if (nFlags & 0x1000) return m_pUnlitMode1;
        else if (nFlags & 0x2000) return m_pUnlitMode2;
        else if (nFlags & 0x4000) return m_pUnlitMode3;
        else if (nFlags & 0x8000) return m_pUnlitMode4;
        else return m_pUnlitBase;
    }
}

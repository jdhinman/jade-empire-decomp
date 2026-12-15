// Function: je_render_005daaf0
// Address:  0x005daaf0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:38:14.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005daaf0
/*
 * Notes:
 * CAuroraTextObject::GetFontPixelHeight (Aurora_Renderer_D3D9.cpp) computes the integer height of the assigned font in virtual screen units for a D3D9 Aurora UI text object (virtual vtable method).
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, no stack args).
 * - `this+0x1c` (`int m_nFontIndex`): active font index for this text element.
 * - Global `g_pFontManager` (`CAuroraFontManager*`): singleton font registry queried via `GetFont(m_nFontIndex)`.
 * 
 * Algorithm and side effects:
 * 1. Loads `m_nFontIndex` from `this+0x1c` and resolves `CAuroraFont*` through `g_pFontManager->GetFont(m_nFontIndex)`.
 * 2. Calls `CAuroraFont::GetLineHeight()` to obtain the font's normalized float line height.
 * 3. Multiplies by `GetReferenceScreenHeight()` (`1000.0f` virtual vertical scale), truncates toward zero to `int`, and returns the result in `EAX`. No member state is modified.
 * 
 * Edge cases:
 * - Assumes `g_pFontManager` is initialized and `m_nFontIndex` is valid; out-of-range indices return null from `GetFont` and are not null-checked here.
 * 
 * Codegen:
 * - MSVC 7.1 (`/O2 /G7`) allocates an 8-byte stack frame (`sub esp, 8`) to spill the first x87 return across the second call (`fstp [esp]` / `fmul [esp]`) and inlines float-to-int truncation (`fnstcw`, `or ah, 0x0c`, `fldcw`, `fistp`, `fldcw`) instead of calling `__ftol2`.
 */

#include "je_common.h"

class CAuroraFont {
public:
    float GetLineHeight();
};

class CAuroraFontManager {
public:
    CAuroraFont* GetFont(int nFontIndex);
};

extern CAuroraFontManager* g_pFontManager;
extern float GetReferenceScreenHeight();

class CAuroraTextObject {
public:
    unsigned char m_pad00[0x1c];
    int m_nFontIndex;

    int GetFontPixelHeight();
};

int CAuroraTextObject::GetFontPixelHeight() {
    float fHeight = g_pFontManager->GetFont(m_nFontIndex)->GetLineHeight();
    return (int)(fHeight * GetReferenceScreenHeight());
}

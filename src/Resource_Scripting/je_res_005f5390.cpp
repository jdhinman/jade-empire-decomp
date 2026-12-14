// Function: je_res_005f5390
// Address:  0x005f5390 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:41.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5390
/*
 * Notes:
 * CResHandle::GetResourceBuffer (0x005f5390, 18 B) guards a resource buffer query with a loaded-state check and tail-calls into the inner resource data object.
 * 
 * Subsystem & Role:
 * Part of the Aurora resource manager (`CRes` / `CResHandle` layer, direct twin of 0x005f5370). Returns `0` when the handle is not loaded (`m_bLoaded == 0`), and otherwise forwards the call to `CResDataInner::GetResourceBuffer()` at 0x00660630.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CResHandle` instance.
 * - `this + 0x08` (`m_pInner`): pointer to the underlying `CResDataInner` object.
 * - `this + 0x1c` (`m_bLoaded`): non-zero when the resource payload is loaded.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_bLoaded` at `[ecx + 0x1c]`; if zero, clears `eax` and returns `0`.
 * 2. Otherwise loads `m_pInner` from `[ecx + 0x08]` into `ecx` and tail-jumps to 0x00660630.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` applies sibling tail-call optimization (`mov ecx, [ecx+0x8]; jmp <rel>`), producing an exact 7-instruction, 18-byte twin of 0x005f5370.
 */

class CResDataInner {
public:
    void* GetResourceBuffer();
};

class CResHandle {
public:
    unsigned char m_pad00[0x08];
    CResDataInner* m_pInner;
    unsigned char m_pad0c[0x10];
    int m_bLoaded;

    void* GetResourceBuffer();
};

void* CResHandle::GetResourceBuffer() {
    if (m_bLoaded == 0) {
        return 0;
    }
    return m_pInner->GetResourceBuffer();
}

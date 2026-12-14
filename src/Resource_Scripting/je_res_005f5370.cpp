// Function: je_res_005f5370
// Address:  0x005f5370 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:40.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5370
/*
 * Notes:
 * CResHandle::GetResourceSize (0x005f5370, 18 B) guards a resource handle query with a loaded-state check and tail-calls into the inner resource data object.
 * 
 * Subsystem & Role:
 * Part of the Aurora resource manager (`CRes` / `CResHandle` layer, direct twin of 0x005f5390). Ensures callers safely receive `0` when the handle is not yet loaded (`m_bLoaded == 0`), and otherwise delegates directly to `CResDataInner::GetResourceSize()` at 0x005268a0.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CResHandle` instance.
 * - `this + 0x08` (`m_pInner`): pointer to the underlying `CResDataInner` object.
 * - `this + 0x1c` (`m_bLoaded`): non-zero when the resource payload is loaded and valid.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_bLoaded` at `[ecx + 0x1c]`; if zero, clears `eax` and returns `0`.
 * 2. Otherwise loads `m_pInner` from `[ecx + 0x08]` into `ecx` and tail-jumps to 0x005268a0.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` performs sibling tail-call optimization (`mov ecx, [ecx+0x8]; jmp <rel>`), yielding a 7-instruction, 18-byte leaf wrapper with no stack usage.
 */

class CResDataInner {
public:
    int GetResourceSize();
};

class CResHandle {
public:
    unsigned char m_pad00[0x08];
    CResDataInner* m_pInner;
    unsigned char m_pad0c[0x10];
    int m_bLoaded;

    int GetResourceSize();
};

int CResHandle::GetResourceSize() {
    if (m_bLoaded == 0) {
        return 0;
    }
    return m_pInner->GetResourceSize();
}

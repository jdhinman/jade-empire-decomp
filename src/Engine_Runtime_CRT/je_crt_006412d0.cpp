// Function: je_crt_006412d0
// Address:  0x006412d0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:36:28.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006412d0
/*
 * Notes:
 * Subsystem & Role:
 * Texture dimension accessor (`CFCFontTexture::GetTextureHeight`, adjacent to `FCString.cpp` and `CResTXB` methods `0x0064fa90`/`0x0064faa0`) in `Engine_Runtime_CRT.cpp` that demands the backing `CResTXB` texture resource at offset `+0x08` and returns its height (or `0` if unavailable).
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`), returning `int` in `EAX`:
 * - `this + 0x08` (`m_pTextureRes`): pointer to `CResTXBHandle` resource object.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `ESI`, caches `this` in `ESI`, and loads `m_pTextureRes` (`[esi+0x8]`) into `ECX`.
 * 2. If `m_pTextureRes == NULL`, returns `0`.
 * 3. Calls `CResTXBHandle::Demand()` (`0x006554d0`); if the return value is `< 1`, returns `0`.
 * 4. Reloads `m_pTextureRes` (`[esi+0x8]`) into `ECX`, restores `ESI`, and tail-calls `CResTXBHandle::GetHeight()` (`jmp 0x0064faa0`).
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, `if (m_pTextureRes != 0 && m_pTextureRes->Demand() >= 1) return m_pTextureRes->GetHeight(); return 0;` emits a sibling tail-call `jmp` and matches all 14 instructions (33 bytes) with zero stack delta.
 */

class CResTXBHandle {
public:
    int Demand();
    int GetHeight();
};

class CFCFontTexture {
public:
    unsigned char m_pad00[0x8];
    CResTXBHandle* m_pTextureRes;

    int GetTextureHeight();
};

int CFCFontTexture::GetTextureHeight() {
    if (m_pTextureRes != 0 && m_pTextureRes->Demand() >= 1) {
        return m_pTextureRes->GetHeight();
    }
    return 0;
}

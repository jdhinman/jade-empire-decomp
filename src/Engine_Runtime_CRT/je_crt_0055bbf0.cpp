// Function: je_crt_0055bbf0
// Address:  0x0055bbf0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:03:57.478Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bbf0
/*
 * Notes:
 * CGuiCharacterSheet::ClearPortraitResRef (VA 0x0055bbf0, 43 bytes) is a __thiscall member method on a GUI panel class that clears the active resource reference held by an embedded subobject at offset 0x1600.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the owning GUI panel instance.
 * - `this + 0x1600`: Embedded resource-backed GUI control (`CGuiPortraitSlot`), which stores its current `CResRef` at subobject offset 0x40 and an associated render/resource handle pointer at subobject offset 0x50 (with a child resource object at +0xbc).
 * 
 * Algorithm and Side Effects:
 * 1. Allocates a 16-byte `CResRef` on the stack (`sub esp, 0x10`) and constructs it from the empty string literal `""` via `CResRef::CResRef(const char*)` (VA 0x00656c00).
 * 2. Calls `CGuiPortraitSlot::SetResRef(const CResRef&, int)` (VA 0x00526b70) on `this + 0x1600`, passing the empty `CResRef` by const reference and `bForceReload = 0`.
 * 3. Inside `SetResRef`, if the stored `CResRef` differs from empty, the old resource at `[esi+0x50]+0xbc` is destroyed via its virtual destructor and nulled out, releasing the bound texture or portrait asset without loading a replacement.
 * 
 * Edge Cases and Codegen:
 * - Passing `bForceReload = 0` ensures a no-op if the slot is already cleared.
 * - Modeling `CResRef`'s 16-byte storage as four 32-bit unsigned integers avoids triggering MSVC 7.1 `/GS` stack security cookies on the local 16-byte object, matching the exact 14-instruction frame without SEH or cookie checks.
 */

class CResRef {
public:
    unsigned int m_nResRefData[4];
    CResRef(const char* szResRef);
};

class CGuiPortraitSlot {
public:
    void SetResRef(const CResRef& resRef, int bForceReload);
};

class CGuiCharacterSheet {
public:
    unsigned char m_pad0000[0x1600];
    CGuiPortraitSlot m_portraitSlot;

    void ClearPortraitResRef();
};

void CGuiCharacterSheet::ClearPortraitResRef() {
    CResRef emptyResRef("");
    m_portraitSlot.SetResRef(emptyResRef, 0);
}

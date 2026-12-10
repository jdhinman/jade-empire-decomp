// Function: je_render_005a1830
// Address:  0x005a1830 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:14:18.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1830
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 scene-graph mesh visibility and shadow-casting predicate (`CAurMeshNode::CanCastShadow` in `Aurora_Renderer_D3D9.cpp`). Overrides the secondary-base `CAurMeshShadowInterface::CanCastShadow` virtual method on `CAurMeshNode` to determine whether a mesh node meets all node-flag and 16-bit mesh-property bitfield requirements to cast shadows or render.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: enters in `ecx` (preserved in `edi`) as the `CAurMeshShadowInterface*` subobject at offset `+0x10` inside `CAurMeshNode`; MSVC automatically adjusts `esi = edi - 0x10` to reach the primary `CAurNodeBase` subobject (`ret`).
 * - `CAurNodeBase` (`+0x00`, size `0x10`): vtable `+0x60` `HasNodeFlag(unsigned int)`.
 * - `CAurMeshShadowInterface + 0x34` (`CAurMeshNode + 0x44`, `m_pMeshFlags`, `CAurMeshFlags*`): mesh property struct holding 16-bit `unsigned short` bitfields at `+0x50`:
 *   - bit 5 (`m_bHidden`, byte `+0x50 >> 5 & 1`),
 *   - bit 8 (`m_bDisabled`, byte `+0x51 & 1`),
 *   - bit 14 (`m_bNoShadow`, word `+0x50 >> 14 & 1`).
 * 
 * Algorithm & Side Effects:
 * 1. Requires `HasNodeFlag(0x08000000)` to be true and both `HasNodeFlag(0x10)` and `HasNodeFlag(0x20)` to be false.
 * 2. Returns `0` if `IsHiddenOrDisabled()` (`GetHidden() || GetDisabled()`), `m_pMeshFlags == NULL`, or `GetNoShadow()` holds.
 * 3. Returns `1` otherwise without mutating any state.
 * 
 * Modding & Codegen Notes:
 * Because `CanCastShadow` is declared only on the secondary base `CAurMeshShadowInterface` (`+0x10`), MSVC 7.1 compiles `CAurMeshNode::CanCastShadow` directly with `this` at `+0x10` (emitting `lea esi, [edi-0x10]` for primary-base calls and `[edi+0x34]` vs `[esi+0x44]` for direct vs inlined accesses).
 */

struct CAurMeshFlags {
    unsigned char m_pad00[0x50];
    unsigned short m_bFlag0 : 1;
    unsigned short m_bFlag1 : 1;
    unsigned short m_bFlag2 : 1;
    unsigned short m_bFlag3 : 1;
    unsigned short m_bFlag4 : 1;
    unsigned short m_bHidden : 1;
    unsigned short m_bFlag6 : 1;
    unsigned short m_bFlag7 : 1;
    unsigned short m_bDisabled : 1;
    unsigned short m_bFlag9 : 1;
    unsigned short m_bFlag10 : 1;
    unsigned short m_bFlag11 : 1;
    unsigned short m_bFlag12 : 1;
    unsigned short m_bFlag13 : 1;
    unsigned short m_bNoShadow : 1;
    unsigned short m_bFlag15 : 1;
};

class CAurNodeBase {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual bool HasNodeFlag(unsigned int nFlag);

    int m_nBaseField04;
    int m_nBaseField08;
    int m_nBaseField0C;
};

class CAurMeshShadowInterface {
public:
    virtual int CanCastShadow() = 0;

    unsigned char m_pad04[0x30];
    CAurMeshFlags* m_pMeshFlags;
};

class CAurMeshNode : public CAurNodeBase, public CAurMeshShadowInterface {
public:
    virtual int CanCastShadow();
    __forceinline bool GetHidden() const { if (m_pMeshFlags) return m_pMeshFlags->m_bHidden; return false; }
    __forceinline bool GetDisabled() const { if (m_pMeshFlags) return m_pMeshFlags->m_bDisabled; return false; }
    __forceinline bool IsHiddenOrDisabled() const { return GetHidden() || GetDisabled(); }
    __forceinline bool GetNoShadow() const { return m_pMeshFlags != 0 && (bool)m_pMeshFlags->m_bNoShadow; }
};

int CAurMeshNode::CanCastShadow() {
    if (!HasNodeFlag(0x8000000)
        || HasNodeFlag(0x10)
        || HasNodeFlag(0x20)
        || IsHiddenOrDisabled()
        || m_pMeshFlags == 0
        || GetNoShadow()) {
        return 0;
    }
    return 1;
}

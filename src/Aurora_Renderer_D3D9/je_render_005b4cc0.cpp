// Function: je_render_005b4cc0
// Address:  0x005b4cc0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:55:34.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4cc0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 scene-graph node property system (`CAurVisualNode::SetAlpha` in `Aurora_Renderer_D3D9.cpp`). Updates a visual node's opacity/scalar parameter at `+0x27c`, propagating the old and new values to all attached child nodes before storing the updated value and optionally marking property `5` dirty.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CAurVisualNode*` in `ecx` (preserved in `esi`).
 * - `fNewAlpha` (`float`, `[esp+0x4]`): new scalar value to apply.
 * - `bNotify` (`bool`, `[esp+0x8]`): when true, triggers `NotifyPropertyDirty(5, 0)` via vtable `+0x230` (`ret 0x8`).
 * - `+0x17c` (`m_pChildren`, `CAurChildNode**`): array of child pointers notified via `OnParentAlphaChanged(fNewAlpha, m_fAlpha)` (`0x6002a0`).
 * - `+0x180` (`m_nChildCount`, `int`): number of active entries in `m_pChildren`.
 * - `+0x27c` (`m_fAlpha`, `float`): current node opacity/scalar parameter.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `fNewAlpha != m_fAlpha` via `fucompp; test ah, 0x44; jnp` and exits early if equal.
 * 2. Iterates `i = 0 .. m_nChildCount - 1`, calling `m_pChildren[i]->OnParentAlphaChanged(fNewAlpha, m_fAlpha)` while `m_fAlpha` still holds the previous value.
 * 3. Stores `m_fAlpha = fNewAlpha`.
 * 4. If `bNotify != 0`, invokes virtual `NotifyPropertyDirty(5, 0)` (vtable `+0x230`).
 * 
 * Modding & Codegen Notes:
 * Modders animating fade-in/fade-out opacity on Aurora scene nodes trigger this setter. MSVC 7.1 caches `fNewAlpha` in `ebx` only when entering the child loop (`m_nChildCount > 0`) and copies `fNewAlpha` bitwise via `edx` into `[esi+0x27c]`.
 */

class CAurChildNode {
public:
    void OnParentAlphaChanged(float fNewAlpha, float fOldAlpha);
};

class CAurVisualNode {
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
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void SlotDC();
    virtual void SlotE0();
    virtual void SlotE4();
    virtual void SlotE8();
    virtual void SlotEC();
    virtual void SlotF0();
    virtual void SlotF4();
    virtual void SlotF8();
    virtual void SlotFC();
    virtual void Slot100();
    virtual void Slot104();
    virtual void Slot108();
    virtual void Slot10C();
    virtual void Slot110();
    virtual void Slot114();
    virtual void Slot118();
    virtual void Slot11C();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12C();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13C();
    virtual void Slot140();
    virtual void Slot144();
    virtual void Slot148();
    virtual void Slot14C();
    virtual void Slot150();
    virtual void Slot154();
    virtual void Slot158();
    virtual void Slot15C();
    virtual void Slot160();
    virtual void Slot164();
    virtual void Slot168();
    virtual void Slot16C();
    virtual void Slot170();
    virtual void Slot174();
    virtual void Slot178();
    virtual void Slot17C();
    virtual void Slot180();
    virtual void Slot184();
    virtual void Slot188();
    virtual void Slot18C();
    virtual void Slot190();
    virtual void Slot194();
    virtual void Slot198();
    virtual void Slot19C();
    virtual void Slot1A0();
    virtual void Slot1A4();
    virtual void Slot1A8();
    virtual void Slot1AC();
    virtual void Slot1B0();
    virtual void Slot1B4();
    virtual void Slot1B8();
    virtual void Slot1BC();
    virtual void Slot1C0();
    virtual void Slot1C4();
    virtual void Slot1C8();
    virtual void Slot1CC();
    virtual void Slot1D0();
    virtual void Slot1D4();
    virtual void Slot1D8();
    virtual void Slot1DC();
    virtual void Slot1E0();
    virtual void Slot1E4();
    virtual void Slot1E8();
    virtual void Slot1EC();
    virtual void Slot1F0();
    virtual void Slot1F4();
    virtual void Slot1F8();
    virtual void Slot1FC();
    virtual void Slot200();
    virtual void Slot204();
    virtual void Slot208();
    virtual void Slot20C();
    virtual void Slot210();
    virtual void Slot214();
    virtual void Slot218();
    virtual void Slot21C();
    virtual void Slot220();
    virtual void Slot224();
    virtual void Slot228();
    virtual void Slot22C();
    virtual void NotifyPropertyDirty(int nPropertyId, int nFlags);

    unsigned char m_pad04[0x178];
    CAurChildNode** m_pChildren;
    int m_nChildCount;
    unsigned char m_pad184[0xF8];
    float m_fAlpha;

    void SetAlpha(float fNewAlpha, bool bNotify);
};

void CAurVisualNode::SetAlpha(float fNewAlpha, bool bNotify) {
    if (fNewAlpha != m_fAlpha) {
        for (int i = 0; i < m_nChildCount; ++i) {
            m_pChildren[i]->OnParentAlphaChanged(fNewAlpha, m_fAlpha);
        }
        m_fAlpha = fNewAlpha;
        if (bNotify) {
            NotifyPropertyDirty(5, 0);
        }
    }
}

// Function: je_crt_004d8a20
// Address:  0x004d8a20 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:58.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8a20
/*
 * Notes:
 * Dirty-flag propagation method in `Engine_Runtime_CRT.cpp` (`CExoDirtyTrackable::MarkDirty`) that sets bit 0 of the object's state flags at offset +0x4 and notifies its parent container (retrieved via virtual vtable slot 31 / +0x7c) if one exists.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, takes no stack arguments, returns `void`.
 * 
 * Algorithm and side effects:
 * 1. Saves ESI on the stack and caches `this` from ECX in ESI.
 * 2. Sets bit 0 of `this->m_nStateFlags` at `[esi+0x4]` (`or dword ptr [esi+0x4], 1`).
 * 3. Calls virtual `GetParentContainer()` at vtable offset +0x7c (slot 31) and tests the returned pointer in EAX against null.
 * 4. When non-null, invokes `GetParentContainer()` a second time, moves the returned `CExoParentContainer*` into ECX, restores ESI, and tail-calls `CExoParentContainer::OnChildDirty()` (`jmp`).
 * 5. When null, restores ESI and returns.
 * 
 * Edge cases and codegen notes:
 * - Because the source calls `GetParentContainer()` twice (`if (GetParentContainer() != 0) GetParentContainer()->OnChildDirty();`), MSVC 7.1 `/O2` reloads the vtable pointer and dispatches slot 31 twice, then performs a clean tail-call `jmp` to `OnChildDirty()`.
 * - Exact 33-byte, 15-instruction match (`stack_delta=0`).
 */

class CExoParentContainer {
public:
    void OnChildDirty();
};

class CExoDirtyTrackable {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual CExoParentContainer* GetParentContainer();

    unsigned int m_nStateFlags;

    void MarkDirty();
};

void CExoDirtyTrackable::MarkDirty() {
    unsigned int* pFlags = &m_nStateFlags;
    *pFlags |= 1;
    if (GetParentContainer() != 0) {
        GetParentContainer()->OnChildDirty();
    }
}

// Function: je_crt_0051eb60
// Address:  0x0051eb60 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:16:00.741Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051eb60
/*
 * Notes:
 * Composite state propagation method `CEngineCompositeNode::PropagateStateToSubComponents(void* pContext)` in the engine runtime subsystem (`Engine_Runtime_CRT.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to a polymorphic composite object (`__thiscall`, 1 stack argument cleaned via `ret 0x4`).
 *   - Offset `+0x00`: primary vtable pointer; virtual slot 12 (`+0x30`) is invoked first on `this`.
 *   - Offset `+0x98`: embedded polymorphic `CEngineSubComponent m_primarySubComponent` (with its own vtable pointer at `+0x98`); virtual slot 3 (`+0x0C`) is invoked on `&m_primarySubComponent`.
 *   - Offset `+0x15C`: embedded polymorphic `CEngineSubComponent m_secondarySubComponent` (with its own vtable pointer at `+0x15C`); virtual slot 3 (`+0x0C`) is invoked on `&m_secondarySubComponent`.
 * - `pContext` (`[esp+0x4]` on entry, preserved in `EDI`): opaque pointer/value forwarded identically to all three virtual dispatches.
 * 
 * Algorithm and side effects:
 * 1. Calls `this->OnStateChanged(pContext)` via virtual slot `+0x30`.
 * 2. Calls `m_primarySubComponent.PropagateState(pContext)` via virtual slot `+0x0C` with `ECX = &this->m_primarySubComponent`.
 * 3. Calls `m_secondarySubComponent.PropagateState(pContext)` via virtual slot `+0x0C` with `ECX = &this->m_secondarySubComponent`.
 * 
 * Compiler codegen notes:
 * Compiled with MSVC .NET 2003 (`/O2 /Oy`), `this` is cached in `ESI` and `pContext` in `EDI`. Dispatching through pointers to the embedded subcomponents prevents devirtualization and yields the exact `mov reg, [esi+off]; lea ecx, [esi+off]; push edi; call DWORD PTR [reg+0xc]` sequences.
 */

class CEngineSubComponent {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void PropagateState(void* pContext);
};

class CEngineCompositeNode {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void OnStateChanged(void* pContext);

    unsigned char m_pad04[0x94];
    CEngineSubComponent m_primarySubComponent;
    unsigned char m_pad9C[0xC0];
    CEngineSubComponent m_secondarySubComponent;

    void PropagateStateToSubComponents(void* pContext);
};

void CEngineCompositeNode::PropagateStateToSubComponents(void* pContext) {
    OnStateChanged(pContext);
    CEngineSubComponent* pPrimary = &m_primarySubComponent;
    pPrimary->PropagateState(pContext);
    CEngineSubComponent* pSecondary = &m_secondarySubComponent;
    pSecondary->PropagateState(pContext);
}

// Function: je_render_0064a130
// Address:  0x0064a130 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:36:25.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a130
/*
 * Notes:
 * Subsystem & Role:
 * Virtual indexed accessor (`CAurRenderSlotManager::GetEntryMetric`, vtable entry `0x0070ef0c`) in `Aurora_Renderer_D3D9.cpp` that looks up entry `nIndex` in the pointer table at `+0x24`, checks its sub-interface pointer at `+0x20`, and dispatches virtual slot 134 (`+0x218`) if non-null.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, `int nIndex` at `[esp+0x4]`, callee-cleaned via `ret 0x4`), returning an integer in `EAX` (`0` if the sub-interface is `NULL`):
 * - `this + 0x24` (`m_ppEntries`): pointer to array of `SAurRenderEntry*`.
 * - `SAurRenderEntry + 0x20` (`m_pSubInterface`): pointer to polymorphic `CAurRenderSubInterface`.
 * - `CAurRenderSubInterface` vtable `+0x218` (slot 134): `GetRenderStateMetric()`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_ppEntries` (`[ecx+0x24]`) and `nIndex` (`[esp+0x4]`), indexes `edx = m_ppEntries[nIndex]`, and loads `ecx = edx->m_pSubInterface` (`[edx+0x20]`).
 * 2. If `pSub == NULL`, clears `EAX` (`xor eax, eax`) and returns `0` (`ret 0x4`).
 * 3. Otherwise loads the vtable pointer `[ecx]`, dispatches `call DWORD PTR [eax+0x218]`, and returns its result (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, indexing `m_ppEntries[nIndex]->m_pSubInterface` and conditionally calling virtual slot 134 (`+0x218`) emits this exact 11-instruction, 33-byte frameless function with zero stack delta.
 */

class CAurRenderSubInterface {
public:
    virtual void Slot000() = 0;
    virtual void Slot001() = 0;
    virtual void Slot002() = 0;
    virtual void Slot003() = 0;
    virtual void Slot004() = 0;
    virtual void Slot005() = 0;
    virtual void Slot006() = 0;
    virtual void Slot007() = 0;
    virtual void Slot008() = 0;
    virtual void Slot009() = 0;
    virtual void Slot010() = 0;
    virtual void Slot011() = 0;
    virtual void Slot012() = 0;
    virtual void Slot013() = 0;
    virtual void Slot014() = 0;
    virtual void Slot015() = 0;
    virtual void Slot016() = 0;
    virtual void Slot017() = 0;
    virtual void Slot018() = 0;
    virtual void Slot019() = 0;
    virtual void Slot020() = 0;
    virtual void Slot021() = 0;
    virtual void Slot022() = 0;
    virtual void Slot023() = 0;
    virtual void Slot024() = 0;
    virtual void Slot025() = 0;
    virtual void Slot026() = 0;
    virtual void Slot027() = 0;
    virtual void Slot028() = 0;
    virtual void Slot029() = 0;
    virtual void Slot030() = 0;
    virtual void Slot031() = 0;
    virtual void Slot032() = 0;
    virtual void Slot033() = 0;
    virtual void Slot034() = 0;
    virtual void Slot035() = 0;
    virtual void Slot036() = 0;
    virtual void Slot037() = 0;
    virtual void Slot038() = 0;
    virtual void Slot039() = 0;
    virtual void Slot040() = 0;
    virtual void Slot041() = 0;
    virtual void Slot042() = 0;
    virtual void Slot043() = 0;
    virtual void Slot044() = 0;
    virtual void Slot045() = 0;
    virtual void Slot046() = 0;
    virtual void Slot047() = 0;
    virtual void Slot048() = 0;
    virtual void Slot049() = 0;
    virtual void Slot050() = 0;
    virtual void Slot051() = 0;
    virtual void Slot052() = 0;
    virtual void Slot053() = 0;
    virtual void Slot054() = 0;
    virtual void Slot055() = 0;
    virtual void Slot056() = 0;
    virtual void Slot057() = 0;
    virtual void Slot058() = 0;
    virtual void Slot059() = 0;
    virtual void Slot060() = 0;
    virtual void Slot061() = 0;
    virtual void Slot062() = 0;
    virtual void Slot063() = 0;
    virtual void Slot064() = 0;
    virtual void Slot065() = 0;
    virtual void Slot066() = 0;
    virtual void Slot067() = 0;
    virtual void Slot068() = 0;
    virtual void Slot069() = 0;
    virtual void Slot070() = 0;
    virtual void Slot071() = 0;
    virtual void Slot072() = 0;
    virtual void Slot073() = 0;
    virtual void Slot074() = 0;
    virtual void Slot075() = 0;
    virtual void Slot076() = 0;
    virtual void Slot077() = 0;
    virtual void Slot078() = 0;
    virtual void Slot079() = 0;
    virtual void Slot080() = 0;
    virtual void Slot081() = 0;
    virtual void Slot082() = 0;
    virtual void Slot083() = 0;
    virtual void Slot084() = 0;
    virtual void Slot085() = 0;
    virtual void Slot086() = 0;
    virtual void Slot087() = 0;
    virtual void Slot088() = 0;
    virtual void Slot089() = 0;
    virtual void Slot090() = 0;
    virtual void Slot091() = 0;
    virtual void Slot092() = 0;
    virtual void Slot093() = 0;
    virtual void Slot094() = 0;
    virtual void Slot095() = 0;
    virtual void Slot096() = 0;
    virtual void Slot097() = 0;
    virtual void Slot098() = 0;
    virtual void Slot099() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void Slot103() = 0;
    virtual void Slot104() = 0;
    virtual void Slot105() = 0;
    virtual void Slot106() = 0;
    virtual void Slot107() = 0;
    virtual void Slot108() = 0;
    virtual void Slot109() = 0;
    virtual void Slot110() = 0;
    virtual void Slot111() = 0;
    virtual void Slot112() = 0;
    virtual void Slot113() = 0;
    virtual void Slot114() = 0;
    virtual void Slot115() = 0;
    virtual void Slot116() = 0;
    virtual void Slot117() = 0;
    virtual void Slot118() = 0;
    virtual void Slot119() = 0;
    virtual void Slot120() = 0;
    virtual void Slot121() = 0;
    virtual void Slot122() = 0;
    virtual void Slot123() = 0;
    virtual void Slot124() = 0;
    virtual void Slot125() = 0;
    virtual void Slot126() = 0;
    virtual void Slot127() = 0;
    virtual void Slot128() = 0;
    virtual void Slot129() = 0;
    virtual void Slot130() = 0;
    virtual void Slot131() = 0;
    virtual void Slot132() = 0;
    virtual void Slot133() = 0;
    virtual int GetRenderStateMetric() = 0;
};

struct SAurRenderEntry {
    unsigned char m_pad00[0x20];
    CAurRenderSubInterface* m_pSubInterface;
};

class CAurRenderSlotManager {
public:
    unsigned char m_pad00[0x24];
    SAurRenderEntry** m_ppEntries;

    int GetEntryMetric(int nIndex);
};

int CAurRenderSlotManager::GetEntryMetric(int nIndex) {
    CAurRenderSubInterface* pSub = m_ppEntries[nIndex]->m_pSubInterface;
    if (pSub != 0) {
        return pSub->GetRenderStateMetric();
    }
    return 0;
}

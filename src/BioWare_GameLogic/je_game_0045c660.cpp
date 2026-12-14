// Function: je_game_0045c660
// Address:  0x0045c660 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:41:48.123Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c660
/*
 * Notes:
 * Subsystem & Role:
 * CGameObjectProxy::ActivateTarget() is a virtual forwarding method on the same Jade Empire game-logic proxy class as CGameObjectProxy::GetObjectCategory (BioWare_GameLogic.cpp, sharing the vtable cluster whose entries delegate queries and commands through an inner delegate object). It resolves the currently active target object from the delegate and dispatches a zero-argument virtual activation/update call on that target.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 0 stack arguments, plain ret, void return).
 * - CGameObjectProxy layout: holds a nullable pointer CGameObjectDelegate* m_pDelegate at byte offset 0x90.
 * - CGameObjectDelegate vtable: slot 10 (byte offset 0x28) is GetActiveTarget(), returning a nullable CGameObjectTarget* in EAX.
 * - CGameObjectTarget vtable: slot 90 (byte offset 0x168) is OnActivateTarget(), a zero-argument __thiscall virtual method.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether this->m_pDelegate (at [this+0x90]) is non-null; if null, returns immediately.
 * 2. Reloads m_pDelegate into ECX and invokes virtual slot +0x28 (GetActiveTarget()).
 * 3. If the returned target pointer in EAX is non-null, tail-calls virtual slot +0x168 (OnActivateTarget()) on that target; otherwise returns without action.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) checks [ecx+0x90] directly in memory, reloads it into ECX for the first virtual call, and converts the trailing void virtual call on the non-null target into a sibling tail jump (mov edx, [eax]; mov ecx, eax; jmp dword ptr [edx+0x168]), sharing a single ret instruction for both null early-exit branches.
 */

class CGameObjectTarget {
public:
    virtual void VSlot00() = 0; virtual void VSlot01() = 0; virtual void VSlot02() = 0; virtual void VSlot03() = 0;
    virtual void VSlot04() = 0; virtual void VSlot05() = 0; virtual void VSlot06() = 0; virtual void VSlot07() = 0;
    virtual void VSlot08() = 0; virtual void VSlot09() = 0; virtual void VSlot10() = 0; virtual void VSlot11() = 0;
    virtual void VSlot12() = 0; virtual void VSlot13() = 0; virtual void VSlot14() = 0; virtual void VSlot15() = 0;
    virtual void VSlot16() = 0; virtual void VSlot17() = 0; virtual void VSlot18() = 0; virtual void VSlot19() = 0;
    virtual void VSlot20() = 0; virtual void VSlot21() = 0; virtual void VSlot22() = 0; virtual void VSlot23() = 0;
    virtual void VSlot24() = 0; virtual void VSlot25() = 0; virtual void VSlot26() = 0; virtual void VSlot27() = 0;
    virtual void VSlot28() = 0; virtual void VSlot29() = 0; virtual void VSlot30() = 0; virtual void VSlot31() = 0;
    virtual void VSlot32() = 0; virtual void VSlot33() = 0; virtual void VSlot34() = 0; virtual void VSlot35() = 0;
    virtual void VSlot36() = 0; virtual void VSlot37() = 0; virtual void VSlot38() = 0; virtual void VSlot39() = 0;
    virtual void VSlot40() = 0; virtual void VSlot41() = 0; virtual void VSlot42() = 0; virtual void VSlot43() = 0;
    virtual void VSlot44() = 0; virtual void VSlot45() = 0; virtual void VSlot46() = 0; virtual void VSlot47() = 0;
    virtual void VSlot48() = 0; virtual void VSlot49() = 0; virtual void VSlot50() = 0; virtual void VSlot51() = 0;
    virtual void VSlot52() = 0; virtual void VSlot53() = 0; virtual void VSlot54() = 0; virtual void VSlot55() = 0;
    virtual void VSlot56() = 0; virtual void VSlot57() = 0; virtual void VSlot58() = 0; virtual void VSlot59() = 0;
    virtual void VSlot60() = 0; virtual void VSlot61() = 0; virtual void VSlot62() = 0; virtual void VSlot63() = 0;
    virtual void VSlot64() = 0; virtual void VSlot65() = 0; virtual void VSlot66() = 0; virtual void VSlot67() = 0;
    virtual void VSlot68() = 0; virtual void VSlot69() = 0; virtual void VSlot70() = 0; virtual void VSlot71() = 0;
    virtual void VSlot72() = 0; virtual void VSlot73() = 0; virtual void VSlot74() = 0; virtual void VSlot75() = 0;
    virtual void VSlot76() = 0; virtual void VSlot77() = 0; virtual void VSlot78() = 0; virtual void VSlot79() = 0;
    virtual void VSlot80() = 0; virtual void VSlot81() = 0; virtual void VSlot82() = 0; virtual void VSlot83() = 0;
    virtual void VSlot84() = 0; virtual void VSlot85() = 0; virtual void VSlot86() = 0; virtual void VSlot87() = 0;
    virtual void VSlot88() = 0; virtual void VSlot89() = 0;
    virtual void OnActivateTarget() = 0;
};

class CGameObjectDelegate {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual void VSlot07() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot09() = 0;
    virtual CGameObjectTarget* GetActiveTarget() = 0;
};

class CGameObjectProxy {
public:
    void ActivateTarget();

    unsigned char m_pad00[0x90];
    CGameObjectDelegate* m_pDelegate;
};

void CGameObjectProxy::ActivateTarget() {
    if (m_pDelegate != 0) {
        CGameObjectTarget* pTarget = m_pDelegate->GetActiveTarget();
        if (pTarget != 0) {
            pTarget->OnActivateTarget();
        }
    }
}

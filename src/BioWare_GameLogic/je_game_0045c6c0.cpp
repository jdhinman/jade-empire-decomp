// Function: je_game_0045c6c0
// Address:  0x0045c6c0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:41:18.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c6c0
/*
 * Notes:
 * Subsystem & Role:
 * CGameObjectProxy::GetObjectCategory() is a virtual accessor on a Jade Empire game-logic proxy/wrapper class (part of the vtable cluster in BioWare_GameLogic.cpp whose sibling methods forward spatial queries and actions through an inner delegate object). It reports an integer category/mode code depending on whether the proxy currently resolves to an active delegated target.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this in ECX, 0 stack arguments, plain ret, 32-bit int return in EAX).
 * - CGameObjectProxy layout: holds a pointer to CGameObjectDelegate* m_pDelegate at byte offset 0x90.
 * - CGameObjectDelegate vtable: slot 10 (byte offset 0x28) is GetActiveTarget(), taking no stack arguments and returning a nullable pointer to the underlying active target object.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether this->m_pDelegate (at [this+0x90]) is non-null.
 * 2. If non-null, reloads m_pDelegate into ECX and invokes virtual slot +0x28 (GetActiveTarget()).
 * 3. If the returned pointer is non-null, returns 4; otherwise falls through and returns 1.
 * Pure read-only query (aside from any side effects inside GetActiveTarget()); modifies no members of CGameObjectProxy.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) performs the initial null test directly against memory (cmp dword ptr [ecx+0x90], 0), reloads [ecx+0x90] into ECX on the non-null path, and folds the post-call branch by speculatively loading mov eax, 4 before jne to the shared ret, falling through to mov eax, 1 on either null path.
 */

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
    virtual void* GetActiveTarget() = 0;
};

class CGameObjectProxy {
public:
    int GetObjectCategory();

    unsigned char m_pad00[0x90];
    CGameObjectDelegate* m_pDelegate;
};

int CGameObjectProxy::GetObjectCategory() {
    if (m_pDelegate != 0) {
        if (m_pDelegate->GetActiveTarget() != 0) {
            return 4;
        }
    }
    return 1;
}

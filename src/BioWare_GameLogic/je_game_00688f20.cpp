// Function: je_game_00688f20
// Address:  0x00688f20 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:40:39.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688f20
/*
 * Notes:
 * Role & Subsystem:
 * State setter with delegated virtual notification (CGameActor::SetCurrentValue) in the BioWare Aurora game logic subsystem (BioWare_GameLogic.cpp). Stores an updated integer value into the actor's field at offset +0x19c and, if the actor owns a valid sub-object at offset +0x188, notifies it via virtual slot 82 (vtable offset +0x148).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGameActor instance.
 *   - Offset +0x188 (m_pSubObject): Pointer to a polymorphic CGameSubObject (may be NULL).
 *   - Offset +0x19c (m_nCurrentValue): 32-bit integer state value updated unconditionally.
 * - nValue ([esp+0x4]): New 32-bit integer value to store and forward.
 * - CGameSubObject vtable slot 82 (offset +0x148): Virtual notification callback OnValueUpdated(int nValue, int bNotify).
 * 
 * Algorithm & Side Effects:
 * Unconditionally writes nValue to this->m_nCurrentValue (+0x19c). Loads this->m_pSubObject (+0x188); if non-null, invokes m_pSubObject->OnValueUpdated(nValue, 1) through vtable offset +0x148. If m_pSubObject is NULL, returns without dispatching.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) loads nValue into EAX, stores it at [ecx+0x19c], overwrites ECX with [ecx+0x188], checks NULL via test ecx,ecx / je ret_epilogue, then pushes 1 and EAX and invokes call DWORD PTR [edx+0x148] with zero callee-saved register spills, finishing with ret 0x4.
 */

class CGameSubObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81();
    virtual void OnValueUpdated(int nValue, int bNotify);
};

class CGameActor {
public:
    unsigned char m_pad00[0x188];
    CGameSubObject* m_pSubObject;
    unsigned char m_pad18C[0x10];
    int m_nCurrentValue;

    void SetCurrentValue(int nValue);
};

void CGameActor::SetCurrentValue(int nValue) {
    m_nCurrentValue = nValue;
    if (m_pSubObject != 0) {
        m_pSubObject->OnValueUpdated(nValue, 1);
    }
}

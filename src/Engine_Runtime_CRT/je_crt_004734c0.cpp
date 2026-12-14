// Function: je_crt_004734c0
// Address:  0x004734c0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:53.326Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004734c0
/*
 * Notes:
 * Subsystem & Role:
 * Actor component delegation predicate CActorComponent::CanAct. Checks whether the attached target actor at offset +0x50 is non-null and active (m_bActive != 0 at +0x1C), and if so tail-calls its virtual CanAct() method at vtable offset +0xC4 (slot 49); otherwise returns false.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CActorComponent* with CActorTarget* m_pTarget at +0x50.
 * - CActorTarget::m_bActive (+0x1C): int non-zero when target is active.
 * - CActorTarget vtable +0xC4 (slot 49): virtual bool CanAct().
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pTarget into EDX and pre-zeroes AL (false).
 * 2. If m_pTarget == NULL or m_pTarget->m_bActive == 0, returns false immediately.
 * 3. Otherwise sets ECX = m_pTarget and tail-jumps directly to vtable slot 49 (jmp DWORD PTR [eax+0xC4]).
 * 
 * Compiler Codegen Notes:
 * Initializing local bool bResult = false before the compound check produces the exact hoisted xor al, al and indirect virtual tail-jump across all 10 instructions.
 */

class CActorTarget {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48();
    virtual bool CanAct();

    unsigned char m_pad04[0x18];
    int m_bActive;
};

class CActorComponent {
public:
    unsigned char m_pad00[0x50];
    CActorTarget* m_pTarget;

    bool CanAct();
};

bool CActorComponent::CanAct() {
    bool bResult = false;
    if (m_pTarget != 0 && m_pTarget->m_bActive != 0) {
        bResult = m_pTarget->CanAct();
    }
    return bResult;
}

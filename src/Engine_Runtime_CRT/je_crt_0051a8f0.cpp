// Function: je_crt_0051a8f0
// Address:  0x0051a8f0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:47.113Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a8f0
/*
 * Notes:
 * CGuiControlProxy::ForwardNotify (0x0051a8f0, 17 B) checks whether the child control pointer at offset +0x28 is non-null and, if present, tail-calls its virtual slot 15 (vtable offset +0x3c) with the same integer parameter.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiControlProxy instance storing IGuiSubControl* m_pSubControl at offset +0x28.
 * - nValue (int, [esp+0x04]): single 32-bit parameter forwarded to m_pSubControl->OnNotify (vtable +0x3c).
 * 
 * Behavior & Invariants:
 * 1. Tests this->m_pSubControl (+0x28) against null.
 * 2. If non-null, replaces ecx with m_pSubControl, loads its vftable, and tail-jumps to [eax+0x3c] (which cleans the 4-byte stack argument).
 * 3. If null, returns immediately via ret 0x4 with no side effects.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 emits a 6-instruction conditional virtual tail-call (cmp dword ptr [ecx+0x28],0; je; mov ecx,[ecx+0x28]; mov eax,[ecx]; jmp [eax+0x3c]; ret 4) in 17 bytes.
 */

struct IGuiSubControl {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual void OnNotify(int nValue);
};

struct CGuiControlProxy {
    unsigned char m_pad00[0x28];
    IGuiSubControl* m_pSubControl;

    void ForwardNotify(int nValue);
};

void CGuiControlProxy::ForwardNotify(int nValue) {
    if (m_pSubControl != 0) {
        m_pSubControl->OnNotify(nValue);
    }
}

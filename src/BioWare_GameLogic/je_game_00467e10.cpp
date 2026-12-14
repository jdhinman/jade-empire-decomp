// Function: je_game_00467e10
// Address:  0x00467e10 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:03:41.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467e10
/*
 * Notes:
 * CActionProxy::NotifyOwnerTransform (0x00467e10, 15 B) in BioWare_GameLogic.cpp invokes virtual slot 15 (vtable offset +0x3c) on the owner pointer at +0x34, passing the address of the embedded member at +0x04.
 * 
 * Parameters & Layout:
 * - this (ecx): CActionProxy instance with STransformData m_Transform (+0x04) and IActionOwner* m_pOwner (+0x34).
 * - No stack parameters; returns int in eax from the virtual call.
 * 
 * Behavior & Invariants:
 * 1. Loads m_pOwner from [this+0x34] and reads its vftable pointer.
 * 2. Computes &this->m_Transform (this + 0x04) and pushes it as the single argument to m_pOwner->OnTransformNotify (vtable +0x3c).
 * 3. Assumes m_pOwner is non-null; returns the virtual method's return value directly.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 7-instruction __thiscall leaf dispatcher (mov eax,ecx; mov ecx,[eax+0x34]; mov edx,[ecx]; add eax,4; push eax; call [edx+0x3c]; ret) in 15 bytes.
 */

struct STransformData {
    int m_nData;
};

struct IActionOwner {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual int OnTransformNotify(STransformData* pData);
};

struct CActionProxy {
    unsigned char m_pad00[0x04];
    STransformData m_Transform;
    unsigned char m_pad08[0x34 - 0x08];
    IActionOwner* m_pOwner;

    int NotifyOwnerTransform();
};

int CActionProxy::NotifyOwnerTransform() {
    return m_pOwner->OnTransformNotify(&m_Transform);
}

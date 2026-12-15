// Function: je_crt_0042ff60
// Address:  0x0042ff60 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:22:37.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042ff60
/*
 * Notes:
 * CGameObject::GetBonePosition resolves a named bone on a game object's skeleton to its bone index and queries the object's virtual bone-position accessor, writing the resulting 3D position into an output Vector3 buffer in Engine_Runtime_CRT.cpp.
 * 
 * Calling convention and layout: __thiscall member function taking `this` (CGameObject*) in ECX and two 4-byte stack arguments (`const char* szBoneName` at [esp+0x4], `Vector3* pOutPosition` at [esp+0x8], cleaned via `ret 0x8`). CGameObject has a vtable pointer at +0x00 (with virtual `Vector3 GetBonePositionByIndex(int)` at slot 31 / offset +0x7C) and a `CModelInstance* m_pModelInstance` pointer at +0x4C. `CModelInstance` holds a `CSkeleton* m_pSkeleton` pointer at offset +0x48.
 * 
 * Algorithm and invariants: Evaluates `pSkeleton = m_pModelInstance ? m_pModelInstance->m_pSkeleton : NULL`. Calls `pSkeleton->FindBoneIndex(szBoneName)` (0x5AB0D0, which handles a NULL `this` gracefully or returns an invalid index), passes the returned bone index directly to `this->GetBonePositionByIndex(nBoneIndex)` via vtable+0x7C, and copies the returned 12-byte `Vector3` into `*pOutPosition`. Callers must supply a non-NULL `pOutPosition`.
 * 
 * Codegen details: Under MSVC 7.1 /O2, a 12-byte stack temporary (`sub esp, 0xC`) holds the hidden by-value `Vector3` return buffer passed to the virtual call at `[edi+0x7C]`. Nesting `FindBoneIndex` directly as the argument to `GetBonePositionByIndex` causes MSVC to hoist `this`'s vtable pointer into EDI before `call 0x5AB0D0`. The returned `Vector3` pointer in EAX is then copied as three 32-bit dwords into `*pOutPosition`.
 */

#include "je_common.h"

class CSkeleton {
public:
    int FindBoneIndex(const char* szBoneName);
};

struct CModelInstance {
    unsigned char m_pad00[0x48];
    CSkeleton* m_pSkeleton;
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual Vector3 GetBonePositionByIndex(int nBoneIndex);

    unsigned char m_pad04[0x48];
    CModelInstance* m_pModelInstance;

    void GetBonePosition(const char* szBoneName, Vector3* pOutPosition);
};

void CGameObject::GetBonePosition(const char* szBoneName, Vector3* pOutPosition) {
    CSkeleton* pSkeleton = (m_pModelInstance != 0) ? m_pModelInstance->m_pSkeleton : 0;
    *pOutPosition = GetBonePositionByIndex(pSkeleton->FindBoneIndex(szBoneName));
}

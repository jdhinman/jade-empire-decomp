// Function: je_render_0063a0e0
// Address:  0x0063a0e0 (214 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:22:40.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063a0e0
/*
 * Notes:
 * Model attachment update callback (`OnModelAttachmentEvent`) that scans a model's parts for an active attachment, rebinds the model's intrusive target reference slot to that attachment's target, and notifies the model or unregisters its scene handle if no attachment remains.
 * 
 * Subsystem & Key Offsets:
 * - Part of the Aurora D3D9 scene model attachment subsystem (`Aurora_Renderer_D3D9.cpp`), `__cdecl void OnModelAttachmentEvent(void* pUnused1, void* pUnused2, CModelObject* pObj)`.
 * - `CModelObject` fields: `+0x2c` `CModelPart** m_ppParts`, `+0x30` `int m_nNumParts`, `+0x38` `CSceneManager* m_pSceneMgr`, `+0x22c` `CRefSlot m_refSlot` (holding `CRefTarget* m_pTarget`), `+0x234` `uint32_t m_nHandle`; virtual `OnTargetUpdated()` at vtable `+0xc8` (slot 50).
 * - `CModelPart` exposes virtual `GetAttachment()` at vtable `+0x60` (slot 24), returning `CAttachmentInfo*` with `CRefTarget* m_pTarget` at `+0x44`.
 * - `CRefTarget` stores an embedded 12-byte `CRefSlotArray m_aRefs` at `+0x4` (growing via `Allocate` at `0x0041fe86`).
 * - `CSceneManager` exposes virtual `UnregisterHandle(uint32_t)` at vtable `+0x70` (slot 28).
 * 
 * Algorithm & Side Effects:
 * 1. Iterates `i = 0 .. pObj->m_nNumParts - 1` looking for the first part whose `GetAttachment()` is non-null.
 * 2. When found, rebinds `pObj->m_refSlot` to `GetAttachment()->m_pTarget` by removing `&m_refSlot` from the old target's `m_aRefs`, storing the new target pointer, and adding `&m_refSlot` to the new target's `m_aRefs`, then tail-calls `pObj->OnTargetUpdated()`.
 * 3. If no part has an attachment, calls `pObj->m_pSceneMgr->UnregisterHandle(pObj->m_nHandle)`.
 * 
 * Compiler Codegen Notes:
 * - Binding `CRefSlotArray& refs = m_pTarget->m_aRefs` before calling `__forceinline` `IndexOf` and `DelIndex` (`int nLimit = m_nCount - 1; m_nCount = nLimit; if (nIndex < nLimit) do { ... } while (nIndex < m_nCount);`) yields exact `edi`/`ebx`/`ebp` coloring, `lea esi, [ebx-1]`, and 84/84 exact match.
 */

#include "je_common.h"

struct CRefSlot;

struct CRefSlotArray {
    CRefSlot** m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);

    __forceinline void Add(CRefSlot* pSlot) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pElements[m_nCount] = pSlot;
        m_nCount++;
    }

    __forceinline int IndexOf(CRefSlot* pSlot) const {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == pSlot) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void DelIndex(int nIndex) {
        int nLimit = m_nCount - 1;
        m_nCount = nLimit;
        if (nIndex < nLimit) {
            do {
                m_pElements[nIndex] = m_pElements[nIndex + 1];
                ++nIndex;
            } while (nIndex < m_nCount);
        }
    }
};

struct CRefTarget {
    uint32_t m_nHeader;
    CRefSlotArray m_aRefs;
};

struct CRefSlot {
    CRefTarget* m_pTarget;

    __forceinline void SetTarget(CRefTarget* pNew) {
        if (m_pTarget) {
            CRefSlotArray& refs = m_pTarget->m_aRefs;
            int nIndex = refs.IndexOf(this);
            refs.DelIndex(nIndex);
        }
        m_pTarget = pNew;
        if (m_pTarget) {
            m_pTarget->m_aRefs.Add(this);
        }
    }
};

struct CAttachmentInfo {
    uint8_t m_pad00[0x44];
    CRefTarget* m_pTarget;
};

struct CModelPart {
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual CAttachmentInfo* GetAttachment();
};

struct CSceneManager {
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void UnregisterHandle(uint32_t nHandle);
};

struct CModelObject {
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void Method29();
    virtual void Method30();
    virtual void Method31();
    virtual void Method32();
    virtual void Method33();
    virtual void Method34();
    virtual void Method35();
    virtual void Method36();
    virtual void Method37();
    virtual void Method38();
    virtual void Method39();
    virtual void Method40();
    virtual void Method41();
    virtual void Method42();
    virtual void Method43();
    virtual void Method44();
    virtual void Method45();
    virtual void Method46();
    virtual void Method47();
    virtual void Method48();
    virtual void Method49();
    virtual void OnTargetUpdated();

    uint8_t m_pad004[0x28];
    CModelPart** m_ppParts;
    int m_nNumParts;
    uint8_t m_pad034[0x4];
    CSceneManager* m_pSceneMgr;
    uint8_t m_pad03c[0x1f0];
    CRefSlot m_refSlot;
    uint8_t m_pad230[0x4];
    uint32_t m_nHandle;
};

void OnModelAttachmentEvent(void* pUnused1, void* pUnused2, CModelObject* pObj) {
    for (int i = 0; i < pObj->m_nNumParts; ++i) {
        if (pObj->m_ppParts[i]->GetAttachment() != 0) {
            pObj->m_refSlot.SetTarget(pObj->m_ppParts[i]->GetAttachment()->m_pTarget);
            pObj->OnTargetUpdated();
            return;
        }
    }
    pObj->m_pSceneMgr->UnregisterHandle(pObj->m_nHandle);
}

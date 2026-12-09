// Function: je_anim_004a8880
// Address:  0x004a8880 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:42:35.218Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8880
/*
 * Notes:
 * CSWSAnimatedActor::RemoveFromArea (VA 0x004a8880, Animation_Skeleton.cpp) detaches an animated server actor from its active area, unregistering animation channel listeners, clearing channel 0xFF, stopping auxiliary combat and audio handles, and destroying owned animation/effect/resource subobjects.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CSWSAnimatedActor instance.
 * - bArg ([esp+4]): int32_t teardown flag forwarded to CSWSObjectBase::RemoveFromAreaBase (0x004d8a50).
 * - +0x234 (CAnimModel m_animModel): vtable +0x0C GetAnimChannel(0xFF), +0x4C ClearChannel(0xFF); CAnimChannel vtable +0x68 RemoveEventListener(void*).
 * - +0x290 (CEffectTracker* m_pEffectTracker): non-virtual subobject deleted via ~CEffectTracker (0x00403e80) + operator delete (0x006b2306).
 * - +0x3C0 (CSubAnimController* m_pSubController): virtual-dtor subobject deleted via scalar deleting destructor (vtable +0x00, push 1).
 * - +0x3CC (CResObject* m_pModelResource): resource cancelled via vtable +0x18 and released through g_pExoResMan->FreeResource (0x00657dd0), falling back to virtual delete if unowned.
 * - +0x3F4 (void* m_pAnimListener), +0x4FC (CCombatAuxController* m_pCombatAux, SetActive(0) at 0x004fd830), +0x5A0 (void* m_pSoundEmitter, ReleaseSoundEmitter at 0x00503cd0).
 * 
 * Algorithm & Side Effects:
 * Calls RemoveFromAreaBase(bArg), removes m_pAnimListener from channel 0xFF if present, deactivates m_pCombatAux, clears channel 0xFF, deletes and nulls m_pEffectTracker and m_pSubController, releases m_pSoundEmitter if non-null, and cancels/frees/deletes and nulls m_pModelResource.
 * 
 * Compiler Codegen Notes:
 * Accessing the embedded m_animModel through a pointer (CAnimModel* pModel = &m_animModel) prevents MSVC 7.1 devirtualization and yields the exact virtual dispatch sequence through EDI across all 73 instructions.
 */

#include "je_common.h"

class CAnimChannel {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25();
    virtual void RemoveEventListener(void* pListener);
};

class CAnimModel {
public:
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual CAnimChannel* GetAnimChannel(int32_t nChannelId);
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual void ClearChannel(int32_t nChannelId);
};

class CEffectTracker {
public:
    ~CEffectTracker();
};

class CSubAnimController {
public:
    virtual ~CSubAnimController();
};

class CCombatAuxController {
public:
    void SetActive(int32_t bActive);
};

class CResObject {
public:
    virtual ~CResObject();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void CancelPendingRequest();
};

class CExoResMan {
public:
    int32_t FreeResource(CResObject* pRes);
};

extern CExoResMan* g_pExoResMan;
extern void ReleaseSoundEmitter(void* pEmitter, int32_t bImmediate);

class CSWSObjectBase {
public:
    void RemoveFromAreaBase(int32_t bArg);
};

class CSWSAnimatedActor : public CSWSObjectBase {
public:
    uint8_t m_pad00[0x234];
    CAnimModel m_animModel;
    uint8_t m_pad238[0x58];
    CEffectTracker* m_pEffectTracker;
    uint8_t m_pad294[0x12C];
    CSubAnimController* m_pSubController;
    uint8_t m_pad3C4[0x8];
    CResObject* m_pModelResource;
    uint8_t m_pad3D0[0x24];
    void* m_pAnimListener;
    uint8_t m_pad3F8[0x104];
    CCombatAuxController* m_pCombatAux;
    uint8_t m_pad500[0xA0];
    void* m_pSoundEmitter;

    void RemoveFromArea(int32_t bArg);
};

void CSWSAnimatedActor::RemoveFromArea(int32_t bArg) {
    RemoveFromAreaBase(bArg);

    CAnimModel* pModel = &m_animModel;
    if (pModel->GetAnimChannel(0xFF)) {
        pModel->GetAnimChannel(0xFF)->RemoveEventListener(m_pAnimListener);
    }

    m_pCombatAux->SetActive(0);
    pModel->ClearChannel(0xFF);

    if (m_pEffectTracker) {
        delete m_pEffectTracker;
        m_pEffectTracker = 0;
    }

    if (m_pSubController) {
        delete m_pSubController;
        m_pSubController = 0;
    }

    if (m_pSoundEmitter) {
        ReleaseSoundEmitter(m_pSoundEmitter, 0);
    }

    if (m_pModelResource) {
        m_pModelResource->CancelPendingRequest();
        if (!g_pExoResMan->FreeResource(m_pModelResource)) {
            delete m_pModelResource;
        }
        m_pModelResource = 0;
    }
}

// Function: je_game_006910d0
// Address:  0x006910d0 (1369 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:45.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006910d0
/*
 * Notes:
 * CObjectPoolManager::sub_006910d0 performs a full multi-pool object update and world-slot overlap pass in Jade Empire (BioWare_GameLogic.cpp). It uses __thiscall (this in ECX, zero stack arguments) and iterates over 11 fixed-size object pools embedded in CObjectPoolManager, checking CBaseObject::m_nState (+0x04) via IsActive() (states 1, 2, or 4). Struct layout: CBaseObject has a vtable at +0x00 (virtual SetFlags at vtable offset +0x24, slot 9) and m_nState at +0x04; CCommonObject adds m_nFlag50 at +0x50; CActor (0x168 bytes, 30 entries at +0x00) stores CActorStats* m_pStats at +0xe4 with int32_t m_nValue at +0x30. Embedded pool offsets and strides: Pool1 (70 x 0xf4 at +0x2a34), Pool9 (50 x 0x104 at +0x1a398), Pool10 (30 x 0xf4 at +0x1d664), Pool2 (70 x 0x118 at +0x6cf0), Pool3 (10 x 0x138 at +0x11ac8), Pool4 (50 x 0xf4 at +0x126fc), Pool6 (30 x 0xf4 at +0x16cdc), Pool5 (20 x 0x11c at +0x156a8), Pool7 (20 x 0xe0 at +0x18978), and Pool8 (10 x 0xdc at +0x19afc, with uint32_t m_nFieldD4 at +0xd4). Iterator state lives at +0x20984..+0x20990 (base, index, current, max=30). Pools with m_nFlag50 == 1 invoke ProcessObjectFlagged(obj, 0) (Pool10 additionally checks m_nState != 0); otherwise UpdateObject(obj) runs and selected pools scan all active actors via GetFirstActor()/GetNextActor(), calling ProcessObjectFlagged(obj, 1) (or mode 0 for Pool4) whenever an active actor has m_pStats->m_nValue < 0. After two actor-only passes (updating actors with m_nValue >= 0 and flagging actors with m_nValue < 0), Pool8 tests each active entry against CWorldManager slots (count at g_pWorldManager+0x440, CWorldSlot* at +0x444, stride 0x298). Edge case: Pool8 re-checks IsActive() inside the inner slot loop because ProcessSlot or the virtual SetFlags(0x40000000) call after ApplyEffect(m_nFieldD4) can deactivate the object mid-iteration. Codegen note: exposing m_pSlots via inline CWorldManager::GetSlots() and computing the byte offset nOff before GetSlots() prevents MSVC 2003 from coalescing m_pSlots into ECX and orders the strength-reduced offset in EDI before EAX, matching mov eax,[ecx+0x444]; push esi; lea ecx,[edi+eax*1] at L385-L387 while retaining add ecx,edi for ApplyEffect.
 */

#include "je_common.h"

struct CActorStats {
    uint8_t m_pad00[0x30];
    int32_t m_nValue;
};

struct CBaseObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void SetFlags(uint32_t nFlags);

    int32_t m_nState;

    bool IsActive() const {
        return m_nState == 1 || m_nState == 2 || m_nState == 4;
    }
};

struct CActor : public CBaseObject {
    uint8_t m_pad08[0xdc];
    CActorStats* m_pStats;
    uint8_t m_padE8[0x80];
};

struct CCommonObject : public CBaseObject {
    uint8_t m_pad08[0x48];
    int32_t m_nFlag50;
};

struct CPoolItemF4 : public CCommonObject {
    uint8_t m_pad54[0xa0];
};

struct CPoolItem118 : public CCommonObject {
    uint8_t m_pad54[0xc4];
};

struct CPoolItem138 : public CCommonObject {
    uint8_t m_pad54[0xe4];
};

struct CPoolItem11C : public CCommonObject {
    uint8_t m_pad54[0xc8];
};

struct CPoolItemE0 : public CBaseObject {
    uint8_t m_pad08[0xd8];
};

struct CPoolItemDC : public CBaseObject {
    uint8_t m_pad08[0xcc];
    uint32_t m_nFieldD4;
    uint8_t m_padD8[0x04];
};

struct CPoolItem104 : public CCommonObject {
    uint8_t m_pad54[0xb0];
};

struct CWorldSlot {
    uint8_t m_pad00[0x298];
    bool CheckOverlap(CPoolItemDC* pObj);
    void ApplyEffect(uint32_t nValue);
};

struct CWorldManager {
    uint8_t m_pad00[0x440];
    int32_t m_nSlotCount;
    CWorldSlot* m_pSlots;
    int32_t ProcessSlot(CPoolItemDC* pObj, int32_t nSlotIndex);
    CWorldSlot* GetSlots() { return m_pSlots; }
};

extern CWorldManager* g_pWorldManager;

struct CObjectPoolManager {
    CActor m_aPool0[30];
    int32_t m_nPool0Count;
    CPoolItemF4 m_aPool1[70];
    int32_t m_nPool1Count;
    CPoolItem118 m_aPool2[70];
    uint8_t m_padB980[0x6148];
    CPoolItem138 m_aPool3[10];
    int32_t m_nPool3Count;
    CPoolItemF4 m_aPool4[50];
    int32_t m_nPool4Count;
    CPoolItem11C m_aPool5[20];
    int32_t m_nPool5Count;
    CPoolItemF4 m_aPool6[30];
    int32_t m_nPool6Count;
    CPoolItemE0 m_aPool7[20];
    int32_t m_nPool7Count;
    CPoolItemDC m_aPool8[10];
    int32_t m_nPool8Count;
    CPoolItem104 m_aPool9[50];
    int32_t m_nPool9Count;
    CPoolItemF4 m_aPool10[30];
    uint8_t m_pad1F2FC[0x1688];
    CActor* m_pIterBase;
    int32_t m_nIterIndex;
    CActor* m_pIterCurrent;
    int32_t m_nIterMax;

    void ProcessObjectFlagged(CBaseObject* pObj, int32_t nMode);
    void UpdateObject(CBaseObject* pObj);
    CActor* GetNextActor();

    CActor* GetFirstActor() {
        m_pIterBase = m_aPool0;
        m_nIterIndex = 0;
        m_nIterMax = 30;
        m_pIterCurrent = m_pIterBase;
        return m_pIterCurrent;
    }

    void sub_006910d0();
};

void CObjectPoolManager::sub_006910d0() {
    for (int i = 0; i < 70; ++i) {
        if (m_aPool1[i].IsActive()) {
            if (m_aPool1[i].m_nFlag50 == 1) {
                ProcessObjectFlagged(&m_aPool1[i], 0);
            } else {
                UpdateObject(&m_aPool1[i]);
                CActor* pActor = GetFirstActor();
            do {
                if (pActor->IsActive()) {
                    if (pActor->m_pStats->m_nValue < 0) { ProcessObjectFlagged(&m_aPool1[i], 1); }
                }
                pActor = GetNextActor();
            } while (pActor != 0);
            }
        }
    }

    for (int i = 0; i < 50; ++i) {
        if (m_aPool9[i].IsActive()) {
            if (m_aPool9[i].m_nFlag50 == 1) {
                ProcessObjectFlagged(&m_aPool9[i], 0);
            } else {
                UpdateObject(&m_aPool9[i]);
                CActor* pActor = GetFirstActor();
            do {
                if (pActor->IsActive()) {
                    if (pActor->m_pStats->m_nValue < 0) { ProcessObjectFlagged(&m_aPool9[i], 1); }
                }
                pActor = GetNextActor();
            } while (pActor != 0);
            }
        }
    }

    for (int i = 0; i < 30; ++i) {
        if (m_aPool10[i].IsActive()) {
            if (m_aPool10[i].m_nFlag50 == 1) {
                if (m_aPool10[i].m_nState != 0) {
                    ProcessObjectFlagged(&m_aPool10[i], 0);
                }
            } else {
                UpdateObject(&m_aPool10[i]);
                CActor* pActor = GetFirstActor();
            do {
                if (pActor->IsActive()) {
                    if (pActor->m_pStats->m_nValue < 0) { ProcessObjectFlagged(&m_aPool10[i], 1); }
                }
                pActor = GetNextActor();
            } while (pActor != 0);
            }
        }
    }

    for (int i = 0; i < 70; ++i) {
        if (m_aPool2[i].IsActive()) {
            if (m_aPool2[i].m_nFlag50 == 1) {
                ProcessObjectFlagged(&m_aPool2[i], 0);
            } else {
                UpdateObject(&m_aPool2[i]);
            }
        }
    }

    for (int i = 0; i < 10; ++i) {
        if (m_aPool3[i].IsActive()) {
            if (m_aPool3[i].m_nFlag50 == 1) {
                ProcessObjectFlagged(&m_aPool3[i], 0);
            } else {
                UpdateObject(&m_aPool3[i]);
            }
        }
    }

    for (int i = 0; i < 50; ++i) {
        if (m_aPool4[i].IsActive()) {
            if (m_aPool4[i].m_nFlag50 == 1) {
                ProcessObjectFlagged(&m_aPool4[i], 0);
            } else {
                UpdateObject(&m_aPool4[i]);
                CActor* pActor = GetFirstActor();
            do {
                if (pActor->IsActive()) {
                    if (pActor->m_pStats->m_nValue < 0) { ProcessObjectFlagged(&m_aPool4[i], 0); }
                }
                pActor = GetNextActor();
            } while (pActor != 0);
            }
        }
    }

    for (int i = 0; i < 30; ++i) {
        if (m_aPool6[i].IsActive()) {
            if (m_aPool6[i].m_nFlag50 == 1) {
                ProcessObjectFlagged(&m_aPool6[i], 0);
            } else {
                UpdateObject(&m_aPool6[i]);
            }
        }
    }

    for (int i = 0; i < 20; ++i) {
        if (m_aPool5[i].IsActive()) {
            if (m_aPool5[i].m_nFlag50 == 1) {
                ProcessObjectFlagged(&m_aPool5[i], 0);
            } else {
                UpdateObject(&m_aPool5[i]);
            }
        }
    }

    for (int i = 0; i < 20; ++i) {
        if (m_aPool7[i].IsActive()) {
            UpdateObject(&m_aPool7[i]);
        }
    }

    {
        CActor* pActor = GetFirstActor();
            do {
                if (pActor->IsActive()) {
                    if (pActor->m_pStats->m_nValue >= 0) { UpdateObject(pActor); }
                }
                pActor = GetNextActor();
            } while (pActor != 0);
    }

    {
        CActor* pActor = GetFirstActor();
            do {
                if (pActor->IsActive()) {
                    if (pActor->m_pStats->m_nValue < 0) { ProcessObjectFlagged(pActor, 0); }
                }
                pActor = GetNextActor();
            } while (pActor != 0);
    }

    for (int i = 0; i < 10; ++i) {
        if (m_aPool8[i].IsActive()) {
            for (int j = 0; j < g_pWorldManager->m_nSlotCount; ++j) {
                if (m_aPool8[i].IsActive()) {
                    int32_t nOff = j * sizeof(CWorldSlot);
                    if (((CWorldSlot*)(nOff + (char*)g_pWorldManager->GetSlots()))->CheckOverlap(&m_aPool8[i])) {
                        if (g_pWorldManager->ProcessSlot(&m_aPool8[i], j)) {
                            g_pWorldManager->GetSlots()[j].ApplyEffect(m_aPool8[i].m_nFieldD4);
                            m_aPool8[i].SetFlags(0x40000000);
                        }
                    }
                }
            }
        }
    }
}

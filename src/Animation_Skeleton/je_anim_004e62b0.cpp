// Function: je_anim_004e62b0
// Address:  0x004e62b0 (264 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:48:16.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e62b0
/*
 * Notes:
 * Resets an animation/combat controller target binding on the object (this). When the target object ID at offset +0x1234 differs from the invalid object ID sentinel, it resolves the object through the global engine object table at g_pEngine->m_pSubA0 (+0xa0) via je_game_00461950. If the object exists and bClear is non-zero, it invokes virtual slot +0xb8 on the target object, calls je_crt_0055c9e0(0) on the engine subsystem at g_pEngine->m_pSubB4 (+0xb4)->m_pSub64 (+0x64), resets +0x1234 to the invalid sentinel, and skips the feedback notification. If the object lookup returns null and bClear is non-zero, it still resets the subsystem and clears +0x1234. Otherwise, if the feedback ID at +0xa08 is not -1, it constructs a temporary polymorphic sender and invokes je_crt_00519700 with the feedback ID and invalid target ID, then clears +0xa0c to 0 and +0xa08 to -1. Finally, it unconditionally sets the dirty/ready flag at +0x1244 to 1. Modders adjusting target lock-on clearing or animation interruption behavior should note that passing bClear=0 leaves +0x1234 intact while still allowing feedback cleanup and setting +0x1244.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CId {
    uint32_t m_nVal;

    CId(const CId& rhs) {
        if (this != &rhs) {
            m_nVal = rhs.m_nVal;
        }
    }

    int32_t operator!=(const CId& rhs) const {
        return m_nVal != rhs.m_nVal;
    }
};

extern CId g_idInvalid;

struct CGameObj {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
};

struct CSubA0 {
    CGameObj* GetObj(const CId& id);
};

struct CSub64 {
    void Reset(int32_t nVal);
};

struct CSubB4 {
    char m_pad0[0x64];
    CSub64* m_pSub64;
    CSub64* GetSub64() { return m_pSub64; }
};

struct CEngine {
    char m_pad0[0xa0];
    CSubA0* m_pSubA0;
    char m_padA4[0x10];
    CSubB4* m_pSubB4;

    CSubB4* GetSubB4() { return m_pSubB4; }
};

extern CEngine* g_pEngine;

struct CFeedbackSender {
    CFeedbackSender() {}
    virtual ~CFeedbackSender() {}

    void SendId(int32_t nId, CId idTarget);
};

struct CAnimCtrl {
    char m_pad0[0xa08];
    int32_t m_nFieldA08;
    int32_t m_nFieldA0C;
    char m_padA10[0x1234 - 0xa10];
    CId m_id1234;
    char m_pad1238[0xc];
    int32_t m_nField1244;

    void ResetTarget(int32_t bClear);
};

void CAnimCtrl::ResetTarget(int32_t bClear) {
    int32_t bCheckFeedback = 1;
    if (m_id1234 != g_idInvalid) {
        CGameObj* pObj = g_pEngine->m_pSubA0->GetObj(m_id1234);
        if (pObj != 0) {
            if (bClear != 0) {
                pObj->VB8();
                g_pEngine->m_pSubB4->m_pSub64->Reset(0);
                m_id1234 = g_idInvalid;
                bCheckFeedback = 0;
            }
        } else if (bClear != 0) {
            g_pEngine->GetSubB4()->GetSub64()->Reset(0);
            m_id1234 = g_idInvalid;
        }
    }
    if (bCheckFeedback != 0 && m_nFieldA08 != -1) {
        CFeedbackSender().SendId(m_nFieldA08, g_idInvalid);
        m_nFieldA0C = 0;
        m_nFieldA08 = -1;
    }
    m_nField1244 = 1;
}

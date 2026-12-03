// Function: je_game_004c7680
// Address:  0x004c7680 (641 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:20:02.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c7680
/*
 * Notes:
 * GameEntity::sub_004c7680 (BioWare_GameLogic.cpp, 641B) is entity state reset/teardown. Fast path: if pending anim id m_w73a != 0xFFFF and activator m_p7d4 present, clears flag 0x10, plays anim at 1.0 speed via AnimController::PlayAnim, reads duration via ModelInterface vtable+0x24, defaults 0.0 to 1.0 then scales by 0.001f (ms to sec) into m_f73c and returns. Slow path: releases two tracks via ReleaseTrack, unregisters ObjHandle, clears LocalObj entry for m_n714 with g_InvalidHandle then sets -1 (temporary idiom required for correct dtor/store order), resets m_n718/m_n52c to -1 and Sub550::Reset(0), conditional Helper4d8a50 on m_n798/m_n79c, Helper4b8b70(GetStateValue) if m_n464>0, Area NotifyState(0xFF) plus global unregister if flag 0x8, Helper4b8790 + nulls m_p520, deletes m_p524/m_p37c/m_p358, final m_n79c toggle 3?1:0 when m_n798 set. Invariants: m_n714/m_n718/m_n52c use -1 sentinel, float compare is exact 0.0f, /EHsc unwind via fs:0x0, x87 fucompp+fnstsw for compare. Modding: hook fast path to tweak anim speed/duration scale, or slow path to skip unregister for persistent actors; struct offsets 0x520/0x714/0x73a/0x798 stable across GameLogic TU.
 */

#include "je_common.h"

struct ObjHandle {
    uint32_t m_id;
    ObjHandle& operator=(const ObjHandle& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
        return *this;
    }
    ObjHandle(const ObjHandle& other) {
        *this = other;
    }
};

extern ObjHandle g_InvalidHandle;

class LocalObj {
public:
    virtual ~LocalObj() {}
    void ClearEntry(int32_t id, ObjHandle handle);
};

struct AnimController {
    void PlayAnim(uint16_t animId, float speed, int32_t a, int32_t b, int32_t c);
};

struct ModelInterface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual float GetAnimDuration(uint16_t animId);
};

struct AreaInterface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void NotifyState(int32_t flag);
};

struct Sub550 {
    void Reset(int32_t flag);
};

struct Member68 {
    ~Member68();
};

struct Struct524 {
    uint8_t m_pad0[0x68];
    Member68 m_sub68;
};

struct Struct37c {
    virtual ~Struct37c();
};

struct Struct358 {
    uint8_t m_pad0[0x348];
    int32_t* m_p348;
    ~Struct358() {
        if (m_p348 != 0) {
            delete m_p348;
        }
    }
};

class GameEntity;

struct Manager310 {
    void UnregisterEntity(GameEntity* entity);
};

struct ManagerA0 {
    uint8_t m_pad0[0x310];
    Manager310* m_p310;
};

struct GlobalApp {
    uint8_t m_pad0[0xa0];
    ManagerA0* m_pA0;
};

extern GlobalApp* g_pGlobalApp;

extern "C" {
    void ReleaseTrack(void* track, int32_t flag);
    void UnregisterHandle(ObjHandle handle);
}

class GameEntity {
public:
    uint32_t m_nFlags;
    ObjHandle m_handle8;
    uint8_t m_pad0c[0x34c];
    Struct358* m_p358;
    uint8_t m_pad35c[0x20];
    Struct37c* m_p37c;
    uint8_t m_pad380[0xe4];
    int32_t m_n464;
    uint8_t m_pad468[0xb8];
    ModelInterface* m_p520;
    Struct524* m_p524;
    AnimController m_anim528;
    uint8_t m_pad529[0x3];
    int32_t m_n52c;
    uint8_t m_pad530[0x20];
    Sub550* m_p550;
    uint8_t m_pad554[0x1c0];
    int32_t m_n714;
    int32_t m_n718;
    uint8_t m_pad71c[0x1e];
    uint16_t m_w73a;
    float m_f73c;
    uint8_t m_pad740[0x58];
    int32_t m_n798;
    int32_t m_n79c;
    uint8_t m_pad7a0[0x4];
    void* m_p7a4;
    void* m_p7a8;
    uint8_t m_pad7ac[0x28];
    void* m_p7d4;

    virtual void vf00();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual void vf09(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf50();
    virtual AreaInterface* GetArea();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf70();
    virtual int32_t GetStateValue();

    void Helper4d8a50(int32_t arg1);
    void Helper4b8b70(int32_t val);
    void Helper4b8790();

    void sub_004c7680(int32_t arg1);
};

void GameEntity::sub_004c7680(int32_t arg1) {
    if (m_w73a != 0xFFFF) {
        if (m_p7d4 != 0) {
            m_nFlags &= ~0x10;
            m_anim528.PlayAnim(m_w73a, 1.0f, 0, 0, 0);
        }
        m_f73c = m_p520->GetAnimDuration(m_w73a);
        if (m_f73c == 0.0f) {
            m_f73c = 1.0f;
        }
        m_f73c *= 0.001f;
        return;
    }

    if (m_p7a4 != 0) {
        ReleaseTrack(m_p7a4, 0);
        m_p7a4 = 0;
    }
    if (m_p7a8 != 0) {
        ReleaseTrack(m_p7a8, 0);
        m_p7a8 = 0;
    }

    UnregisterHandle(m_handle8);

    if (m_n714 != -1) {
        LocalObj().ClearEntry(m_n714, g_InvalidHandle);
        m_n714 = -1;
    }

    m_n718 = -1;
    m_n52c = -1;
    m_p550->Reset(0);

    if (m_n798 != 0) {
        if (m_n79c != 3) {
            Helper4d8a50(arg1);
        }
    } else {
        Helper4d8a50(arg1);
    }

    if (m_n464 > 0) {
        Helper4b8b70(GetStateValue());
    }

    if (GetArea() != 0) {
        if (m_nFlags & 0x8) {
            g_pGlobalApp->m_pA0->m_p310->UnregisterEntity(this);
        }
        GetArea()->NotifyState(0xFF);
    }

    if (m_p520 != 0) {
        Helper4b8790();
        m_p520 = 0;
    }

    if (m_p524 != 0) {
        delete m_p524;
        m_p524 = 0;
    }

    if (m_p37c != 0) {
        delete m_p37c;
        m_p37c = 0;
    }

    if (m_p358 != 0) {
        delete m_p358;
        m_p358 = 0;
    }

    if (m_n798 != 0) {
        m_n79c = (m_n79c == 3) ? 1 : 0;
    }
}

// Function: je_anim_00408470
// Address:  0x00408470 (753 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:13:02.156Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00408470
/*
 * Notes:
 * CAnimRequest::UpdateIdle advances a creature's idle animation timer (`m_fTimer` at `+0x20`) and triggers the next randomized idle animation cycle when the countdown expires. It returns `1` immediately if `m_fTimer < 0.0f` (inactive/completed). Otherwise it decrements `m_fTimer` by `fDeltaTime` and returns `0` while `m_fTimer >= 0.0f`.
 * 
 * Once `m_fTimer < 0.0f`, it fetches `CAnimationSystem*` from `g_pClientApp->m_pAnimSystem` (`+0xeba0`), copies `m_oidTarget` (`+0x00`) into a scoped `CObjectId` temporary, and resolves the target object via `g_pClientApp->GetServerApp()->GetObjectById(&oidCopy)`. If `this` is no longer the object's active animation request (`GetCurrentRequest(pObj)`), it returns `1`. If the server pause/cutscene counter (`+0x1ec`) is non-zero or the target is a creature currently in combat (`+0x588`), it defers the idle animation by adding `10.0f` seconds to `m_fTimer` and returns `0`.
 * 
 * Otherwise it clears flag `0x2` on `m_nStateFlags` (`+0x0c`), constructs a 48-byte `CAnimRequest reqCopy`, copies `*this`, clears the registration bit `0x20000` on `m_nFlags1c` (`+0x1c`), resets `m_nStateFlags = 0`, `m_fStartTime = 0.0f` (`+0x10`), `m_fBlendTime = -1.0f` (`+0x14`), and masks/sets `m_nFlags1c = (m_nFlags1c & 0xc0008) | 0x10000c6`. If `SubmitRequest(&reqCopy)` fails, it retries in `5.0f` seconds and returns `0`. On success it sets state bit `0x20`, fetches mesh part `0xff` (`GetVisualModel()->GetMeshPart(0xff)`), plays the animation name from `GetAnimName(m_nAnimGroup, m_nAnimId)`, sets state bit `0x40`, computes the next base interval via `GetIdleInterval(this, 0x13)` scaled by a +/-40% `rand()` jitter factor (`((float)rand() * (2.0f / 32767.0f) - 1.0f) * 0.4f + 1.0f`), queries the animation duration via `GetAnimTiming` (adding it to `m_fTimer`), and re-submits `this` (`5.0f` retry on failure).
 * 
 * Key MSVC 7.1 codegen details: typing `m_fStartTime` (`+0x10`) as `float` (`0.0f`) prevents integer-zero promotion into `edi`, keeping `edi` free for the `pPart` vtable load; scoping `oidCopy` allows both `fild` integer-to-float conversions to reuse `[esp+0x74]`; and the inlined `~CAnimRequest` destructor decrements `g_nActiveAnimRequests` and conditionally calls `Unregister()` on bit `0x20000` (`test BYTE PTR [esp+0x52], 0x2`).
 */

extern "C" {
    int __cdecl rand();
}

extern int g_nActiveAnimRequests;

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
    const char* CStr() const;
};

class CMeshPart {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int nFlags, float fStart, float fBlend, int nB); // +0x18
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void GetAnimTiming(const char* szAnim, float* pOutStart, float* pOutDuration); // +0x24
};

class CVisualModel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CMeshPart* GetMeshPart(int nPartId); // +0x0c
};

class CNWSCreature {
public:
    int m_nPad00[354];
    int m_bCombatActive; // +0x588
};

class CNWSObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature(); // +0x18
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAc();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBc();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CVisualModel* GetVisualModel(); // +0xcc
};

class CAnimRequest;

class CAnimationSystem {
public:
    CAnimRequest* GetCurrentRequest(CNWSObject* pObj);
    int SubmitRequest(CAnimRequest* pReq);
    CExoString GetAnimName(int nGroup, int nAnimId);
    int GetIdleInterval(CAnimRequest* pReq, int nType);
};

class CServerExoAppInternal {
public:
    int m_nPad00[123];
    unsigned int m_nPauseCount; // +0x1ec

    CNWSObject* GetObjectById(const CObjectId* pId);
};

struct CClientExoAppInternal {
    int m_nPad00[40];
    CServerExoAppInternal* m_pServerApp; // +0xa0
    inline CServerExoAppInternal* GetServerApp() { return m_pServerApp; }
    int m_nPadA4[15039];
    CAnimationSystem* m_pAnimSystem;     // +0xeba0
};

extern CClientExoAppInternal* g_pClientApp;

class CAnimRequest {
public:
    CObjectId m_oidTarget;      // +0x00
    int m_nAnimGroup;           // +0x04
    float m_fSpeed;             // +0x08
    unsigned int m_nStateFlags; // +0x0c
    float m_fStartTime;             // +0x10
    float m_fBlendTime;         // +0x14
    int m_nAnimId;              // +0x18
    unsigned int m_nFlags1c;    // +0x1c
    float m_fTimer;             // +0x20
    int m_nField24;             // +0x24
    int m_nField28;             // +0x28
    int m_nField2c;             // +0x2c

    CAnimRequest();
    void Unregister();
    ~CAnimRequest() {
        g_nActiveAnimRequests -= 1;
        if (m_nFlags1c & 0x20000) {
            Unregister();
        }
    }

    int UpdateIdle(float fDeltaTime);
};

int CAnimRequest::UpdateIdle(float fDeltaTime) {
    int nResult = 1;
    if (m_fTimer >= 0.0f) {
        m_fTimer -= fDeltaTime;
        if (m_fTimer < 0.0f) {
            CAnimationSystem* pAnimSys = g_pClientApp->m_pAnimSystem;
            CNWSObject* pObj;
            { CObjectId oidCopy = m_oidTarget; pObj = g_pClientApp->GetServerApp()->GetObjectById(&oidCopy); }
            if (this == pAnimSys->GetCurrentRequest(pObj)) {
                if (g_pClientApp->GetServerApp()->m_nPauseCount > 0 || (pObj && pObj->AsCreature() && pObj->AsCreature()->m_bCombatActive)) {
                    m_fTimer += 10.0f;
                    return 0;
                }

                m_nStateFlags &= ~0x2;

                CAnimRequest reqCopy;
                reqCopy = *this;
                reqCopy.m_nFlags1c &= ~0x20000;
                reqCopy.m_nStateFlags = 0;
                reqCopy.m_fStartTime = 0.0f;
                reqCopy.m_fBlendTime = -1.0f;
                reqCopy.m_nFlags1c = (reqCopy.m_nFlags1c & 0xc0008) | 0x10000c6;

                if (!pAnimSys->SubmitRequest(&reqCopy)) {
                    m_fTimer = 5.0f;
                    return 0;
                }

                m_nStateFlags |= 0x20;
                CMeshPart* pPart = pObj->GetVisualModel()->GetMeshPart(0xff);
                pPart->PlayAnimation(pAnimSys->GetAnimName(m_nAnimGroup, m_nAnimId).CStr(), 1.0f, 0x1000, 0.0f, -1.0f, 0);

                m_nStateFlags |= 0x40;
                m_fTimer = (float)pAnimSys->GetIdleInterval(this, 0x13);
                m_fTimer *= (((float)rand() * (2.0f / 32767.0f) - 1.0f) * 0.4f + 1.0f);

                float fStart = 0.0f;
                float fDuration = 1.0f;
                CExoString sNextAnim = pAnimSys->GetAnimName(reqCopy.m_nAnimGroup, reqCopy.m_nAnimId);
                pPart->GetAnimTiming(sNextAnim.CStr(), &fStart, &fDuration);
                m_fTimer += fDuration;

                if (pAnimSys->SubmitRequest(this)) {
                    nResult = 1;
                } else {
                    m_fTimer = 5.0f;
                    nResult = 0;
                }
            }
        } else {
            nResult = 0;
        }
    }
    return nResult;
}

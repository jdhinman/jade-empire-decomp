// Function: je_anim_00405be0
// Address:  0x00405be0 (438 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:40:10.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00405be0
/*
 * Notes:
 * Animation controller method CAnimationController::PlayAnimation (from canimationcontroller.cpp) that validates owner state, applies combat/status animation overrides, submits a 0x30-byte CAnimationRequest to the animation engine, and updates the active animation ID.
 * 
 * Parameters & Key Offsets:
 * - __thiscall(uint16_t nAnimId, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4, const CAnimationRequest* pOverride), ret 0x14.
 * - CAnimationController: +0x00 CAnimatedObject* m_pOwner, +0x04 int32_t m_nCurrentAnim.
 * - CAnimatedObject: vtable +0xcc CanAnimate(), +0x08 CObjectId m_oid.
 * - CClientExoApp (0x76c924): +0xeba0 CAnimationEngine* m_pAnimEngine. CGlobalAnimRoot (0x76c928): +0x18 CAnimTable.
 * 
 * Algorithm & Side Effects:
 * - Returns 0 immediately if !m_pOwner->CanAnimate().
 * - Unless the current animation's group (GetAnimGroup at 0x405160) equals 0xd, overrides nAnimId to 0x62 when HasState(1, 5) is true, or to 8 when HasFlag(1) is true.
 * - Asserts m_pAnimEngine != 0 (canimationcontroller.cpp:0x85), builds CAnimationRequest(nAnimId, m_pOwner->m_oid, 3), copies optional override fields (+0x14, +0x1c, +0x2c) and arguments (+0x08, +0x0c, +0x10), and calls SubmitRequest (0x407ba0).
 * - On result == 1, stores m_nCurrentAnim = nAnimId; on result != 1, resets m_nCurrentAnim = -1 if result == 0 and clears flag 0x1b (duration 2.0f) for animations 0xf4/0xf5/0xf6/0xf7/0x10d/0x10f. Returns (result == 1).
 * 
 * Codegen:
 * - Inline CObjectId copy ctor with self-assignment check reproduces the exact by-value arg copy (cmp ecx, eax; je) and SEH frame (0x30).
 */

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CAnimationRequest {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    uint32_t m_nField20;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2C;

    CAnimationRequest(int32_t nAnimId, CObjectId oid, int32_t nChannel);
    ~CAnimationRequest();
};

struct CAnimationEngine {
    int32_t SubmitRequest(CAnimationRequest* pRequest);
};

struct CClientExoApp {
    uint8_t m_pad00[0xeba0];
    CAnimationEngine* m_pAnimEngine;
};

extern CClientExoApp* g_pAppManager;

struct CAnimTable {
    int32_t GetAnimGroup(int32_t nAnimId, int32_t nParam);
};

struct CGlobalAnimRoot {
    uint8_t m_pad00[0x18];
    CAnimTable m_animTable;
};

extern CGlobalAnimRoot* g_pGlobalAnimRoot;

struct CAnimatedObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual int32_t CanAnimate(); // +0xcc

    uint32_t m_nField04;
    CObjectId m_oid; // +0x8

    int32_t HasState(int32_t nType, int32_t nSubType);
    int32_t HasFlag(int32_t nFlag);
    void ClearFlag(int32_t nFlag, int32_t nParam1, int32_t nParam2, float fDuration);
};

class CAnimationController {
public:
    CAnimatedObject* m_pOwner;
    int32_t m_nCurrentAnim;

    int32_t PlayAnimation(
        uint16_t nAnimId,
        uint32_t nArg2,
        uint32_t nArg3,
        uint32_t nArg4,
        const CAnimationRequest* pOverride);
};

int32_t CAnimationController::PlayAnimation(
    uint16_t nAnimId,
    uint32_t nArg2,
    uint32_t nArg3,
    uint32_t nArg4,
    const CAnimationRequest* pOverride)
{
    if (!m_pOwner->CanAnimate()) {
        return 0;
    }

    if (g_pGlobalAnimRoot->m_animTable.GetAnimGroup(m_nCurrentAnim, 0) != 0xd) {
        if (m_pOwner->HasState(1, 5)) {
            if (nAnimId != 0x62) {
                nAnimId = 0x62;
            }
        } else if (m_pOwner->HasFlag(1)) {
            nAnimId = 8;
        }
    }

    CAnimationEngine* pEngine = g_pAppManager->m_pAnimEngine;
    if (pEngine == 0) {
        g_pExoBase->m_pDebug->Assert(0x85, ".\\canimationcontroller.cpp", 0);
    }

    CAnimationRequest req(nAnimId, m_pOwner->m_oid, 3);
    if (pOverride != 0) {
        req.m_nField14 = pOverride->m_nField14;
        req.m_nField1C = pOverride->m_nField1C;
        req.m_nField2C = pOverride->m_nField2C;
    }
    req.m_nField08 = nArg2;
    req.m_nField0C = nArg3;
    req.m_nField10 = nArg4;

    int32_t nResult = pEngine->SubmitRequest(&req);
    if (nResult == 1) {
        m_nCurrentAnim = nAnimId;
    } else {
        if (nResult == 0) {
            m_nCurrentAnim = -1;
        }
        if (nAnimId == 0xf4 || nAnimId == 0xf5 || nAnimId == 0xf7 ||
            nAnimId == 0xf6 || nAnimId == 0x10d || nAnimId == 0x10f)
        {
            if (m_pOwner->HasFlag(0x1b)) {
                m_pOwner->ClearFlag(0x1b, 0, -1, 2.0f);
            }
        }
    }

    return (nResult == 1);
}

// Function: je_crt_0055d840
// Address:  0x0055d840 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:08:50.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d840
/*
 * Notes:
 * CGuiMgr::ShowFloatingText lazily initializes two GUI manager sub-components and dispatches a positioned notification/floating-text request. If m_pObj50 (+0x50) is null, it allocates a 0xec-byte CObjEC(this) under EH state 0 and registers it with RegisterObj(m_pObj50, 1, 1). If m_pObj90 (+0x90) is null, it allocates a 4-byte CObj4(0) under EH state 1. Finally, it forwards the three scalar parameters (a0, a1, a2) and the 12-byte by-value CVector vPos to m_pObj50->Dispatch(a0, a1, a2, vPos) before returning with ret 0x18. Modders customizing world-space floating text or HUD popups can hook ShowFloatingText or Dispatch to alter coordinates, colors, or message parameters.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

struct CVector {
    float x, y, z;
};

class CGuiMgr;

class CObjEC {
public:
    uint8_t m_pad[0xec];
    CObjEC(CGuiMgr* pOwner);
    void Dispatch(uint32_t a0, uint32_t a1, uint32_t a2, CVector vPos);
};

class CObj4 {
public:
    uint32_t m_val;
    CObj4(int32_t flag);
};

class CGuiMgr {
public:
    uint8_t m_pad00[0x50];
    CObjEC* m_pObj50;
    uint8_t m_pad54[0x3c];
    CObj4* m_pObj90;

    void RegisterObj(CObjEC* pObj, int32_t a, int32_t b);
    void ShowFloatingText(uint32_t a0, uint32_t a1, uint32_t a2, CVector vPos);
};

void CGuiMgr::ShowFloatingText(uint32_t a0, uint32_t a1, uint32_t a2, CVector vPos) {
    if (m_pObj50 == 0) {
        m_pObj50 = new CObjEC(this);
        RegisterObj(m_pObj50, 1, 1);
    }
    if (m_pObj90 == 0) {
        m_pObj90 = new CObj4(0);
    }
    m_pObj50->Dispatch(a0, a1, a2, vPos);
}

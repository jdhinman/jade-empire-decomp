// Function: je_crt_00409ee0
// Address:  0x00409ee0 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:28:24.503Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00409ee0
/*
 * Notes:
 * This top-level engine method toggles an engine/camera/input mode controller stored at offset +0xeb9c (m_pObjEB9C) and records the inverted boolean state at offset +0xeba8 (m_bFlagEBA8). When the game subsystem at +0xa0 (m_pSubA0) has a valid active actor whose flag at +0x588 is non-zero, it destroys any existing 4-byte mode object at +0xeb9c (calling its destructor and operator delete, then nulling the pointer) and allocates a fresh CObj4 initialized with mode 6 (when bFlag != 0) or mode 1 (when bFlag == 0). Regardless of whether an actor is active, m_bFlagEBA8 is updated to (bFlag == 0).
 */

typedef int int32_t;

struct CActor {
    char m_pad0[0x588];
    int32_t m_bFlag588;
};

struct CSubA0 {
    CActor* GetActor();
};

struct CObj4 {
    int32_t m_nVal;

    CObj4(int32_t nMode);
    ~CObj4();
};

struct CEngine {
    char m_pad0[0xa0];
    CSubA0* m_pSubA0;
    char m_padA4[0xeb9c - 0xa4];
    CObj4* m_pObjEB9C;
    int32_t m_padEBA0[2];
    int32_t m_bFlagEBA8;

    void SetMode(int32_t bFlag);
};

void CEngine::SetMode(int32_t bFlag) {
    if (m_pSubA0 != 0 && m_pSubA0->GetActor() != 0 && m_pSubA0->GetActor()->m_bFlag588 != 0) {
        if (bFlag != 0) {
            if (m_pObjEB9C != 0) {
                delete m_pObjEB9C;
                m_pObjEB9C = 0;
            }
            m_pObjEB9C = new CObj4(6);
        } else {
            if (m_pObjEB9C != 0) {
                delete m_pObjEB9C;
                m_pObjEB9C = 0;
            }
            m_pObjEB9C = new CObj4(1);
        }
    }
    m_bFlagEBA8 = (bFlag == 0);
}

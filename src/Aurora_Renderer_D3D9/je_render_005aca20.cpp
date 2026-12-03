// Function: je_render_005aca20
// Address:  0x005aca20 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:59:28.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aca20
/*
 * Notes:
 * Constructor for a derived renderer scene/camera/light node inheriting from a 0x44-byte base node (CBase) whose constructor is fully inlined. The base initializer sets the position vector (+0x08) to zero, orientation quaternion (+0x14) to identity (1, 0, 0, 0), scale (+0x24) to 1.0f, clears dirty flag (+0x28) and link fields (+0x2c..+0x40), stores the parent/owner pointer at +0x04, and increments the global node instance counter. The derived class initializes two 3D vectors (+0x44, +0x5c), a 6-dword helper block (+0x98), an empty CExoArrayList (+0xb8), a default direction vector (0, 0, -1) at +0x50..+0x58, and an identity 3x4/4x3 transform matrix at +0x68..+0x94. Useful for modders inspecting renderer node transforms and default facing vectors.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

extern int32_t g_nCount;

struct CVector {
    float x, y, z;
    CVector() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

struct CQuat {
    float w, x, y, z;
    CQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

struct CSub2C {
    int32_t m_n2C;
    int32_t m_n30;
    CSub2C() { m_n30 = 0; m_n2C = 0; }
};

struct CSub98 {
    int32_t m_n00, m_n04, m_n08, m_n0C, m_n10, m_n14;
    CSub98() {
        m_n00 = 0;
        m_n04 = 0;
        m_n08 = 0;
        m_n0C = 0;
        m_n10 = 0;
        m_n14 = 0;
    }
};

struct CExoArrayList {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);

    CExoArrayList(int32_t nSize = 0) {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
        if (nSize > 0) {
            Allocate(nSize);
        }
    }
    ~CExoArrayList();
};

struct CBase {
    void* m_p04;
    CVector m_v08;
    CQuat m_q14;
    float m_f24;
    uint8_t m_b28;
    char m_pad29[3];
    CSub2C m_sub2C;
    int32_t m_n34;
    int32_t m_n38;
    int32_t m_n3C;
    int32_t m_n40;

    virtual ~CBase();

    CBase(void* pArg) {
        m_p04 = pArg;
        m_f24 = 1.0f;
        m_b28 = 0;
        m_n34 = 0;
        m_n38 = 0;
        m_n3C = 0;
        m_n40 = 0;
        g_nCount++;
    }
};

struct CDerived : public CBase {
    CVector m_v44;
    float m_f50;
    float m_f54;
    float m_f58;
    CVector m_v5C;
    float m_f68;
    float m_f6C;
    float m_f70;
    float m_f74;
    float m_f78;
    float m_f7C;
    float m_f80;
    float m_f84;
    float m_f88;
    float m_f8C;
    float m_f90;
    float m_f94;
    CSub98 m_sub98;
    int32_t m_nB0;
    int32_t m_nB4;
    CExoArrayList m_arrB8;

    CDerived(void* pArg);
};

CDerived::CDerived(void* pArg) : CBase(pArg) {
    m_f54 = 0.0f;
    m_f70 = 0.0f;
    m_f74 = 0.0f;
    m_f50 = 0.0f;
    m_f80 = 0.0f;
    m_f84 = 0.0f;
    m_f88 = 0.0f;
    m_f8C = 0.0f;
    m_f78 = 0.0f;
    m_f94 = 0.0f;
    m_f6C = 0.0f;
    m_f7C = 1.0f;
    m_f90 = 1.0f;
    m_f58 = -1.0f;
    m_f68 = 1.0f;
}

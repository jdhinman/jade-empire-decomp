// Function: je_render_005dee50
// Address:  0x005dee50 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:34:05.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dee50
/*
 * Notes:
 * This 2-argument constructor initializes a 0x70-byte renderer camera or particle/orbit controller derived from CBaseCam. CBaseCam holds an embedded dynamic list at +0x04 and an identifier/owner parameter at +0x10. After attaching its CNodeLink (+0x14) to pNode and invoking InitNode(pNode), it copies pNode->GetWorldPos() (virtual +0xac) into m_vPos18 (+0x18), initializes m_vDir24 (+0x24) to the unit Z vector (0, 0, 1), and sets default physical/angular parameters: m_fField30 = 8.0f, m_fField38 = 1.0f, m_fField44 = 45.0f (FOV/angle), m_fField54 = 360.0f, m_fField60 = 360.0f, and m_fField6C = 10.0f, zeroing the remaining float slots.
 */

typedef int int32_t;

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CNode {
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
    virtual Vector GetWorldPos();
};

struct CNodeLink {
    CNode* m_pNode;

    CNodeLink() : m_pNode(0) {}
    ~CNodeLink();

    void Attach(CNode* pNode);
};

struct CSubList {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CSubList() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }
};

struct CBaseCam {
    CSubList m_list04;
    int32_t m_nField10;

    CBaseCam(int32_t a1) : m_nField10(a1) {}

    virtual ~CBaseCam();
};

struct CCamera : public CBaseCam {
    CNodeLink m_link14;
    Vector m_vPos18;
    Vector m_vDir24;
    float m_fField30;
    float m_fField34;
    float m_fField38;
    float m_fField3C;
    float m_fField40;
    float m_fField44;
    float m_fField48;
    float m_fField4C;
    float m_fField50;
    float m_fField54;
    float m_fField58;
    float m_fField5C;
    float m_fField60;
    float m_fField64;
    float m_fField68;
    float m_fField6C;

    void InitNode(CNode* pNode);
    CCamera(int32_t a1, CNode* pNode);
};

CCamera::CCamera(int32_t a1, CNode* pNode) : CBaseCam(a1) {
    InitNode(pNode);
    m_link14.Attach(pNode);
    m_vPos18 = pNode->GetWorldPos();
    m_vDir24 = Vector(0.0f, 0.0f, 1.0f);
    m_fField3C = 0.0f;
    m_fField40 = 0.0f;
    m_fField48 = 0.0f;
    m_fField34 = 0.0f;
    m_fField50 = 0.0f;
    m_fField4C = 0.0f;
    m_fField5C = 0.0f;
    m_fField58 = 0.0f;
    m_fField68 = 0.0f;
    m_fField64 = 0.0f;
    m_fField54 = 360.0f;
    m_fField60 = 360.0f;
    m_fField38 = 1.0f;
    m_fField30 = 8.0f;
    m_fField44 = 45.0f;
    m_fField6C = 10.0f;
}

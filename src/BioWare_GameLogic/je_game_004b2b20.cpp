// Function: je_game_004b2b20
// Address:  0x004b2b20 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:09:55.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2b20
/*
 * Notes:
 * Constructor for a multiple-inheritance game object class deriving from both the 0x40-byte CGameObjectBase (+0x00) and a secondary polymorphic interface (+0x40). It installs both derived vtable pointers and initializes embedded subobjects at +0x44 (0x14 B), +0x58 (0x154 B), +0x1B0 (a CExoString followed by -1 and 1), +0x1D0 (3 zeroed dwords), +0x1DC (0x40 B AI/behavior subobject), +0x21C (3 zeroed dwords), and two dynamic array lists at +0x22C and +0x238. In the constructor body it calls base initialization (0x004D8120), queries vtable slot +0x7C and sets its +0x04 flag to 1 if non-null, and clears scalar fields at +0x248, +0x24C, +0x1AC, and +0x1C8. Modders inspecting game object instances in memory can use this exact field map up to +0x250.
 */

typedef int int32_t;

struct CSub7C {
    int32_t m_n00;
    int32_t m_n04;
};

struct CGameObjectBase {
    char m_pad0[0x3c];

    CGameObjectBase();
    virtual ~CGameObjectBase();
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
    virtual CSub7C* GetSub7C();

    void Init();
};

struct CInterfaceBase {
    CInterfaceBase() {}
    virtual ~CInterfaceBase();
};

struct CSub44 {
    char m_pad[0x14];
    CSub44();
    ~CSub44();
};

struct CSub58 {
    char m_pad[0x154];
    CSub58();
    ~CSub58();
};

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
};

struct CSub1B0 {
    CExoString m_sName;
    int32_t m_n0C;
    int32_t m_n10;
    int32_t m_n14;

    CSub1B0() : m_n0C(-1), m_n10(1) {}
};

struct CSub1D0 {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CSub1D0() : m_a(0), m_b(0), m_c(0) {}
};

struct CSub1DC {
    char m_pad[0x40];
    CSub1DC();
    ~CSub1DC();
};

struct CExoList {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    CExoList() : m_pData(0), m_nCount(0), m_nAlloc(0) {}
    ~CExoList();
};

struct CItemObject : public CGameObjectBase, public CInterfaceBase {
    CSub44 m_sub44;
    CSub58 m_sub58;
    int32_t m_n1AC;
    CSub1B0 m_sub1B0;
    int32_t m_n1C8;
    int32_t m_n1CC;
    CSub1D0 m_sub1D0;
    CSub1DC m_sub1DC;
    CSub1D0 m_sub21C;
    int32_t m_n228;
    CExoList m_list22C;
    CExoList m_list238;
    int32_t m_n244;
    int32_t m_n248;
    int32_t m_n24C;

    CItemObject();
    virtual ~CItemObject();
};

CItemObject::CItemObject() {
    Init();
    CGameObjectBase* pBase = this;
    if (pBase->GetSub7C() != 0) {
        pBase->GetSub7C()->m_n04 = 1;
    }
    m_n248 = 0;
    m_n24C = 0;
    m_n1AC = 0;
    m_n1C8 = 0;
}

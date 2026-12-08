// Function: je_crt_0058eb00
// Address:  0x0058eb00 (1160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:39:52.028Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058eb00
/*
 * Notes:
 * Complete-object destructor of the large polymorphic UI panel sub_0058eb00 (Engine_Runtime_CRT.cpp). Layout: polymorphic base with vptr at +0, then ~30 composed widget members; the targeted list is CExoArrayList<ElemType*> at +0x898 (m_nNum), +0x89c (m_nAlloc), +0x8a0 (m_pElement). The dtor caches the element count in a callee-saved register, iterates i in [0,count) and deletes each heap element: each element is an ElemType whose base (0x2f8 bytes) and member subobject have their own destructors, plus a scalar deleting-destructor call. After the loop it resets m_nNum to 0 (unconditional store, pinned by a reference alias so scheduling matches the original build), then releases the polymorphic object pointer at +0x24bc through its virtual scalar deleting destructor (delete flag 1) and nulls it, then executes the compiler-generated chain of implicit member destructors with EH state bytes descending from 0x32 to 0x0 plus -1 for the base. CExoArrayList::operator[] carries the engine assert g_pAssertSystem->logger->Report(0x72b, file, 0), which is why the loop body tests i<0 and i>=m_nNum before indexing.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct ElemBase {
    uint8_t pad[0x2f8];
    ~ElemBase();
};

struct ElemMember {
    uint32_t field0;
    ~ElemMember();
};

struct ElemType : public ElemBase {
    ElemMember m_member;
};

struct PolyElem {
    virtual ~PolyElem();
};

struct PolyObj {
    virtual ~PolyObj();
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nAlloc;
    T *m_pElement;

    ~CExoArrayList() {
        if (m_pElement) {
            delete[] m_pElement;
        }
    }

    T &operator[](int32_t idx) {
        if (idx < 0 || idx >= m_nNum) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pElement[idx];
    }
};

struct WidgetSub0 {
    uint8_t pad[0x98];
    ~WidgetSub0();
};

struct WidgetSub1 {
    uint8_t pad[0xc4];
    ~WidgetSub1();
};

struct WidgetSub2 {
    uint8_t pad[0x94];
    ~WidgetSub2();
};

struct WidgetTypeA : public WidgetSub0 {
    WidgetSub1 m_sub1;
    WidgetSub2 m_sub2;
};

struct WidgetTypeB {
    uint8_t pad[0x2c4];
    ~WidgetTypeB();
};

struct BasePanel {
    uint8_t pad[0xd4];
    virtual ~BasePanel();
};

struct sub_0058eb00 : public BasePanel {
    WidgetTypeA m_w01;
    WidgetTypeA m_w02;
    WidgetTypeA m_w03;
    WidgetTypeA m_w04;
    CExoArrayList<ElemType *> m_list0;
    CExoArrayList<PolyElem> m_list1;
    CExoArrayList<int32_t> m_list2;
    CExoArrayList<PolyElem> m_list3;
    WidgetTypeA m_w05;
    WidgetTypeA m_w06;
    WidgetTypeA m_w07;
    WidgetTypeB m_b01;
    WidgetTypeB m_b02;
    WidgetTypeB m_b03;
    uint32_t m_field16e4;
    WidgetTypeA m_w08;
    uint32_t m_field18d8;
    WidgetTypeA m_w09;
    WidgetTypeA m_w10;
    WidgetTypeA m_w11;
    WidgetTypeA m_w12;
    WidgetTypeA m_w13;
    WidgetTypeA m_w14;
    uint8_t m_pad247c[0x40];
    PolyObj *m_pObj;

    virtual ~sub_0058eb00();
};

sub_0058eb00::~sub_0058eb00() {
    int32_t count = m_list0.m_nNum;
    for (int32_t i = 0; i < count; ++i) {
        delete m_list0[i];
    }
    {
        int32_t& n = m_list0.m_nNum;
        n = 0;
    }
    delete m_pObj;
    m_pObj = 0;
}

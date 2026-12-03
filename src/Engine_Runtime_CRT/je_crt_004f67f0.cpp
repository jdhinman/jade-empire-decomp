// Function: je_crt_004f67f0
// Address:  0x004f67f0 (283 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:46:15.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f67f0
/*
 * Notes:
 * ### Overview
 * `sub_004f67f0` is the constructor of a `CGameObjectBase`-derived game entity (`CDerivedObj`, base size `0x40` initialized by `sub_004d8030`, total size at least `0x3B0` bytes). It constructs seven embedded subobjects, invokes base initialization (`sub_004d8120`), resets a state field on the object returned by virtual slot `+0x7C`, and initializes default numeric fields.
 * 
 * ### Class Layout
 * - `0x0000..0x003F`: `CGameObjectBase` (constructed by `sub_004d8030`, virtual `GetSub7C()` at vtable `+0x7C`).
 * - `0x0040..0x0067`: `CMem040` (`sub_004e26c0`, trivial destructor).
 * - `0x0068..0x0187`: `CMem068` (`sub_004d8fa0`, non-trivial destructor, EH `trylevel 1`).
 * - `0x0188..0x02EF`: `CMem188` (`sub_004e3500`, non-trivial destructor, EH `trylevel 2`).
 * - `0x02F0..0x02FF`: Inlined 4-dword subobject zeroed except `+0x2FC` loaded from a global.
 * - `0x030C..0x0367`: `CMem30C` (`sub_006763c0`, audio/emitter subobject, non-trivial destructor).
 * - `0x0368..0x0377`: Inlined 4-dword subobject with non-trivial destructor (`trylevel 4`), zeroed except `+0x374` loaded from a global.
 * - `0x038C..0x039B`: `CMem38C` (`sub_00653480`, non-trivial destructor, `trylevel 5`).
 * - Scalar defaults: `m_n300 = 0`, `m_n388 = 0`, `m_n39C = 0`, `m_n3A0 = 0`, `m_n380 = 0`, `m_n3A8 = -1`, `m_n3AC = -1`, `m_n378 = -1`, `m_f3A4 = 1.0f` (`0x3f800000`).
 * 
 * ### Modding Notes
 * - `m_f3A4` defaults to `1.0f` (a scale/rate multiplier) while `m_n378`, `m_n3A8`, and `m_n3AC` default to `-1` (invalid index/handle sentinels).
 */

#include "je_common.h"

extern int32_t g_nVal1;
extern int32_t g_nVal2;

struct CSub7C {
    int32_t m_n00;
    int32_t m_n04;
};

class CGameObjectBase {
public:
    uint8_t m_pad04[0x3c];

    CGameObjectBase();
    virtual ~CGameObjectBase();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual CSub7C* GetSub7C();

    void Init();
};

struct CMem040 {
    uint8_t m_data[0x28];
    CMem040();
};

struct CMem068 {
    uint8_t m_data[0x120];
    CMem068();
    ~CMem068();
};

struct CMem188 {
    uint8_t m_data[0x168];
    CMem188();
    ~CMem188();
};

struct CMem2F0 {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;
    int32_t m_d;
    CMem2F0() : m_a(0), m_b(0), m_c(0), m_d(g_nVal1) {}
};

struct CMem30C {
    uint8_t m_data[0x5c];
    CMem30C();
    ~CMem30C();
};

struct CMem368 {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;
    int32_t m_d;
    CMem368() : m_a(0), m_b(0), m_c(0), m_d(g_nVal2) {}
    ~CMem368();
};

struct CMem38C {
    uint8_t m_data[0x10];
    CMem38C();
    ~CMem38C();
};

class CDerivedObj : public CGameObjectBase {
public:
    CMem040 m_040;
    CMem068 m_068;
    CMem188 m_188;
    CMem2F0 m_2F0;
    int32_t m_n300;
    int32_t m_n304;
    int32_t m_n308;
    CMem30C m_30C;
    CMem368 m_368;
    int32_t m_n378;
    int32_t m_n37C;
    int32_t m_n380;
    int32_t m_n384;
    int32_t m_n388;
    CMem38C m_38C;
    int32_t m_n39C;
    int32_t m_n3A0;
    float m_f3A4;
    int32_t m_n3A8;
    int32_t m_n3AC;

    CDerivedObj();
};

CDerivedObj::CDerivedObj() {
    Init();
    m_n300 = 0;
    m_n388 = 0;
    CGameObjectBase* pBase = this;
    if (pBase->GetSub7C()) {
        pBase->GetSub7C()->m_n04 = 0;
    }
    m_n39C = 0;
    m_n3A0 = 0;
    m_n380 = 0;
    m_n3A8 = -1;
    m_n3AC = -1;
    m_n378 = -1;
    m_f3A4 = 1.0f;
}

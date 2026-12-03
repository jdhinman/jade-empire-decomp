// Function: je_crt_00512f50
// Address:  0x00512f50 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:55:52.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512f50
/*
 * Notes:
 * Non-virtual destructor for a registered engine/UI object inheriting from a 0x0c-byte CBaseObj. On entry (SEH state 5), it checks the registration flag at this+0x128; if non-zero, it invokes the cdecl UnregisterObject(this) helper and clears this+0x128 to 0. Next, it calls Cleanup() to release internal state. The compiler-generated epilogue then unwinds five embedded member subobjects in reverse declaration order across SEH states 4 down to 0: +0xa0 (0x88 bytes), +0x94 (0x0c bytes), +0x24 (0x70 bytes), +0x18 (0x0c bytes), and +0x0c (0x0c bytes). Finally, it transitions to SEH state -1 and calls the base CBaseObj destructor before restoring FS:[0].
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CBaseObj {
public:
    ~CBaseObj();
    uint8_t m_pad00[0x0c];
};

class CSub0C {
public:
    ~CSub0C();
    uint8_t m_pad00[0x0c];
};

class CSub70 {
public:
    ~CSub70();
    uint8_t m_pad00[0x70];
};

class CSub88 {
public:
    ~CSub88();
    uint8_t m_pad00[0x88];
};

class CRegisteredObj;
extern void __cdecl UnregisterObject(CRegisteredObj* pObj);

class CRegisteredObj : public CBaseObj {
public:
    CSub0C m_sub0C;
    CSub0C m_sub18;
    CSub70 m_sub24;
    CSub0C m_sub94;
    CSub88 m_subA0;
    int32_t m_bRegistered128;

    void Cleanup();
    ~CRegisteredObj();
};

CRegisteredObj::~CRegisteredObj() {
    if (m_bRegistered128 != 0) {
        UnregisterObject(this);
        m_bRegistered128 = 0;
    }
    Cleanup();
}

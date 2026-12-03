// Function: je_game_0041c000
// Address:  0x0041c000 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:18:19.031Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041c000
/*
 * Notes:
 * CGameDerived::~CGameDerived is the virtual destructor for a derived game object inheriting from CGameBase. It installs an EH frame at state 0 and restores its vtable pointer, then performs three teardown steps: (1) if the object pointer at +0x38 (m_pObj38) is non-null, it invokes virtual slot +0x54 (Remove) passing the 32-bit handle stored at +0x1a4; (2) if the owned non-polymorphic helper at +0x1fc (m_pSub1FC) is non-null, it invokes its destructor, frees the memory with operator delete, and clears the pointer to null; (3) if the manager pointer at +0x28 (m_pMgr28) is non-null, it unregisters event/callback identifier 0x1070. Finally, it resets the EH state to -1 and invokes the base destructor CGameBase::~CGameBase. Modders subclassing or hooking teardown of this object should preserve the 0x1070 unregistration to prevent dangling listener callbacks.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CMgr28 {
public:
    void Unregister(int32_t id);
};

class CObj38 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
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
    virtual void Remove(uint32_t val);
};

class CSub1FC {
public:
    ~CSub1FC();
};

class CGameBase {
public:
    virtual ~CGameBase();
    uint8_t m_pad04[0x24];
    CMgr28* m_pMgr28;
    uint8_t m_pad2C[0x0c];
    CObj38* m_pObj38;
    uint8_t m_pad3C[0x168];
    uint32_t m_val1A4;
    uint8_t m_pad1A8[0x54];
    CSub1FC* m_pSub1FC;
};

class CGameDerived : public CGameBase {
public:
    virtual ~CGameDerived();
};

CGameDerived::~CGameDerived() {
    if (m_pObj38) {
        m_pObj38->Remove(m_val1A4);
    }
    if (m_pSub1FC) {
        delete m_pSub1FC;
        m_pSub1FC = 0;
    }
    if (m_pMgr28) {
        m_pMgr28->Unregister(0x1070);
    }
}

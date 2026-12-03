// Function: je_render_005ff670
// Address:  0x005ff670 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:13:53.873Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff670
/*
 * Notes:
 * CRenderDevice::~CRenderDevice is the virtual destructor for the renderer device class derived from CRenderBase. It installs an EH frame at state 0, sets its vtable pointer, and tears down renderer subsystems in sequence: invoking three global cleanup helpers (ShutdownA/B/C), setting a global teardown flag to 1, calling two additional subsystem shutdown helpers (ShutdownD/E), clearing a global counter to 0, and freeing a global heap buffer (g_pBuf) via operator delete if non-null before nulling the pointer. It then invokes two final global cleanup calls (the second taking argument 1) and resets display gamma via a virtual call to vtable slot +0x24 with (1.0f, 0) through an inline helper before restoring the CRenderBase vtable pointer. Modders hooking renderer shutdown or custom display/gamma restoration should note that gamma is reset to 1.0f as the last virtual action before base-class teardown.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

extern void ShutdownA();
extern void ShutdownB();
extern void ShutdownC();
extern void ShutdownD();
extern void ShutdownE();
extern void ShutdownF();
extern void ShutdownG(int32_t flag);

extern int32_t g_nState;
extern int32_t g_nCount;
extern void* g_pBuf;

class CRenderBase {
public:
    virtual ~CRenderBase() {}
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void SetGamma(float fVal, int32_t flag);
};

class CRenderDevice : public CRenderBase {
public:
    virtual ~CRenderDevice();
    void ResetGamma() {
        SetGamma(1.0f, 0);
    }
};

CRenderDevice::~CRenderDevice() {
    ShutdownA();
    ShutdownB();
    ShutdownC();
    g_nState = 1;
    ShutdownD();
    ShutdownE();
    g_nCount = 0;
    if (g_pBuf) {
        operator delete(g_pBuf);
    }
    g_pBuf = 0;
    ShutdownF();
    ShutdownG(1);
    ResetGamma();
}

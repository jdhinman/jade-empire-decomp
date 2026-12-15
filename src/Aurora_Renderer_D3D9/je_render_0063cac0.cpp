// Function: je_render_0063cac0
// Address:  0x0063cac0 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:05:54.048Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063cac0
/*
 * Notes:
 * CAuroraEmitterDefinition::CreateEmitter() is the particle emitter factory method in Aurora_Renderer_D3D9.cpp that instantiates a concrete CAuroraEmitter subclass based on the ASCII update mode string stored in the emitter definition node.
 * 
 * Key structures and offsets:
 * - CAuroraEmitterDefinition: +0x5C char m_szUpdate[] (emitter update mode name, e.g. "Fountain", "Explosion", "Single", or fallback "Lightning").
 * - CAuroraEmitter (0x248 bytes): uses multiple inheritance with primary base CAuroraNodeBase at +0x00 (vtable slot 47 / +0xBC is InitializeEmitter()) and secondary base CAuroraRenderInterface at +0x44; contains an integer state/timer field at +0x134.
 * - CAuroraEmitterFountain, CAuroraEmitterExplosion, and CAuroraEmitterSingle are each 0x248 bytes; CAuroraEmitterLightning extends CAuroraEmitter to 0x2B0 bytes (+0x68 bytes).
 * 
 * Algorithm and side effects:
 * 1. Compares m_szUpdate against "Fountain", "Explosion", and "Single" in order using strcmp.
 * 2. Allocates and constructs the matching emitter subclass via operator new under four distinct MSVC SEH unwind states (0..3): Fountain (inlined constructor calling CAuroraEmitter(this), setting primary/secondary vtables at +0x00/+0x44, and zeroing +0x134), Explosion, Single, or default Lightning.
 * 3. Calls pEmitter->InitializeEmitter() through vtable offset +0xBC and returns the newly initialized CAuroraEmitter*.
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /Oi /EHsc), strcmp against constant literals compiles to inline repz cmpsb loops with exact null-terminated lengths (9, 10, 7). The inlined Fountain constructor preserves esi across initialization, whereas the three out-of-line subclasses share the null-check and esi assignment tail.
 */

#include <string.h>

class CAuroraEmitterDefinition;

class CAuroraNodeBase {
public:
    virtual void VNode00();
    virtual void VNode01();
    virtual void VNode02();
    virtual void VNode03();
    virtual void VNode04();
    virtual void VNode05();
    virtual void VNode06();
    virtual void VNode07();
    virtual void VNode08();
    virtual void VNode09();
    virtual void VNode10();
    virtual void VNode11();
    virtual void VNode12();
    virtual void VNode13();
    virtual void VNode14();
    virtual void VNode15();
    virtual void VNode16();
    virtual void VNode17();
    virtual void VNode18();
    virtual void VNode19();
    virtual void VNode20();
    virtual void VNode21();
    virtual void VNode22();
    virtual void VNode23();
    virtual void VNode24();
    virtual void VNode25();
    virtual void VNode26();
    virtual void VNode27();
    virtual void VNode28();
    virtual void VNode29();
    virtual void VNode30();
    virtual void VNode31();
    virtual void VNode32();
    virtual void VNode33();
    virtual void VNode34();
    virtual void VNode35();
    virtual void VNode36();
    virtual void VNode37();
    virtual void VNode38();
    virtual void VNode39();
    virtual void VNode40();
    virtual void VNode41();
    virtual void VNode42();
    virtual void VNode43();
    virtual void VNode44();
    virtual void VNode45();
    virtual void VNode46();
    virtual void InitializeEmitter();

    unsigned char m_padNode[0x40];
};

class CAuroraRenderInterface {
public:
    virtual void VRender00();
};

class CAuroraEmitter : public CAuroraNodeBase, public CAuroraRenderInterface {
public:
    unsigned char m_pad48[0xec];
    int m_nState;
    unsigned char m_pad138[0x110];

    CAuroraEmitter(CAuroraEmitterDefinition* pDef);
};

class CAuroraEmitterFountain : public CAuroraEmitter {
public:
    CAuroraEmitterFountain(CAuroraEmitterDefinition* pDef) : CAuroraEmitter(pDef) {
        m_nState = 0;
    }

    virtual void VNode00();
    virtual void VRender00();
};

class CAuroraEmitterExplosion : public CAuroraEmitter {
public:
    CAuroraEmitterExplosion(CAuroraEmitterDefinition* pDef);
};

class CAuroraEmitterSingle : public CAuroraEmitter {
public:
    CAuroraEmitterSingle(CAuroraEmitterDefinition* pDef);
};

class CAuroraEmitterLightning : public CAuroraEmitter {
public:
    unsigned char m_pad248[0x68];

    CAuroraEmitterLightning(CAuroraEmitterDefinition* pDef);
};

class CAuroraEmitterDefinition {
public:
    unsigned char m_pad00[0x5c];
    char m_szUpdate[32];

    CAuroraEmitter* CreateEmitter();
};

CAuroraEmitter* CAuroraEmitterDefinition::CreateEmitter() {
    CAuroraEmitter* pEmitter;

    if (strcmp(m_szUpdate, "Fountain") == 0) {
        pEmitter = new CAuroraEmitterFountain(this);
    } else if (strcmp(m_szUpdate, "Explosion") == 0) {
        pEmitter = new CAuroraEmitterExplosion(this);
    } else if (strcmp(m_szUpdate, "Single") == 0) {
        pEmitter = new CAuroraEmitterSingle(this);
    } else {
        pEmitter = new CAuroraEmitterLightning(this);
    }

    pEmitter->InitializeEmitter();
    return pEmitter;
}

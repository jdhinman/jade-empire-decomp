// Function: je_render_0063c970
// Address:  0x0063c970 (336 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:05:43.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063c970
/*
 * Notes:
 * CAuroraParticleNode::InitializeParticleSystem (BioWare Aurora D3D9 renderer particle system node initializer, Aurora_Renderer_D3D9.cpp).
 * 
 * Role & Struct Layout:
 * Initializes a particle system render node (__thiscall, 0 stack args, this in ECX). Key node fields: m_pModelData (+0x04, with emitter count at +0x48), m_pUpdateManager (+0x38), m_fAlpha (+0xc0), m_fDuration (+0x110), m_fNextUpdateTime (+0x12c), m_nUpdateHandle (+0x234), four auxiliary dynamic arrays (+0x260, +0x26c, +0x278, +0x284), and two emitter pointer/state arrays (+0x290, +0x29c).
 * 
 * Algorithm & Side Effects:
 * 1. Calls BaseInitialize() (0x63a700) and resets m_fAlpha (+0xc0) to 1.0f.
 * 2. If m_pUpdateManager (+0x38) is non-NULL, registers AuroraParticleUpdateCallback (0x63a0e0) via vtable+0x6c with priority 8, user data `this`, interval 10.0f, and active flag 1, storing the handle at +0x234.
 * 3. Sizes m_Emitters (+0x290) and m_EmitterState (+0x29c) to m_pModelData->m_nEmitterCount (+0x48) and resets the four auxiliary arrays (+0x260..+0x284) to size 0.
 * 4. Sets m_fNextUpdateTime (+0x12c) = m_fDuration (+0x110) + 1.0f.
 * 5. Loops i = 0 .. m_nEmitterCount - 1, allocating each 0x2b0-byte CAuroraEmitter(m_pModelData) (SEH-protected `new`, ctor 0x63c570) into m_Emitters[i] and invoking CAuroraEmitter::Initialize() (0x63c7d0).
 */

class CModelData {
public:
    unsigned char m_pad00[0x48];
    int m_nEmitterCount;
};

class CAuroraEmitter {
public:
    unsigned char m_pad00[0x2b0];
    CAuroraEmitter(CModelData* pModelData);
    void Initialize();
};

class CUpdateManager {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual int RegisterCallback(void (*pCallback)(), int nPriority, void* pUserData, float fInterval, int bActive);
};

class CEmitterPtrArray {
public:
    CAuroraEmitter** m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
};

class CFloatArray {
public:
    float* m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
};

extern void AuroraParticleUpdateCallback();

class CAuroraParticleNode {
public:
    unsigned char m_pad00[0x04];
    CModelData* m_pModelData;           // +0x04
    unsigned char m_pad08[0x30];
    CUpdateManager* m_pUpdateManager;   // +0x38
    unsigned char m_pad3C[0x84];
    float m_fAlpha;                     // +0xc0
    unsigned char m_padC4[0x4c];
    float m_fDuration;                  // +0x110
    unsigned char m_pad114[0x18];
    float m_fNextUpdateTime;            // +0x12c
    unsigned char m_pad130[0x104];
    int m_nUpdateHandle;                // +0x234
    unsigned char m_pad238[0x28];
    CFloatArray m_Array260;             // +0x260
    CFloatArray m_Array26C;             // +0x26c
    CFloatArray m_Array278;             // +0x278
    CFloatArray m_Array284;             // +0x284
    CEmitterPtrArray m_Emitters;        // +0x290
    CEmitterPtrArray m_EmitterState;    // +0x29c

    void BaseInitialize();
    void InitializeParticleSystem();
};

void CAuroraParticleNode::InitializeParticleSystem() {
    BaseInitialize();
    m_fAlpha = 1.0f;
    if (m_pUpdateManager != 0) {
        m_nUpdateHandle = m_pUpdateManager->RegisterCallback(AuroraParticleUpdateCallback, 8, this, 10.0f, 1);
    }

    CModelData* pModelData = m_pModelData;
    m_Emitters.SetSize(pModelData->m_nEmitterCount);
    m_EmitterState.SetSize(pModelData->m_nEmitterCount);

    m_Array260.SetSize(0);
    m_Array26C.SetSize(0);
    m_Array278.SetSize(0);
    m_Array284.SetSize(0);

    m_fNextUpdateTime = m_fDuration + 1.0f;

    for (int i = 0; i < pModelData->m_nEmitterCount; i++) {
        m_Emitters.m_pElements[i] = new CAuroraEmitter(m_pModelData);
        m_Emitters.m_pElements[i]->Initialize();
    }
}

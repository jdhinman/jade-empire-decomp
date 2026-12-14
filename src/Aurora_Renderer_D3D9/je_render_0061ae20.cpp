// Function: je_render_0061ae20
// Address:  0x0061ae20 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:11:19.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061ae20
/*
 * Notes:
 * CAuroraFlipbookAnimator::Update (0x0061ae20, Aurora_Renderer_D3D9.cpp) advances a flipbook (sprite-sheet grid) animated texture controller once per rendered frame based on clamped elapsed time and configured frames-per-second.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CAuroraFlipbookAnimator* (ECX); takes no stack arguments and returns void.
 * 
 * Struct Offsets and Algorithm:
 * 1. Guards against redundant updates within the same frame or after completion by checking m_nLastFrameStamp (+0x8) == g_nCurrentFrameStamp (0x0076ec5c) and m_bFinished (+0x45) != 0.
 * 2. Records m_nLastFrameStamp = g_nCurrentFrameStamp, clamps g_fFrameDeltaTime (0x0075ecd0) to g_fMaxFrameDelta (0x0070cbcc), multiplies by g_fGlobalTimeScale (0x0075f32c), and accumulates into m_fElapsedTime (+0x40).
 * 3. Compares m_fElapsedTime against 1.0f / m_fFramesPerSecond (+0x38); if not exceeded, returns.
 * 4. Resets m_fElapsedTime to 0.0f, computes total frames as m_pTexture->GetGridRows() (vtable +0x7c) * m_pTexture->GetGridColumns() (vtable +0x78) on m_pTexture (+0x4), and advances m_nCurrentFrame (+0x3c) modulo total frames.
 * 5. If the frame wrapped to 0 and m_bLoop (+0x44) is 0, marks m_bFinished = 1 and returns; otherwise calls virtual m_pTexture->SetActiveFrame(m_nCurrentFrame) (vtable +0xd0).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits fcomp + fnstsw ax + test ah, 0x5 + jp for the min clamp, fcompp + test ah, 0x41 + jne for the > threshold check, and allocates a 4-byte stack slot (push ecx) to spill m_pTexture across the two virtual grid queries.
 */

#include "je_common.h"

extern uint32_t g_nCurrentFrameStamp;
extern float g_fFrameDeltaTime;
extern float g_fMaxFrameDelta;
extern float g_fGlobalTimeScale;

class CAuroraFlipbookTexture {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29();
    virtual int GetGridColumns();
    virtual int GetGridRows();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void SetActiveFrame(int nFrameIndex);
};

class CAuroraFlipbookAnimator {
public:
    uint32_t m_nHeader;
    CAuroraFlipbookTexture* m_pTexture;
    uint32_t m_nLastFrameStamp;
    unsigned char m_pad00c[0x2c];
    float m_fFramesPerSecond;
    int32_t m_nCurrentFrame;
    float m_fElapsedTime;
    uint8_t m_bLoop;
    uint8_t m_bFinished;

    void Update();
};

void CAuroraFlipbookAnimator::Update() {
    if (m_nLastFrameStamp == g_nCurrentFrameStamp || m_bFinished != 0) {
        return;
    }

    m_nLastFrameStamp = g_nCurrentFrameStamp;
    float fDelta = (g_fFrameDeltaTime < g_fMaxFrameDelta) ? g_fFrameDeltaTime : g_fMaxFrameDelta;
    m_fElapsedTime += fDelta * g_fGlobalTimeScale;

    if (m_fElapsedTime > 1.0f / m_fFramesPerSecond) {
        m_fElapsedTime = 0.0f;
        int nTotalFrames = m_pTexture->GetGridRows() * m_pTexture->GetGridColumns();
        m_nCurrentFrame = (m_nCurrentFrame + 1) % nTotalFrames;
        if (m_nCurrentFrame == 0 && m_bLoop == 0) {
            m_bFinished = 1;
            return;
        }
        m_pTexture->SetActiveFrame(m_nCurrentFrame);
    }
}

// Function: je_game_0048ce00
// Address:  0x0048ce00 (3529 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:17:08.655Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ce00
/*
 * Notes:
 * NWScript virtual machine command handler `CServerAIMaster::ExecuteCommandResetEnvironment(int nCommandId, int nNumParams)` (BioWare_GameLogic.cpp, VA 0x0048ce00, 3,529 bytes) smoothly transitions the active client area's rendering environment back to the room-default atmosphere parameters for the room currently containing the active camera.
 * 
 * Parameters & VM Stack:
 * - Pops a `float fDuration` (transition length in seconds, via `CVirtualMachine::StackPopFloat` at 0x694970) and an `int nInterpType` (interpolation mode, via `CVirtualMachine::StackPopInteger` at 0x6948f0) from `g_pAppManager->m_pVM` (`[0x76c924]+0x9c`). Returns `-100` (`0xffffff9c`) immediately on either pop failure.
 * - Queries `g_pAppManager->m_pClientExoApp->GetArea()->FindRoomAtPosition(&g_vActiveCameraPos)` (`[0x76c924]+0xa0` -> 0x4246d0 -> 0x4ad620 using camera position global at 0x76c8e8). If no room matches (`-1`), returns `0`.
 * 
 * Algorithm & Key Struct Offsets (`CAreaRoom` returned by `CClientArea::GetRoom` at 0x40eeb0; `CAurAreaEnvironment*` at `CClientArea+0x1c8`):
 * - Compares 30 environment properties between the active `CAurAreaEnvironment` / scene globals and the room's baseline fields, spawning and starting (`CEnvTransition::Start` at 0x455ce0) a heap-allocated `CEnvVectorTransition` (0x44 bytes, ctor 0x455c20, IDs `0x64..0x68`) or `CEnvFloatTransition` (0x2c bytes, ctor 0x455bb0, IDs `1..25`) whenever a property differs:
 *   - Ambient color (`+0x68`, vtable `+0x0c`, ID `0x64`), fog near/far (`+0x60/+0x64`, vtable `+0x38`, IDs `1..2`), bloom and haze intensities (`+0xe0/+0x98`, vtables `+0xb4/+0xb0`, IDs `3..4`), and haze range (`+0x9c/+0xa0`, vtable `+0xac`, ID `0x65`).
 *   - Five 4-float color-balance / lighting groups (`+0x114..0x120` via `+0x98` IDs `5..8`, `+0x124..0x130` via `+0x9c` IDs `9..12`, `+0x104..0x110` via `+0xa0` IDs `13..16`, `+0xe4..0xf0` and `+0xf4..0x100` both queried via `+0xa8` IDs `17..24`).
 *   - Sun color/intensity (`+0x88/+0x84` vs `GetSky()->GetSunLight` at 0x5d4c20, IDs `0x66` and `25`), global scene ambient (`+0x78` vs 0x5eb1f0, ID `0x67`), and post-process bloom range (`+0x15c/+0x158` vs 0x5eb2c0, ID `0x68`, notably passing the retained `vTarget` vector).
 * 
 * Modding & Codegen Notes:
 * - Modders overriding per-room lighting or post-processing can hook the 30 `CAreaRoom` baseline offsets or intercept `CEnvTransition::Start` (0x455ce0) to filter or rescale transition IDs `1..25` and `0x64..0x68`.
 * - MSVC 7.1 `/EHsc` emits 30 sequential SEH states (`0..0x1d`) for the 30 `new` expressions, using an inline `CClientArea::GetAreaEnv()` accessor so `ecx` receives `m_pAreaEnv` directly without extra `mov ecx, eax` register moves, and split `StackPop` `if` checks to keep the `-100` early-return epilogue inline.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

int operator==(const Vector& a, const Vector& b);

class CVirtualMachine {
public:
    int StackPopInteger(int* pOut);
    int StackPopFloat(float* pOut);
};

class CAurSky {
public:
    static void GetSunLight(float* pfR, float* pfG, float* pfB, float* pfIntensity);
};

class CAurAreaEnvironment {
public:
    virtual void Pad00();
    virtual CAurSky* GetSky();                                                 // +0x04
    virtual void Pad08();
    virtual Vector GetAmbientColor();                                          // +0x0c
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1c();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2c();
    virtual void Pad30(); virtual void Pad34();
    virtual void GetFogDistances(float* pfNear, float* pfFar);                 // +0x38
    virtual void Pad3c();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4c();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58(); virtual void Pad5c();
    virtual void Pad60(); virtual void Pad64(); virtual void Pad68(); virtual void Pad6c();
    virtual void Pad70(); virtual void Pad74(); virtual void Pad78(); virtual void Pad7c();
    virtual void Pad80(); virtual void Pad84(); virtual void Pad88(); virtual void Pad8c();
    virtual void Pad90(); virtual void Pad94();
    virtual void GetColorBalanceA(float* p0, float* p1, float* p2, float* p3); // +0x98
    virtual void GetColorBalanceB(float* p0, float* p1, float* p2, float* p3); // +0x9c
    virtual void GetColorBalanceC(float* p0, float* p1, float* p2, float* p3); // +0xa0
    virtual void PadA4();
    virtual void GetColorBalanceD(float* p0, float* p1, float* p2, float* p3); // +0xa8
    virtual void GetHazeRange(float* pfMin, float* pfMax);                     // +0xac
    virtual float GetHazeIntensity();                                          // +0xb0
    virtual float GetBloomIntensity();                                         // +0xb4
};

struct CAreaRoom {
    int m_pad00[0x18];       // 0x00..0x5f
    float m_fFogNear;        // 0x60
    float m_fFogFar;         // 0x64
    Vector m_vAmbientColor;  // 0x68..0x73
    int m_pad74;             // 0x74
    Vector m_vGlobalAmbient; // 0x78..0x83
    float m_fSunIntensity;   // 0x84
    Vector m_vSunColor;      // 0x88..0x93
    int m_pad94;             // 0x94
    float m_fHazeIntensity;  // 0x98
    float m_fHazeMin;        // 0x9c
    float m_fHazeMax;        // 0xa0
    int m_padA4[0x0f];       // 0xa4..0xdf
    float m_fBloomIntensity; // 0xe0
    float m_fBalanceD0;      // 0xe4
    float m_fBalanceD1;      // 0xe8
    float m_fBalanceD2;      // 0xec
    float m_fBalanceD3;      // 0xf0
    float m_fBalanceE0;      // 0xf4
    float m_fBalanceE1;      // 0xf8
    float m_fBalanceE2;      // 0xfc
    float m_fBalanceE3;      // 0x100
    float m_fBalanceC0;      // 0x104
    float m_fBalanceC1;      // 0x108
    float m_fBalanceC2;      // 0x10c
    float m_fBalanceC3;      // 0x110
    float m_fBalanceA0;      // 0x114
    float m_fBalanceA1;      // 0x118
    float m_fBalanceA2;      // 0x11c
    float m_fBalanceA3;      // 0x120
    float m_fBalanceB0;      // 0x124
    float m_fBalanceB1;      // 0x128
    float m_fBalanceB2;      // 0x12c
    float m_fBalanceB3;      // 0x130
    int m_pad134[0x09];      // 0x134..0x157
    float m_fPostParamA;     // 0x158
    float m_fPostParamB;     // 0x15c
};

class CClientArea {
public:
    int m_pad00[0x72];               // 0x00..0x1c7
    CAurAreaEnvironment* m_pAreaEnv; // 0x1c8
    CAurAreaEnvironment* GetAreaEnv() { return m_pAreaEnv; }

    int FindRoomAtPosition(const Vector* pvPos);
    CAreaRoom* GetRoom(int nRoomIndex);
};

class CClientExoApp {
public:
    CClientArea* GetArea();
};

class CAppManager {
public:
    int m_pad00[0x27];             // 0x00..0x9b
    CVirtualMachine* m_pVM;        // 0x9c
    CClientExoApp* m_pClientExoApp;// 0xa0
};

class CEnvTransition {
public:
    void Start();
};

class CEnvFloatTransition : public CEnvTransition {
public:
    int m_data[11]; // 0x2c bytes
    CEnvFloatTransition(int nParamId, float fTarget, float fDuration, int nInterpType);
};

class CEnvVectorTransition : public CEnvTransition {
public:
    int m_data[17]; // 0x44 bytes
    CEnvVectorTransition(int nParamId, const Vector& vTarget, float fDuration, int nInterpType);
};

Vector GetSceneGlobalAmbient();
Vector GetSceneGlobalBloom();

extern CAppManager* g_pAppManager;
extern Vector g_vActiveCameraPos;

class CServerAIMaster {
public:
    int ExecuteCommandResetEnvironment(int nCommandId, int nNumParams);
};

int CServerAIMaster::ExecuteCommandResetEnvironment(int nCommandId, int nNumParams) {
    float fDuration;
    int nInterpType;
    float fCur1;
    float fCur2;
    float fCur3;
    float fCur4;
    float fTarget;
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    Vector vCurrent;
    Vector vTarget;
    if (!pVM->StackPopFloat(&fDuration)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nInterpType)) {
        return -100;
    }

    int nRoomIdx = g_pAppManager->m_pClientExoApp->GetArea()->FindRoomAtPosition(&g_vActiveCameraPos);
    if (nRoomIdx != -1) {
    CAreaRoom* pRoom = g_pAppManager->m_pClientExoApp->GetArea()->GetRoom(nRoomIdx);

    vTarget = pRoom->m_vAmbientColor;
    vCurrent = g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetAmbientColor();
    if (!(vTarget == vCurrent)) {
        (new CEnvVectorTransition(0x64, vTarget, fDuration, nInterpType))->Start();
    }

    fTarget = pRoom->m_fFogNear;
    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetFogDistances(&fCur1, &fCur2);
    if (fTarget != fCur1) {
        (new CEnvFloatTransition(1, fTarget, fDuration, nInterpType))->Start();
    }

    fTarget = pRoom->m_fFogFar;
    if (fTarget != fCur2) {
        (new CEnvFloatTransition(2, fTarget, fDuration, nInterpType))->Start();
    }

    fTarget = pRoom->m_fBloomIntensity;
    fCur1 = g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetBloomIntensity();
    if (fTarget != fCur1) {
        (new CEnvFloatTransition(3, fTarget, fDuration, nInterpType))->Start();
    }

    fTarget = pRoom->m_fHazeIntensity;
    fCur1 = g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetHazeIntensity();
    if (fTarget != fCur1) {
        (new CEnvFloatTransition(4, fTarget, fDuration, nInterpType))->Start();
    }

    vTarget.x = pRoom->m_fHazeMin;
    vTarget.y = pRoom->m_fHazeMax;
    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetHazeRange(&vCurrent.x, &vCurrent.y);
    if (vTarget.x != vCurrent.x || vTarget.y != vCurrent.y) {
        (new CEnvVectorTransition(0x65, vTarget, fDuration, nInterpType))->Start();
    }

    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetColorBalanceA(&fCur1, &fCur2, &fCur3, &fCur4);
    if (fCur1 != pRoom->m_fBalanceA0) {
        (new CEnvFloatTransition(5, pRoom->m_fBalanceA0, fDuration, nInterpType))->Start();
    }
    if (fCur2 != pRoom->m_fBalanceA1) {
        (new CEnvFloatTransition(6, pRoom->m_fBalanceA1, fDuration, nInterpType))->Start();
    }
    if (fCur3 != pRoom->m_fBalanceA2) {
        (new CEnvFloatTransition(7, pRoom->m_fBalanceA2, fDuration, nInterpType))->Start();
    }
    if (fCur4 != pRoom->m_fBalanceA3) {
        (new CEnvFloatTransition(8, pRoom->m_fBalanceA3, fDuration, nInterpType))->Start();
    }

    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetColorBalanceB(&fCur1, &fCur2, &fCur3, &fCur4);
    if (fCur1 != pRoom->m_fBalanceB0) {
        (new CEnvFloatTransition(9, pRoom->m_fBalanceB0, fDuration, nInterpType))->Start();
    }
    if (fCur2 != pRoom->m_fBalanceB1) {
        (new CEnvFloatTransition(10, pRoom->m_fBalanceB1, fDuration, nInterpType))->Start();
    }
    if (fCur3 != pRoom->m_fBalanceB2) {
        (new CEnvFloatTransition(11, pRoom->m_fBalanceB2, fDuration, nInterpType))->Start();
    }
    if (fCur4 != pRoom->m_fBalanceB3) {
        (new CEnvFloatTransition(12, pRoom->m_fBalanceB3, fDuration, nInterpType))->Start();
    }

    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetColorBalanceC(&fCur1, &fCur2, &fCur3, &fCur4);
    if (fCur1 != pRoom->m_fBalanceC0) {
        (new CEnvFloatTransition(13, pRoom->m_fBalanceC0, fDuration, nInterpType))->Start();
    }
    if (fCur2 != pRoom->m_fBalanceC1) {
        (new CEnvFloatTransition(14, pRoom->m_fBalanceC1, fDuration, nInterpType))->Start();
    }
    if (fCur3 != pRoom->m_fBalanceC2) {
        (new CEnvFloatTransition(15, pRoom->m_fBalanceC2, fDuration, nInterpType))->Start();
    }
    if (fCur4 != pRoom->m_fBalanceC3) {
        (new CEnvFloatTransition(16, pRoom->m_fBalanceC3, fDuration, nInterpType))->Start();
    }

    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetColorBalanceD(&fCur1, &fCur2, &fCur3, &fCur4);
    if (fCur1 != pRoom->m_fBalanceD0) {
        (new CEnvFloatTransition(17, pRoom->m_fBalanceD0, fDuration, nInterpType))->Start();
    }
    if (fCur2 != pRoom->m_fBalanceD1) {
        (new CEnvFloatTransition(18, pRoom->m_fBalanceD1, fDuration, nInterpType))->Start();
    }
    if (fCur3 != pRoom->m_fBalanceD2) {
        (new CEnvFloatTransition(19, pRoom->m_fBalanceD2, fDuration, nInterpType))->Start();
    }
    if (fCur4 != pRoom->m_fBalanceD3) {
        (new CEnvFloatTransition(20, pRoom->m_fBalanceD3, fDuration, nInterpType))->Start();
    }

    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetColorBalanceD(&fCur1, &fCur2, &fCur3, &fCur4);
    if (fCur1 != pRoom->m_fBalanceE0) {
        (new CEnvFloatTransition(21, pRoom->m_fBalanceE0, fDuration, nInterpType))->Start();
    }
    if (fCur2 != pRoom->m_fBalanceE1) {
        (new CEnvFloatTransition(22, pRoom->m_fBalanceE1, fDuration, nInterpType))->Start();
    }
    if (fCur3 != pRoom->m_fBalanceE2) {
        (new CEnvFloatTransition(23, pRoom->m_fBalanceE2, fDuration, nInterpType))->Start();
    }
    if (fCur4 != pRoom->m_fBalanceE3) {
        (new CEnvFloatTransition(24, pRoom->m_fBalanceE3, fDuration, nInterpType))->Start();
    }

    vTarget = pRoom->m_vSunColor;
    fTarget = pRoom->m_fSunIntensity;
    g_pAppManager->m_pClientExoApp->GetArea()->GetAreaEnv()->GetSky()->GetSunLight(&vCurrent.x, &vCurrent.y, &vCurrent.z, &fCur1);
    if (!(vTarget == vCurrent)) {
        (new CEnvVectorTransition(0x66, vTarget, fDuration, nInterpType))->Start();
    }
    if (fTarget != fCur1) {
        (new CEnvFloatTransition(25, fTarget, fDuration, nInterpType))->Start();
    }

    vTarget = pRoom->m_vGlobalAmbient;
    vCurrent = GetSceneGlobalAmbient();
    if (!(vTarget == vCurrent)) {
        (new CEnvVectorTransition(0x67, vTarget, fDuration, nInterpType))->Start();
    }

    fTarget = pRoom->m_fPostParamB;
    float fTarget2 = pRoom->m_fPostParamA;
    vCurrent = GetSceneGlobalBloom();
    if (fTarget != vCurrent.x || fTarget2 != vCurrent.y) {
        (new CEnvVectorTransition(0x68, vTarget, fDuration, nInterpType))->Start();
    }

    }
    return 0;
}

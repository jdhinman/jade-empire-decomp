// Function: je_game_00685c00
// Address:  0x00685c00 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:16:41.778Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685c00
/*
 * Notes:
 * Subsystem: Flyer Minigame Object Spatial Query (BioWare_GameLogic.cpp / `.\mgobject.cpp` line 0x216).
 * Role: Returns the 3D world position (`CVector3` by value via hidden sret pointer) of a minigame object (`CMGObject`) by forwarding to its attached render model, or logs a null-model error and returns `(0, 0, 0)` if no model is bound.
 * 
 * Parameters & Key Struct Offsets (`CMGObject*` in `ecx`):
 * - `+0x10`: `CModelInterface* m_pModel` — polymorphic model interface whose virtual `+0xac` (`GetPosition()`) returns `CVector3` by value into the caller's hidden return slot (`ret 0x4`).
 * - Global `g_pExoBase` (`0x76c588`) -> `m_pDebug` (`+0x08`): debug logger invoked via `LogError(0x216, ".\\mgobject.cpp", "CMGObject::GetPosition(): The model for this CMGObject is NULL.")` (`0x5a3290`).
 * 
 * Algorithm & Compiler Codegen Details:
 * If `m_pModel != 0`, shrink-wraps `push esi` inside the non-null branch, forwards the caller's hidden return pointer directly to `m_pModel->GetPosition()`, and returns `esi` in `eax` (NRVO / sret forwarding). When `m_pModel == 0`, constructs a local zero `CVector3` on the `0xc`-byte stack frame, logs the error at `mgobject.cpp:534`, copies the three zero dwords into the sret buffer, and returns it. Modders spawning custom minigame objects must bind `+0x10` before querying positions to avoid zero-vector fallbacks and error spam.
 */

struct CVector3 {
    float x;
    float y;
    float z;
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CExoDebug {
public:
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CModelInterface {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8();
    virtual CVector3 GetPosition(); // +0xac
};

class CMGObject {
public:
    unsigned char m_pad00[0x10];
    CModelInterface* m_pModel;        // +0x10

    CVector3 GetPosition();
};

CVector3 CMGObject::GetPosition() {
    if (m_pModel != 0) {
        return m_pModel->GetPosition();
    }
    CVector3 vZero(0.0f, 0.0f, 0.0f);
    g_pExoBase->m_pDebug->LogError(0x216, ".\\mgobject.cpp",
        "CMGObject::GetPosition(): The model for this CMGObject is NULL.");
    return vZero;
}

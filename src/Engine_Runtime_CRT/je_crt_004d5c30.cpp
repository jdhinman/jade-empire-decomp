// Function: je_crt_004d5c30
// Address:  0x004d5c30 (874 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:45.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d5c30
/*
 * Notes:
 * `CSteeringDebug::RenderDebugVehicleInfo` (`0x004d5c30`, `__thiscall`, 0 parameters, returns `void`) formats and renders on-screen debug telemetry for the currently selected steering/flocking vehicle, displaying its index, world position, forward vector, velocity, steering vector, and global steering constants.
 * 
 * ### Data Layout & Fields
 * - `CSteeringDebug` contains a fixed array of 60 `CVehicle` instances (`0x74` / 116 bytes each) starting at `this + 0x3F4` through `this + 0x1F23`, followed by `int m_nNumVehicles` (`+0x1F24`) and `int m_nSelectedVehicle` (`+0x1F28`).
 * - Each `CVehicle` stores `Vector3 m_vLoc` (`+0x00`), `Vector3 m_vVelocity` (`+0x18`), `Vector3 m_vSteer` (`+0x24`), and `Vector3 m_vForward` (`+0x3C`), exposed via by-value inline getters (`GetLoc()`, `GetVelocity()`, `GetSteer()`, `GetForward()`).
 * - Global tuning floats: `g_fMaxForce` (`0x0075b458`), `g_fMaxSpeed` (`0x0075b45c`), `g_fMass` (`0x0075b454`), and `g_fRadius` (`0x0075b464`).
 * 
 * ### Algorithm & Side Effects
 * 1. Constructs a local `CExoString sText` and checks `m_nSelectedVehicle >= 0 && m_nSelectedVehicle < m_nNumVehicles`.
 * 2. When valid, formats six consecutive status lines into `sText` via `CExoString::Format` (`0x00653fc0`) and renders each at column `0`, rows `24..29` (`0x18..0x1D`), scale `0.1f` (`0x3dcccccd`) via `DrawDebugText` (`0x005e4e30`):
 *    - `"Vehicle: %d "`
 *    - `"Loc:      %5f %5f %5f"` (`GetLoc().x/y/z`)
 *    - `"Forward:  %5f %5f %5f"` (`GetForward().x/y/z`)
 *    - `"Velocity: %5f %5f %5f"` (`GetVelocity().x/y/z`)
 *    - `"Steer:    %5f %5f %5f"` (`GetSteer().x/y/z`)
 *    - `"MAXFORCE: %f MAXSPEED: %f MASS: %f RADIUS:%f"` (`g_fMaxForce`, `g_fMaxSpeed`, `g_fMass`, `g_fRadius`)
 * 3. Destroys `sText` (`0x005a1a50`) and returns.
 * 
 * ### Compiler & Codegen Notes
 * - Compiled with MSVC 7.1 `/O2 /EHsc /G7`, using an 8-byte stack-aligned frame (`and esp, 0xfffffff8`, `sub esp, 0x38`) driven by `double` varargs promoted from `float` for `CExoString::Format`, with 1 SEH state covering `sText`.
 * - Calling the by-value `Vector3` getters three times per line (`.x`, `.y`, `.z`) reproduces the exact three 12-byte temporary copies (`[esp+0x24]`, `[esp+0x30]`, `[esp+0x3c]`) and deferred `__cdecl` stack-pop reuse across all 250/250 instructions.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();

    const char* CStr() const;
    void __cdecl Format(const char* sFormat, ...);
};

extern "C" void __cdecl DrawDebugText(const char* sText, int nCol, int nRow, float fScale);

extern float g_fMaxForce;
extern float g_fMaxSpeed;
extern float g_fMass;
extern float g_fRadius;

class CVehicle {
public:
    Vector3 m_vLoc;              // +0x00..+0x0B
    unsigned char m_pad0C[0x0C]; // +0x0C..+0x17
    Vector3 m_vVelocity;         // +0x18..+0x23
    Vector3 m_vSteer;            // +0x24..+0x2F
    unsigned char m_pad30[0x0C]; // +0x30..+0x3B
    Vector3 m_vForward;          // +0x3C..+0x47
    unsigned char m_pad48[0x2C]; // +0x48..+0x73 (total 0x74 = 116 bytes)

    Vector3 GetLoc() const { return m_vLoc; }
    Vector3 GetVelocity() const { return m_vVelocity; }
    Vector3 GetSteer() const { return m_vSteer; }
    Vector3 GetForward() const { return m_vForward; }
};

class CSteeringDebug {
public:
    unsigned char m_pad0000[0x3F4];
    CVehicle m_aVehicles[60];       // +0x3F4..+0x1F23 (60 * 0x74 = 0x1B30)
    int m_nNumVehicles;             // +0x1F24
    int m_nSelectedVehicle;         // +0x1F28

    void RenderDebugVehicleInfo();
};

void CSteeringDebug::RenderDebugVehicleInfo()
{
    CExoString sText;

    if (m_nSelectedVehicle >= 0 && m_nSelectedVehicle < m_nNumVehicles) {
        sText.Format("Vehicle: %d ", m_nSelectedVehicle);
        DrawDebugText(sText.CStr(), 0, 24, 0.1f);

        sText.Format("Loc:      %5f %5f %5f",
            m_aVehicles[m_nSelectedVehicle].GetLoc().x,
            m_aVehicles[m_nSelectedVehicle].GetLoc().y,
            m_aVehicles[m_nSelectedVehicle].GetLoc().z);
        DrawDebugText(sText.CStr(), 0, 25, 0.1f);

        sText.Format("Forward:  %5f %5f %5f",
            m_aVehicles[m_nSelectedVehicle].GetForward().x,
            m_aVehicles[m_nSelectedVehicle].GetForward().y,
            m_aVehicles[m_nSelectedVehicle].GetForward().z);
        DrawDebugText(sText.CStr(), 0, 26, 0.1f);

        sText.Format("Velocity: %5f %5f %5f",
            m_aVehicles[m_nSelectedVehicle].GetVelocity().x,
            m_aVehicles[m_nSelectedVehicle].GetVelocity().y,
            m_aVehicles[m_nSelectedVehicle].GetVelocity().z);
        DrawDebugText(sText.CStr(), 0, 27, 0.1f);

        sText.Format("Steer:    %5f %5f %5f",
            m_aVehicles[m_nSelectedVehicle].GetSteer().x,
            m_aVehicles[m_nSelectedVehicle].GetSteer().y,
            m_aVehicles[m_nSelectedVehicle].GetSteer().z);
        DrawDebugText(sText.CStr(), 0, 28, 0.1f);

        sText.Format("MAXFORCE: %f MAXSPEED: %f MASS: %f RADIUS:%f",
            g_fMaxForce, g_fMaxSpeed, g_fMass, g_fRadius);
        DrawDebugText(sText.CStr(), 0, 29, 0.1f);
    }
}

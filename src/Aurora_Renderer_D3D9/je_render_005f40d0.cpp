// Function: je_render_005f40d0
// Address:  0x005f40d0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:16:25.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f40d0
/*
 * Notes:
 * Default constructor for a render light settings descriptor, initializing diffuse/ambient RGB colors, range/falloff parameters, and state flags.
 * 
 * Subsystem & Role:
 * Part of the rendering lighting subsystem (`CRenderLightSettings::CRenderLightSettings`). Sets a 0x60-byte light configuration block to deterministic defaults before scene or area lighting data overrides specific fields.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderLightSettings*` (0x60 bytes):
 *   - `+0x00`: `int m_nLightId` (`-1`)
 *   - `+0x04`, `+0x08`, `+0x58`: boolean/int enable flags (`1`)
 *   - `+0x0c`, `+0x18`, `+0x3c..+0x54`, `+0x5c`: integer/float zero-initialized fields (`0`)
 *   - `+0x10`, `+0x14`, `+0x1c`: float intensity, range, and falloff (`1.0f`)
 *   - `+0x20`, `+0x21`: byte flags `m_bDirty` and `m_bActive` (`0`)
 *   - `+0x24..+0x2c`: `SRenderColor3 m_vDiffuseColor` (default-constructed to `(0,0,0)` then assigned `(0.5f, 0.5f, 0.5f)`)
 *   - `+0x30..+0x38`: `SRenderColor3 m_vAmbientColor` (default-constructed to `(0,0,0)` then assigned `(0.2f, 0.2f, 0.2f)`)
 * 
 * Algorithm & Side Effects:
 * Default-constructs both 3-float color subobjects in the member initializer list, then assigns scalar defaults and copies temporary `(0.5f, 0.5f, 0.5f)` and `(0.2f, 0.2f, 0.2f)` color structs into the member fields. Returns `this` in `eax`.
 * 
 * Edge Cases & Invariants:
 * - Straight-line initialization with no branches or external calls.
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a 12-byte stack temporary (`sub esp, 0xc`) reused across both `SRenderColor3` temporary assignments, shares `ecx = 0` across all zero stores, groups the three `1.0f` stores via `edx = 0x3f800000`, groups the three `1` stores via `edx = 1`, and schedules the final `[eax+0x38]` store right before `[eax+0x5c]`.
 */

struct SRenderColor3 {
    float x;
    float y;
    float z;

    SRenderColor3() : x(0.0f), y(0.0f), z(0.0f) {}
    SRenderColor3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CRenderLightSettings {
public:
    int m_nLightId;
    int m_bEnabled;
    int m_bCastShadows;
    int m_nMode;
    float m_fIntensity;
    float m_fRange;
    float m_fInnerRadius;
    float m_fFalloff;
    unsigned char m_bDirty;
    unsigned char m_bActive;
    unsigned char m_pad22[2];
    SRenderColor3 m_vDiffuseColor;
    SRenderColor3 m_vAmbientColor;
    int m_nGroupMask;
    int m_nLayerMask;
    int m_nReserved44;
    int m_nReserved48;
    int m_nReserved4C;
    int m_nReserved50;
    int m_nReserved54;
    int m_bUseAttenuation;
    int m_nPriority;

    CRenderLightSettings();
};

CRenderLightSettings::CRenderLightSettings()
    : m_vDiffuseColor(), m_vAmbientColor() {
    m_nLightId = -1;
    m_fIntensity = 1.0f;
    m_fRange = 1.0f;
    m_fFalloff = 1.0f;
    m_bEnabled = 1;
    m_bCastShadows = 1;
    m_bUseAttenuation = 1;
    m_nMode = 0;
    m_fInnerRadius = 0.0f;
    m_bDirty = 0;
    m_nGroupMask = 0;
    m_nLayerMask = 0;
    m_nReserved44 = 0;
    m_nReserved48 = 0;
    m_nReserved4C = 0;
    m_nReserved50 = 0;
    m_nReserved54 = 0;
    m_bActive = 0;
    m_vDiffuseColor = SRenderColor3(0.5f, 0.5f, 0.5f);
    m_vAmbientColor = SRenderColor3(0.2f, 0.2f, 0.2f);
    m_nPriority = 0;
}

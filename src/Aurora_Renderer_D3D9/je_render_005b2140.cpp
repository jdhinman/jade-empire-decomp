// Function: je_render_005b2140
// Address:  0x005b2140 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:19:57.789Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2140
/*
 * Notes:
 * Subsystem: 3D Scene Graph / Skeletal Animation Node Construction (`CMeshAnimNode`, `CBaseRenderNode`, `CVector3`, `CQuaternion`).
 * 
 * Role: `CMeshAnimNode::CMeshAnimNode(void* pParent)` (`__thiscall` constructor, 1 stack parameter, returns `this`) constructs a derived animated render node by invoking its base constructor, installing the derived vtable (`0x706d98`), default-initializing 25 translation vectors, 25 identity quaternions, and a base transform, and zeroing three 16-bit index fields.
 * 
 * Parameters & Key Struct Offsets (`CMeshAnimNode`):
 * - `this` (`ecx`, preserved in `esi` and returned in `eax`): Node being constructed.
 *   - `+0x000`: vtable pointer (`0x706d98`), base `CBaseRenderNode` (`0xe4` bytes, base ctor at `0x5ac700`).
 *   - `+0x0e4`: `CVector3 m_avPositions[25]` (`25 * 12 = 0x12c` bytes, zero-initialized via loop).
 *   - `+0x210`: `CQuaternion m_aqRotations[25]` (`25 * 16 = 0x190` bytes, identity `(1, 0, 0, 0)` via loop).
 *   - `+0x3a0`, `+0x3a2`, `+0x3a4`: `short m_nIndexA`, `m_nIndexB`, `m_nIndexC` (zeroed in body).
 *   - `+0x3a8`: `CVector3 m_vBasePosition` `(0, 0, 0)`.
 *   - `+0x3b4`: `CQuaternion m_qBaseRotation` `(1, 0, 0, 0)`.
 * - `pParent` (`[esp+0x4]`): Parent node pointer forwarded to `CBaseRenderNode::CBaseRenderNode`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `CBaseRenderNode(pParent)` and sets `this`'s vtable pointer.
 * 2. Runs two 25-iteration loops for `m_avPositions` and `m_aqRotations`, initializes `m_vBasePosition` and `m_qBaseRotation`, then zeros `m_nIndexC`, `m_nIndexB`, and `m_nIndexA`.
 * 
 * Compiler Codegen Notes:
 * Assigning `z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f;` inside `CQuaternion`'s constructor body (rather than a member initializer list) reproduces the exact descending store order (`+0xc`, `+0x8`, `+0x4`, `+0x0`) in both the 25-element array loop and `m_qBaseRotation`.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CBaseRenderNode {
    CBaseRenderNode(void* pParent);
    virtual ~CBaseRenderNode();

    unsigned char m_pad04[0xe0];
};

class CMeshAnimNode : public CBaseRenderNode {
public:
    CVector3 m_avPositions[25];
    CQuaternion m_aqRotations[25];
    short m_nIndexA;
    short m_nIndexB;
    short m_nIndexC;
    CVector3 m_vBasePosition;
    CQuaternion m_qBaseRotation;

    CMeshAnimNode(void* pParent);
};

CMeshAnimNode::CMeshAnimNode(void* pParent)
    : CBaseRenderNode(pParent)
{
    m_nIndexC = 0;
    m_nIndexB = 0;
    m_nIndexA = 0;
}

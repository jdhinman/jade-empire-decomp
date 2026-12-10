// Function: je_render_005e4080
// Address:  0x005e4080 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:55:39.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4080
/*
 * Notes:
 * Subsystem: Aurora D3D9 Scene Graph Emitter Node Constructor (`CAuroraEmitterNode::CAuroraEmitterNode`, Aurora_Renderer_D3D9.cpp).
 * Role: Constructs a derived scene-graph emitter/particle node by invoking the `CAuroraNode(int)` base constructor (`0x5a3220`), installing the derived vtable (`0x70aef0`), and zero-initializing its scalar state fields and four embedded 12-byte `CVector3` bounding/control vectors.
 * 
 * Parameters & Key Struct Offsets (`CAuroraEmitterNode*` in `ecx`):
 * - `+0x00`: vtable pointer set to `0x70aef0`.
 * - `+0x00..+0x43`: `CAuroraNode` base class subobject initialized via `0x5a3220`.
 * - `+0x44..+0x58`: six 32-bit state/pointer fields zeroed.
 * - `+0x5c`: 8-bit status flag zeroed.
 * - `+0x60..+0x68`: three 32-bit counters/pointers zeroed.
 * - `+0x6c..+0x9b`: `CVector3 m_vBounds[4]` (four contiguous 12-byte vectors zeroed by `CVector3::CVector3()`).
 * - `+0x9c..+0xa4`: three trailing 32-bit fields zeroed.
 * - `nParam` (`int`, `[esp+0x4]`): initialization argument forwarded to `CAuroraNode(int)`.
 * 
 * Algorithm & Codegen Details:
 * Calls the base constructor, writes the vtable pointer, and zeroes all scalar members and the 4-element `CVector3` array using a single `xor ecx, ecx` zero register. MSVC 7.1 fully unrolls the 4-element `CVector3` array constructor via `lea eax, [esi+0x6c]` and repeated `add eax, 0xc` steps. Modders inspecting emitter nodes in memory can rely on `+0x6c..+0xa7` starting clean immediately after construction.
 */

struct CVector3 {
    float x, y, z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CAuroraNode {
public:
    unsigned char m_pad04[0x40];
    CAuroraNode(int nParam);
    virtual ~CAuroraNode();
};

class CAuroraRenderableNode : public CAuroraNode {
public:
    int m_nField44;
    int m_nField48;
    int m_nField4c;
    int m_nField50;
    int m_nField54;
    int m_nField58;
    unsigned char m_bField5c;
    unsigned char m_pad5d[3];
    int m_nField60;
    int m_nField64;
    int m_nField68;

    CAuroraRenderableNode(int nParam)
        : CAuroraNode(nParam),
          m_nField44(0),
          m_nField48(0),
          m_nField4c(0),
          m_nField50(0),
          m_nField54(0),
          m_nField58(0),
          m_nField60(0),
          m_nField64(0),
          m_nField68(0) {
        m_bField5c = 0;
    }
};

class CAuroraEmitterNode : public CAuroraRenderableNode {
public:
    CVector3 m_vBounds[4];            // +0x6c..+0x9b
    int m_nField9c;
    int m_nFielda0;
    int m_nFielda4;

    CAuroraEmitterNode(int nParam);
    virtual ~CAuroraEmitterNode();
};

CAuroraEmitterNode::CAuroraEmitterNode(int nParam)
    : CAuroraRenderableNode(nParam),
      m_nField9c(0),
      m_nFielda0(0),
      m_nFielda4(0) {
}

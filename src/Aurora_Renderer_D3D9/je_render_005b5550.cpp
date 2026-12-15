// Function: je_render_005b5550
// Address:  0x005b5550 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:38:11.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5550
/*
 * Notes:
 * CAuroraWaterMeshNode::CAuroraWaterMeshNode(const char* sName) constructs a specialized Aurora/Odyssey MDL mesh node (type flags 0x821: header | mesh | water/ripple) in Aurora_Renderer_D3D9.cpp (VA 0x005b5550, 75 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CAuroraWaterMeshNode` deriving from `CAuroraMeshNode` (size `0x12c`):
 *   - `+0x000` (`uint32_t m_nNodeType`): MDL node type bitmask, overwritten from base mesh flags to `0x821`.
 *   - `+0x12c` (`int32_t m_nWaveMode`): wave/simulation mode initialized to `2`.
 *   - `+0x130` (`float m_fWaveAmplitude`): default wave amplitude `0.4f` (`0x3ecccccd`).
 *   - `+0x134` (`float m_fWaveFrequency`): default wave frequency `0.007f` (`0x3be56042`).
 *   - `+0x138` (`float m_fWaveSpeed`): default wave speed `0.2f` (`0x3e4ccccd`).
 *   - `+0x13c` (`float m_fWaveDamping`): default wave damping `0.01f` (`0x3c23d70a`).
 * - `sName` (`[esp+0x4]`, `const char*`): node name forwarded to the base `CAuroraMeshNode` constructor.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes the base class constructor `CAuroraMeshNode::CAuroraMeshNode(sName)` (VA 0x005b4100).
 * 2. Sets `m_nNodeType = 0x821` and initializes the five subclass simulation parameters (`2`, `0.4f`, `0.007f`, `0.2f`, `0.01f`).
 * 3. Returns `this` in `eax` per the MSVC `__thiscall` constructor ABI.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` stores each float literal directly as an immediate 32-bit IEEE-754 bit pattern via `mov DWORD PTR [esi+disp32], imm32`, avoiding `.rdata` float loads and matching all 14 instructions verbatim.
 */

#include "je_common.h"

class CAuroraMeshNode {
public:
    uint32_t m_nNodeType;
    unsigned char m_pad004[0x128];

    CAuroraMeshNode(const char* sName);
};

class CAuroraWaterMeshNode : public CAuroraMeshNode {
public:
    int32_t m_nWaveMode;
    float m_fWaveAmplitude;
    float m_fWaveFrequency;
    float m_fWaveSpeed;
    float m_fWaveDamping;

    CAuroraWaterMeshNode(const char* sName);
};

CAuroraWaterMeshNode::CAuroraWaterMeshNode(const char* sName)
    : CAuroraMeshNode(sName) {
    m_nNodeType = 0x821;
    m_nWaveMode = 2;
    m_fWaveAmplitude = 0.4f;
    m_fWaveFrequency = 0.007f;
    m_fWaveSpeed = 0.2f;
    m_fWaveDamping = 0.01f;
}

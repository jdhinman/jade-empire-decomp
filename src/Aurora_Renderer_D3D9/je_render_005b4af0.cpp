// Function: je_render_005b4af0
// Address:  0x005b4af0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:20:29.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4af0
/*
 * Notes:
 * CAuroraObject::GetOrientation is a const transform accessor in Aurora_Renderer_D3D9.cpp that returns an Aurora scene/render object's 16-byte orientation quaternion by value. It sits directly adjacent to the matching 12-byte position getter at 0x005b4ad0 (which reads Vector3 m_vPosition at offset 0x78).
 * 
 * Parameters and layout: uses __thiscall with the CAuroraObject pointer in ECX and a caller-allocated 16-byte hidden return buffer (sret) pointer at [esp+0x4], returning that same pointer in EAX per the x86 MSVC aggregate return ABI. Within CAuroraObject, offset 0x78 holds Vector3 m_vPosition (12 bytes) and offset 0x84 immediately follows with Quaternion m_qOrientation (four 32-bit floats: x, y, z, w at +0x84, +0x88, +0x8C, and +0x90).
 * 
 * Algorithm and invariants: unconditionally copies the four 32-bit dwords from this + 0x84 into the caller's destination buffer and returns the destination address in EAX. No normalization, null check, or mutation of the source object occurs.
 * 
 * Codegen: compiled as a 39-byte leaf __thiscall (ret 0x4) saving only ESI. MSVC 7.1 advances ECX by 0x84, copies the hidden return pointer into EDX while preserving it in EAX for the return value, and unrolls the 16-byte struct copy into four 32-bit MOV pairs (three through ESI and the final dword through ECX).
 */

#include "je_common.h"

class CAuroraObject {
public:
    uint8_t m_pad00[0x78];
    Vector3 m_vPosition;
    Quaternion m_qOrientation;

    Quaternion GetOrientation() const;
};

Quaternion CAuroraObject::GetOrientation() const {
    return m_qOrientation;
}

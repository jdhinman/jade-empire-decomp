// Function: je_game_0040ece0
// Address:  0x0040ece0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:12:29.699Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0040ece0
/*
 * Notes:
 * Bulk transform/camera state setter in BioWare_GameLogic.cpp (VA 0x0040ece0, 131 bytes), called from rendering and CRT/setup paths (je_render_0040eef0, je_crt_0040f770, je_crt_00432170, je_render_00433000). Uses MSVC .NET 2003 (cl.exe 13.10.3077) __thiscall calling convention with `this` in ECX and 0x44 bytes (68 bytes, `ret 0x44`) of by-value stack parameters: a 32-bit scalar (`+0x00`), four 12-byte `Vector3` structs stored at `+0x08`, `+0x20`, `+0x2c`, and `+0x38`, a 32-bit float/scalar stored at `+0x54`, and a fifth 12-byte `Vector3` stored at `+0x44`. Under `/O2`, VC7.1 lowers each 12-byte struct assignment into `lea edx, [ecx+offset]` followed by three 32-bit loads/stores, and folds the final `Vector3` destination address into `add ecx, 0x44` since `this` is dead afterward. Modders modifying camera or transform descriptors can hook this setter to override position, basis vectors, target offset, and scalar parameters in one place.
 */

#include "je_common.h"

class CameraTransformState {
public:
    uint32_t m_mode;          // +0x00
    uint8_t m_pad04[0x4];     // +0x04
    Vector3 m_position;       // +0x08
    uint8_t m_pad14[0xc];     // +0x14
    Vector3 m_right;          // +0x20
    Vector3 m_up;             // +0x2c
    Vector3 m_forward;        // +0x38
    Vector3 m_targetOffset;   // +0x44
    uint8_t m_pad50[0x4];     // +0x50
    float m_fov;              // +0x54

    void sub_0040ece0(
        uint32_t mode,
        Vector3 position,
        Vector3 right,
        Vector3 up,
        Vector3 forward,
        float fov,
        Vector3 targetOffset);
};

void CameraTransformState::sub_0040ece0(
    uint32_t mode,
    Vector3 position,
    Vector3 right,
    Vector3 up,
    Vector3 forward,
    float fov,
    Vector3 targetOffset)
{
    m_mode = mode;
    m_position = position;
    m_right = right;
    m_up = up;
    m_forward = forward;
    m_fov = fov;
    m_targetOffset = targetOffset;
}

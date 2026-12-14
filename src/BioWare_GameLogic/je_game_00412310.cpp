// Function: je_game_00412310
// Address:  0x00412310 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:41:13.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412310
/*
 * Notes:
 * Subsystem: Aurora Engine 3D Math (`CQuaternion::CQuaternion`).
 * 
 * Role:
 * Default constructor for a 16-byte 4-component quaternion / axis-angle vector, initializing the object to `(1.0f, 0.0f, 0.0f, 0.0f)` (identity quaternion in `(w, x, y, z)` convention or unit X axis in `(x, y, z, w)` layout) and returning `this`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, moved to `EAX` and returned):
 *   - `+0x00`: `float x` — initialized to `1.0f` (`0x3f800000`).
 *   - `+0x04`: `float y` — initialized to `0.0f`.
 *   - `+0x08`: `float z` — initialized to `0.0f`.
 *   - `+0x0c`: `float w` — initialized to `0.0f`.
 * 
 * Algorithm & Side Effects:
 * 1. Moves `this` from `ECX` into `EAX` for the constructor return value and clears `ECX` via `xor ecx, ecx`.
 * 2. Stores `0` (`0.0f`) to offsets `+0x0c`, `+0x08`, and `+0x04` using `ECX`.
 * 3. Stores immediate `0x3f800000` (`1.0f`) to offset `+0x00` and returns `this` in `EAX`.
 * 
 * Edge Cases & Codegen:
 * - Pure leaf constructor with zero branches and zero stack usage.
 * - Assigning `w`, `z`, `y`, `x` in descending offset order reproduces MSVC 7.1's exact store sequence (`+0xc`, `+0x8`, `+0x4`, `+0x0`) in 7 instructions (20 bytes).
 */

class CQuaternion {
public:
    float x;
    float y;
    float z;
    float w;

    CQuaternion();
};

CQuaternion::CQuaternion() {
    this->w = 0.0f;
    this->z = 0.0f;
    this->y = 0.0f;
    this->x = 1.0f;
}

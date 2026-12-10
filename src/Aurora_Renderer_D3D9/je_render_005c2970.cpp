// Function: je_render_005c2970
// Address:  0x005c2970 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:00:27.218Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2970
/*
 * Notes:
 * BuildTransformMatrix constructs a 4x4 row-major D3D9 affine transformation matrix from a 3D translation vector and a unit quaternion stored in `(w, x, y, z)` layout.
 * 
 * Parameters and struct layout:
 * - `pOut` (`SMatrix44*`, `[esp+0x4]`): destination 4x4 row-major float matrix (`64` bytes).
 * - `pPos` (`const SVector3*`, `[esp+0x8]`): 3D translation vector `(x, y, z)` copied into the fourth row (`m[3][0..2]`).
 * - `pQuat` (`const SQuatWXYZ*`, `[esp+0xC]`): unit quaternion with scalar `w` at `+0x00` and vector components `(x, y, z)` at `+0x04`, `+0x08`, `+0x0C`.
 * 
 * Algorithm and side effects:
 * 1. Precomputes the nine pairwise products `xx, yy, zz, xy, xz, xw, yz, yw, zw` from `pQuat`.
 * 2. Clears the right-hand projective column `m[0][3] = m[1][3] = m[2][3] = 0.0f`.
 * 3. Populates the 3x3 rotation block using the standard quaternion-to-matrix equations:
 *    - Row 0: `(1 - 2*(zz + yy), 2*(zw + xy), 2*(xz - yw))`
 *    - Row 1: `(2*(xy - zw), 1 - 2*(zz + xx), 2*(yz + xw))`
 *    - Row 2: `(2*(yw + xz), 2*(yz - xw), 1 - 2*(yy + xx))`
 * 4. Populates row 3 with `(pPos->x, pPos->y, pPos->z, 1.0f)`. Assumes `pQuat` is already normalized and `pOut` does not alias `pPos` or `pQuat`.
 * 
 * Compiler codegen notes:
 * - Computing all nine products in exact order (`xx, yy, zz, xy, xz, xw, yz, yw, zw`) keeps `xx, yy, zz, xy, zw` live on the x87 FPU register stack while spilling `xz, yz, xw` into the 12-byte local frame (`sub esp, 0xc`) and overlaying `yw` onto the dead `pQuat` stack slot (`[esp+0x18]`).
 * - Multiplying by `2.0f` lowers to `fadd st(0), st`, and setting `m[0][3]..m[2][3] = 0.0f` before the rotation stores uses a single `xor ecx, ecx` integer zero store.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SQuatWXYZ {
    float w;
    float x;
    float y;
    float z;
};

struct SMatrix44 {
    float m[4][4];
};

void __cdecl BuildTransformMatrix(SMatrix44* pOut, const SVector3* pPos, const SQuatWXYZ* pQuat) {
    float xx = pQuat->x * pQuat->x;
    float yy = pQuat->y * pQuat->y;
    float zz = pQuat->z * pQuat->z;
    float xy = pQuat->y * pQuat->x;
    float xz = pQuat->z * pQuat->x;
    float xw = pQuat->w * pQuat->x;
    float yz = pQuat->z * pQuat->y;
    float yw = pQuat->w * pQuat->y;
    float zw = pQuat->w * pQuat->z;

    pOut->m[0][3] = 0.0f;
    pOut->m[1][3] = 0.0f;
    pOut->m[2][3] = 0.0f;

    pOut->m[0][0] = 1.0f - 2.0f * (zz + yy);
    pOut->m[0][1] = 2.0f * (zw + xy);
    pOut->m[0][2] = 2.0f * (xz - yw);

    pOut->m[1][0] = 2.0f * (xy - zw);
    pOut->m[1][1] = 1.0f - 2.0f * (zz + xx);
    pOut->m[1][2] = 2.0f * (yz + xw);

    pOut->m[2][0] = 2.0f * (yw + xz);
    pOut->m[2][1] = 2.0f * (yz - xw);
    pOut->m[2][2] = 1.0f - 2.0f * (yy + xx);

    pOut->m[3][0] = pPos->x;
    pOut->m[3][1] = pPos->y;
    pOut->m[3][2] = pPos->z;
    pOut->m[3][3] = 1.0f;
}

// Function: je_render_005a04b0
// Address:  0x005a04b0 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:32:27.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a04b0
/*
 * Notes:
 * je_render_005a04b0 (204 B, Aurora_Renderer_D3D9.cpp) computes an axis-aligned bounding volume for a renderer object. Inputs: ECX=this (object with a base offset triple at +0x78 and min/max corner triples at +0x1d0/+0x1dc), plus two ignored stack args, an out Vec3* (a) and an out float* (b). It first sums min+max corners, calls helper je_game_004185c0(out, sums, 2.0f) which returns a derived triple pointer, adds the base offset, and writes the result to *a via a struct copy (compiled to integer-reg moves, not direct fstp). It then forms max-min extents reusing the same stack slot, calls je_render_005c09a0(&extents) and stores the returned float to *b. Pure x87 FPU code (/Oy, no EBP frame, no SEH, no security cookie, frame 0x18). The two __assume(mx>mn) lines are scheduling fences only: they emit no instructions but coax MSVC 2003 into the original mn-first fld order for the corner sums; they hold for every valid (non-inverted) bounding box. Callers likely use *a as a world-space center/offset and *b as a radius-like scalar for culling or LOD.
 */

struct Vec3 { float x; float y; float z; };
struct RndEng {
    char _p0[0x78];
    Vec3 base;
    char _p1[0x1d0 - 0x84];
    Vec3 mn;
    Vec3 mx;
};
extern RndEng* g_dummy;
Vec3* r1fn(Vec3* p1, Vec3* p2, float s);
float r2fn(Vec3* p);
void __fastcall sub_005a04b0(RndEng* self, int unused, Vec3* a, float* b) {
    Vec3 sum, tmp;
    sum.x = self->mn.x + self->mx.x;
    __assume(self->mx.x > self->mn.x);
    sum.y = self->mn.y + self->mx.y;
    __assume(self->mx.y > self->mn.y);
    sum.z = self->mn.z + self->mx.z;
    Vec3* pr = r1fn(&tmp, &sum, 2.0f);
    sum.x = self->base.x + pr->x;
    sum.y = self->base.y + pr->y;
    sum.z = self->base.z + pr->z;
    *a = sum;
    sum.x = self->mx.x - self->mn.x;
    sum.y = self->mx.y - self->mn.y;
    sum.z = self->mx.z - self->mn.z;
    *b = r2fn(&sum);
}

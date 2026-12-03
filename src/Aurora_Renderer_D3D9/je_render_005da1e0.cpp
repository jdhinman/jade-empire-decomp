// Function: je_render_005da1e0
// Address:  0x005da1e0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:58:41.701Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da1e0
/*
 * Notes:
 * Aurora Renderer D3D9 helper sub_005da1e0: computes init * product(table[0..count]) where count is a signed-short global and table is a float array (2048-entry shape in decomp; original size unknown but indexed 0..count inclusive). x87: init loaded with fld and accumulated with fmul chain, result returned on ST(0). Control flow: if count<3 skips the 4-wide unrolled loop; otherwise unrolled loop strides 4 with limit count-3, then 0-3 scalar remainder iterations; negative count returns init unchanged (0>count early-out). Called by 5 render paths (005db700, 005db9c0, 005bbd0, 005dc0b0, 005dc7d0), likely a LOD/scale-factor or basis-weight product (e.g. cascaded attenuation coefficients). Modding: clamp count to table bounds before call; count is signed short so negative is valid no-op; table values of 0 force result 0, NaN/Inf propagate through fmul chain.
 */

#include "je_common.h"
short g_c_5da1e0;
float g_v_5da1e0;
float g_t_5da1e0[2048];
extern "C" float sub_005da1e0() {
 float v = g_v_5da1e0;
 int n = g_c_5da1e0;
 int i = 0;
 if (n + 1 >= 4) {
  int lim = n - 3;
  do {
   v *= g_t_5da1e0[i];
   v *= g_t_5da1e0[i+1];
   v *= g_t_5da1e0[i+2];
   v *= g_t_5da1e0[i+3];
   i += 4;
  } while (i <= lim);
 }
 for (; i <= n; ++i) v *= g_t_5da1e0[i];
 return v;
}

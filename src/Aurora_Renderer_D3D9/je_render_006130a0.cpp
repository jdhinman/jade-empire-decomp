// Function: je_render_006130a0
// Address:  0x006130a0 (535 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:12.735Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006130a0
/*
 * Notes:
 * Registers or updates an environment/lighting preset entry at slot  inside the renderer's global  (108 bytes /  per entry) in  (called from ).
 * 
 * **Calling Convention & ABI:**
 * -  (2 stack arguments, caller cleanup via plain ;  is not an input).
 * - Growth loop calls  (, , doubling capacity from 0 -> 8 -> 16 -> ...) until , appending default-constructed 108-byte entries via  ( dwords).
 * - Copies the 32-byte preset name via  (, ).
 * 
 * **Struct Layout ( / 108 bytes):**
 * -  : preset name buffer (default ).
 * - ,  : scalar environment parameters (default , copied from ).
 * -  : 12-byte vector (default , copied after ).
 * -  : 12-byte vector (default , copied before ).
 * -  : 4 blend weights (default  each); summed from  and normalized by  whenever .
 * -  : initialized from global default; copied from .
 * -  : initialized from global default; copied from  and tracked against a global maximum threshold (initialized to  in ) via .
 * -  : default , copied from .
 * -  : default  (preserved from default entry, not overwritten from ).
 * -  : default  (preserved from default entry).
 * -  : default  (preserved from default entry).
 * -  : default , set to  () after name copy.
 * 
 * **Edge Cases & Modding Notes:**
 * - If  sum to ,  will produce  /  because there is no zero-sum guard—mods authoring custom presets must ensure non-zero positive weights (ideally summing to  to skip the division).
 * - Passing a negative  skips the growth loop () and writes out-of-bounds before .
 * - Global  monotonically ratchets upward (starting at ) whenever a preset sets a larger  value, which affects renderer view/fog bounds globally across presets.
 */

#include "je_common.h"

extern float g_defaultNear;
extern float g_defaultFar;
extern float g_maxFarClip;
extern "C" void copy_name(char* dst, const char* src, int maxLen);

struct ZeroVec3 {
    float x, y, z;
    ZeroVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct EnvEntry {
    char name[32];
    float field20;
    float field24;
    ZeroVec3 vec28;
    ZeroVec3 vec34;
    float weight[4];
    float nearClip;
    float farClip;
    float field58;
    float field5c;
    int field60;
    float field64;
    bool valid;

    EnvEntry()
        : nearClip(g_defaultNear)
    {
        name[0] = '\0';
        field20 = 0.0f;
        field24 = 0.0f;
        farClip = g_defaultFar;
        for (int i = 0; i < 4; ++i) {
            weight[i] = 0.25f;
        }
        valid = false;
        field58 = 0.2f;
        field5c = 0.5f;
        field60 = 4;
        field64 = 1.0f;
    }
};

template <typename T>
struct CExoArrayList {
    T* element;
    int num;
    int array_size;

    void Allocate(int newSize);

    void Add(const T& item) {
        if (num == array_size) {
            Allocate(array_size != 0 ? array_size * 2 : 8);
        }
        element[num] = item;
        num++;
    }
};

extern CExoArrayList<EnvEntry> g_envList;

void __cdecl sub_006130a0(int index, const EnvEntry* src) {
    while (index >= g_envList.num) {
        g_envList.Add(EnvEntry());
    }

    EnvEntry* dst = &g_envList.element[index];
    dst->field20 = src->field20;
    dst->field24 = src->field24;
    dst->vec34 = src->vec34;
    dst->vec28 = src->vec28;
    dst->nearClip = src->nearClip;
    dst->farClip = src->farClip;
    dst->field58 = src->field58;

    if (!(g_maxFarClip > dst->farClip)) {
        g_maxFarClip = dst->farClip;
    }

    float sum = 0.0f;
    for (int i = 0; i < 4; ++i) {
        sum += src->weight[i];
        dst->weight[i] = src->weight[i];
    }
    if (sum != 1.0f) {
        float invSum = 1.0f / sum;
        dst->weight[0] *= invSum;
        dst->weight[1] *= invSum;
        dst->weight[2] *= invSum;
        dst->weight[3] *= invSum;
    }

    copy_name(g_envList.element[index].name, src->name, 32);
    g_envList.element[index].valid = true;
}

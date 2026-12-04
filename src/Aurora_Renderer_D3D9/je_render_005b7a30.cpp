// Function: je_render_005b7a30
// Address:  0x005b7a30 (611 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T20:20:05.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b7a30
/*
 * Notes:
 * Compresses an Aurora orientation animation track by pruning redundant interior quaternion keyframes (PruneRedundantOrientKeys, __cdecl). Iterates backwards from index (count - 2) down to 1 over an OrientKeyList whose 0x38-byte entries store timestamp (+0x00) and quaternion components x/y/z/w (+0x04..+0x10). For each triple (qPrev, qCurr, qNext) converted into w/x/y/z QuatWXYZ form, computes the relative rotations qCurr * InvertQuat(qPrev) and qNext * InvertQuat(qCurr) via InvertQuat (0x005c1070), extracts each rotation angle as 2 * atan2(sqrtf(x^2+y^2+z^2), w), wraps angles above pi into [-pi, pi] by subtracting 2*pi, and removes keyframe i via OrientKeyList::Remove (0x005b75a0) whenever both |a1| < 0.0001f and |a2| < 0.0001f. Animation modders importing high-density skeletal tracks or troubleshooting subtle rotation drift can inspect or adjust the 0.0001-radian threshold to control lossless vs lossy orientation keyframe decimation.
 */

#include "je_common.h"
#include <math.h>

struct OrientKey {
    float time;
    float x;
    float y;
    float z;
    float w;
    uint32_t pad[9];
};

struct OrientKeyList {
    OrientKey *data;
    int32_t count;

    void Remove(int32_t index);
};

struct QuatWXYZ {
    float w;
    float x;
    float y;
    float z;

    QuatWXYZ() {}
    QuatWXYZ(float w_, float x_, float y_, float z_) : w(w_), x(x_), y(y_), z(z_) {}
};

extern QuatWXYZ InvertQuat(const QuatWXYZ &q);

static __forceinline QuatWXYZ operator*(const QuatWXYZ &a, const QuatWXYZ &b) {
    return QuatWXYZ(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.y * b.z + a.x * b.w - a.z * b.y,
        a.w * b.y - a.x * b.z + a.z * b.x + a.y * b.w,
        a.x * b.y + a.w * b.z - a.y * b.x + a.z * b.w
    );
}

static __forceinline float QuatAngle(const QuatWXYZ &q) {
    double t = atan2(sqrtf(q.x * q.x + q.y * q.y + q.z * q.z), q.w); return (float)(t + t);;
}

void PruneRedundantOrientKeys(OrientKeyList *list) {
    for (int32_t i = list->count - 2; i > 0; --i) {
        QuatWXYZ qPrev(list->data[i - 1].w, list->data[i - 1].x, list->data[i - 1].y, list->data[i - 1].z);
        QuatWXYZ qCurr(list->data[i].w, list->data[i].x, list->data[i].y, list->data[i].z);
        QuatWXYZ qNext(list->data[i + 1].w, list->data[i + 1].x, list->data[i + 1].y, list->data[i + 1].z);

        float a1 = QuatAngle(qCurr * InvertQuat(qPrev));
        float a2 = QuatAngle(qNext * InvertQuat(qCurr));

        if (a1 > 3.1415927f) {
            a1 -= 6.2831855f;
        }
        if (a2 > 3.1415927f) {
            a2 -= 6.2831855f;
        }
        if ((float)fabs(a1) < 0.0001f && (float)fabs(a2) < 0.0001f) {
            list->Remove(i);
        }
    }
}

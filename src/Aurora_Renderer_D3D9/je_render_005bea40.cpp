// Function: je_render_005bea40
// Address:  0x005bea40 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:10:23.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bea40
/*
 * Notes:
 * CModelGeometry::ParseGeometryLine (0x005bea40, 200 bytes) parses a single ASCII MDL geometry header line in BioWare's Aurora Engine model loader, populating bounding sphere radius, axis-aligned bounding box extents, and recursively dispatching child node definitions.
 * 
 * Parameters & Key Offsets:
 * - Takes const char* szLine (ASCII text line from a model file).
 * - CModelGeometry fields: Vector3 m_vBoundsMin (+0x68..+0x73), Vector3 m_vBoundsMax (+0x74..+0x7f), and float m_fRadius (+0x80).
 * - Uses ExtractLeadingToken (0x005b6600) with _stricmp (0x006b56cc) for case-insensitive keyword matching, sscanf (0x006b29db) for floating-point parsing, strncmp (0x006b2c80) for prefix matching, and ParseModelNode (0x005bdf90) for child nodes.
 * 
 * Algorithm & Side Effects:
 * 1. If leading token matches "radius", parses one float from `szLine + 6` into `m_fRadius`.
 * 2. If leading token matches "bmin", parses three floats from `szLine + 4` into `m_vBoundsMin` via inline `ParseVector3`.
 * 3. If leading token matches "bmax", parses three floats from `szLine + 4` into `m_vBoundsMax` via inline `ParseVector3`.
 * 4. If the line starts with "node" (first 4 bytes), invokes `ParseModelNode(szLine + 4, this)`. Each check is independent (not else-if).
 * 
 * Codegen Notes:
 * Factoring the three-component `sscanf("%f %f %f")` into inline `ParseVector3(const char*, Vector3*)` makes MSVC 7.1 materialize `lea eax, [edi+0x68]` / `[edi+0x74]` once per vector and index `[eax+4]`/`[eax+8]`, reducing `this` reference count below `szLine` so `szLine` colors in `esi` and `this` in `edi`.
 */

#include "je_common.h"

extern "C" {
    int _stricmp(const char* s1, const char* s2);
    int strncmp(const char* s1, const char* s2, unsigned int n);
    int sscanf(const char* buf, const char* fmt, ...);
}

struct CModelGeometry;

extern const char* ExtractLeadingToken(const char* szLine);
extern void ParseModelNode(const char* szLine, CModelGeometry* pGeom);

static inline void ParseVector3(const char* szText, Vector3* pOut) {
    sscanf(szText, "%f %f %f", &pOut->x, &pOut->y, &pOut->z);
}

struct CModelGeometry {
    uint8_t m_pad00[0x68];
    Vector3 m_vBoundsMin; // +0x68
    Vector3 m_vBoundsMax; // +0x74
    float m_fRadius;      // +0x80

    void ParseGeometryLine(const char* szLine);
};

void CModelGeometry::ParseGeometryLine(const char* szLine) {
    if (_stricmp("radius", ExtractLeadingToken(szLine)) == 0) {
        sscanf(szLine + 6, "%f", &m_fRadius);
    }
    if (_stricmp("bmin", ExtractLeadingToken(szLine)) == 0) {
        ParseVector3(szLine + 4, &m_vBoundsMin);
    }
    if (_stricmp("bmax", ExtractLeadingToken(szLine)) == 0) {
        ParseVector3(szLine + 4, &m_vBoundsMax);
    }
    if (strncmp(szLine, "node", 4) == 0) {
        ParseModelNode(szLine + 4, this);
    }
}

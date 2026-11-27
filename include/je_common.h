// Mounted as #include "je_common.h" in the verifier compile sandbox
#pragma once

struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Vector4 { float x, y, z, w; };
struct Quaternion { float x, y, z, w; };
struct Matrix4 { float m[4][4]; };

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
};

struct CResRef {
    char m_resRef[16];
};

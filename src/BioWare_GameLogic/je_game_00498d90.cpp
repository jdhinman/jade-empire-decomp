// Function: je_game_00498d90
// Address:  0x00498d90 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:37:59.489Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498d90
/*
 * Notes:
 * This NWScript command handler applies a named 3D vector/orientation parameter to the active engine subsystem at g_pEngine->GetSubA0() (+0xa0). It pops a CExoString identifier and a zero-initialized 3D Vector via StackPopString and StackPopVector, returning VM error -100 (0xffffff9c) if either pop fails. When g_pEngine->GetSubA0()->m_nCount1EC (+0x1ec, unsigned) is non-zero, it converts the 3 floats (vPos.x, vPos.y, vPos.z) into a 16-byte output structure (such as a quaternion or 4-component vector) via ConvertVec(&vOut, vPos.x, vPos.y, vPos.z) and submits (sName, vOut) to Apply before returning 0.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
};

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

extern void __cdecl ConvertVec(Vec4* pOut, float x, float y, float z);

struct CSubA0 {
    char m_pad0[0x1ec];
    uint32_t m_nCount1EC;

    void Apply(const CExoString& sName, const Vec4& vOut);
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPopVector(Vector* pOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CVirtualMachine* GetVM() { return m_pVM; }
    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CExoString sName;
    Vector vPos;
    CVirtualMachine* pVM = g_pEngine->GetVM();
    if (!pVM->StackPopString(&sName) || !pVM->StackPopVector(&vPos)) {
        return -100;
    }
    if (g_pEngine->GetSubA0()->m_nCount1EC > 0) {
        Vec4 vOut;
        ConvertVec(&vOut, vPos.x, vPos.y, vPos.z);
        g_pEngine->GetSubA0()->Apply(sName, vOut);
    }
    return 0;
}

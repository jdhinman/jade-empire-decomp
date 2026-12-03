// Function: je_ai_00425aa0
// Address:  0x00425aa0 (548 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:41.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425aa0
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp __thiscall walkmesh GFF serialization/cache-write routine (VA 0x00425AA0, 548 bytes, 1 stack arg ret 0x4, 0xd8-byte local frame with VC7.1 /GS security cookie and /EHsc SEH unwinding). It constructs a 0xA0-byte ResGFF object at [esp+0x40] (SEH state 0, placed immediately below the /GS cookie at [esp+0xe0] because it contains a char buffer), followed by two 12-byte ExoString locals (sFilePath at [esp+0x1c], state 1; sDirAlias at [esp+0x10], state 2) and a 4-byte ResStruct index at [esp+0x0c] initialized to -1. It formats the target directory alias via variadic __cdecl je_game_00653fc0, resolves the alias through [g_pExoBase+0x0c]->ResolveAlias(sDirAlias, 0xffff, 0) returning sResolvedDir by value at [esp+0x28] (state 3), and ensures the output directory exists via Win32 CreateDirectoryA(sResolvedDir.CStr(), NULL). It then formats the full output path into sFilePath using sDirAlias.CStr() and a 12-byte by-value copy of *pTag (passed as arg1 at [esp+0xf4]). Next it initializes the GFF header via ResGFF::CreateGFFFile(&resStruct, g_szFileType) (implicitly constructing a temporary ExoString at [esp+0x34], state 4->3), fetches the serializable walkmesh sub-object via this->GetSaveObject(0, 5, 0, 1) (je_game_004601b0) and invokes vtable slot +0x50 (SaveToGFF(&gff, &resStruct)), and finally flushes the GFF payload to disk via ResGFF::WriteGFFFile(sFilePath, 0x809) (resource type 0x809 = 2057). Failure at CreateGFFFile, SaveToGFF, or WriteGFFFile cleanly unwinds all four local objects in reverse construction order (sResolvedDir, sDirAlias, sFilePath, gff) and returns 0; success returns 1. Modders hooking walkmesh caching can intercept resource type 0x809 or the alias manager at [g_pExoBase+0x0c] to redirect or inspect generated pathing cache files.
 */

#include "je_common.h"

struct ExoString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    ExoString();
    ExoString(const char *s);
    ~ExoString();
    const char *CStr();
};

struct ResStruct {
    int32_t m_nIndex;
    ResStruct() : m_nIndex(-1) {}
};

struct ResGFF {
    char m_data[0xa0];

    ResGFF();
    ~ResGFF();
    int32_t CreateGFFFile(ResStruct *pStruct, const ExoString &sFileType);
    int32_t WriteGFFFile(const ExoString &sFileName, uint16_t nResType);
};

struct AliasManager {
    ExoString ResolveAlias(const ExoString &sAlias, uint16_t nResType, int32_t bFlag);
};

struct ExoBase {
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    AliasManager *m_pAliasManager;
};

struct SaveableVtable {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual int32_t SaveToGFF(ResGFF *pGff, ResStruct *pStruct);
};

struct AreaTag12 {
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
};

extern ExoBase *g_pExoBase;
extern const char g_szDirFmt[];
extern const char g_szDirArg[];
extern const char g_szFileFmt[];
extern const char g_szFileType[];

extern "C" {
void __cdecl FormatExoString(ExoString *pOut, const char *szFmt, ...);
__declspec(dllimport) int32_t __stdcall CreateDirectoryA(const char *lpPathName, void *lpSecurityAttributes);
}

struct WalkMesh {
    SaveableVtable *GetSaveObject(int32_t a, int32_t b, int32_t c, int32_t d);
    int32_t sub_00425aa0(const AreaTag12 *pTag);
};

int32_t WalkMesh::sub_00425aa0(const AreaTag12 *pTag) {
    ResGFF gff;
    ExoString sFilePath;
    ExoString sDirAlias;
    ResStruct resStruct;

    FormatExoString(&sDirAlias, g_szDirFmt, g_szDirArg);
    AliasManager *pAlias = g_pExoBase->m_pAliasManager;
    ExoString sResolvedDir = pAlias->ResolveAlias(sDirAlias, 0xffff, 0);
    CreateDirectoryA(sResolvedDir.CStr(), 0);
    FormatExoString(&sFilePath, g_szFileFmt, sDirAlias.CStr(), *pTag);

    if (!gff.CreateGFFFile(&resStruct, g_szFileType)) {
        return 0;
    }

    SaveableVtable *pObj = GetSaveObject(0, 5, 0, 1);
    if (!pObj->SaveToGFF(&gff, &resStruct)) {
        return 0;
    }

    if (!gff.WriteGFFFile(sFilePath, 0x809)) {
        return 0;
    }

    return 1;
}

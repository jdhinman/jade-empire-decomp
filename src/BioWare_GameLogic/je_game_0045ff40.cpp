// Function: je_game_0045ff40
// Address:  0x0045ff40 (621 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:07.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045ff40
/*
 * Notes:
 * BioWare_GameLogic.cpp GFF module serialization method (VA 0x0045FF40, 621 bytes, 205 instructions, __thiscall with 2 stack arguments, ret 0x8, unused this pointer, 0x1c local frame with MSVC /EHsc SEH states 0..2). Given a save-name handle (arg1, [esp+0x38]) and save mode (arg2, [esp+0x3c]), initializes a 4-byte top-level CResStruct handle to -1 ([esp+0x0c]) and a 12-byte BioString path ([esp+0x10]). When nMode != 3, formats the output path using the global app manager (g_pAppManager->m_pServer at +0xa0 -> GetModule() -> CResRef at +0xc -> CStr()) and pName->GetName(). Allocates a 0xa0-byte ResGFF object with virtual destructor (SEH state 1 around operator new/ctor), initializes it via CreateGFFFile(&topStruct, g_szGffType) using implicit const char* -> const BioString& temporary construction at [esp+0x1c] (SEH state 2), retrieves the top-level struct via GetTopLevelStruct(&topStruct), fetches the active module and invokes vtable slot +0x50 (SaveToGFF(pGFF, &topStruct)). If nMode == 3 (in-memory save), writes into the memory buffer at [m_pServer+0x314] (data pointer at +0x4, size at +0xc) via WriteGFFToPointer; otherwise writes to disk via WriteGFFFile(sPath, 0x809). Edge case: if GetTopLevelStruct fails, the function returns 0 directly without deleting pGFF (leaking the 0xa0-byte GFF object), whereas all other failure and success paths delete pGFF via scalar deleting destructor (vtable slot 0, flag 1). Codegen note: using implicit conversion to const BioString&, storing GetModule() in a local pMod, and separating ServerExoApp *pServer = g_pAppManager->m_pServer in the nMode == 3 branch match MSVC 2003 register allocation and lea scheduling across all 205 instructions.
 */

#include "je_common.h"

struct BioString {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;

    BioString();
    BioString(const char *sz);
    ~BioString();
    void Format(const char *fmt, ...);
};

struct NameHandle {
    uint32_t m_a;
    const char *GetName();
};

struct ResRefField {
    char m_resRef[16];
    const char *CStr();
};

struct ResStruct {
    int32_t m_nDataIndex;
};

struct ResGFF {
    uint8_t m_pad[0x9c];
    ResGFF();
    virtual ~ResGFF();
    int32_t CreateGFFFile(ResStruct *pStruct, const BioString &sFileType);
    int32_t GetTopLevelStruct(ResStruct *pStruct);
    int32_t WriteGFFToPointer(void **ppData, uint32_t *pnSize);
    int32_t WriteGFFFile(const BioString &sPath, uint16_t nResType);
};

struct ModuleObj {
    uint8_t m_pad04[0x08];
    ResRefField m_sPathField;
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual int32_t SaveToGFF(ResGFF *pGFF, ResStruct *pStruct);
};

struct MemSaveBuffer {
    uint32_t m_nField00;
    void *m_pData;
    uint32_t m_nField08;
    uint32_t m_nSize;
};

struct ServerExoApp {
    uint8_t m_pad00[0x314];
    MemSaveBuffer *m_pMemBuffer;
    ModuleObj *GetModule();
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    ServerExoApp *m_pServer;
    ServerExoApp *GetServer() { return m_pServer; }
};

extern AppManager *g_pAppManager;
extern const char g_szSavePathFmt[];
extern const char g_szGffType[];

struct SaveController {
    int32_t sub_0045ff40(NameHandle *pName, int32_t nMode);
};

int32_t SaveController::sub_0045ff40(NameHandle *pName, int32_t nMode) {
    ResStruct topStruct;
    topStruct.m_nDataIndex = -1;
    BioString sPath;

    if (nMode != 3) {
        ModuleObj *pMod = g_pAppManager->m_pServer->GetModule();
        sPath.Format(g_szSavePathFmt, pName->GetName(), pMod->m_sPathField.CStr());
    }

    ResGFF *pGFF = new ResGFF();
    if (!pGFF->CreateGFFFile(&topStruct, g_szGffType)) {
        delete pGFF;
        return 0;
    }

    if (!pGFF->GetTopLevelStruct(&topStruct)) {
        return 0;
    }

    ModuleObj *pModule = g_pAppManager->m_pServer->GetModule();
    if (!pModule) {
        delete pGFF;
        return 0;
    }

    if (!pModule->SaveToGFF(pGFF, &topStruct)) {
        delete pGFF;
        return 0;
    }

    if (nMode == 3) {
        ServerExoApp *pServer = g_pAppManager->m_pServer;
        MemSaveBuffer *pBuf = pServer->m_pMemBuffer;
        if (!pBuf || !pGFF->WriteGFFToPointer(&pBuf->m_pData, &pBuf->m_nSize)) {
            delete pGFF;
            return 0;
        }
    } else {
        if (!pGFF->WriteGFFFile(sPath, 0x809)) {
            delete pGFF;
            return 0;
        }
    }

    delete pGFF;
    return 1;
}

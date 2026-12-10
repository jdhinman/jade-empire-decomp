// Function: je_game_004d8540
// Address:  0x004d8540 (760 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:50:31.399Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d8540
/*
 * Notes:
 * Implements CGameObject::LoadObjectState (0x004d8540, 760 bytes), the base GFF deserialization routine that loads common object flags, identity fields, and optional sub-components from a CResGFF/CResStruct record.
 * 
 * Parameters & Key Struct Layout:
 * - this (CGameObject*): uint32_t m_nBitArray (+0x04), uint32_t m_oidObjectId (+0x08), CResRef m_resRef (+0x0c, 16 bytes), CExoString m_sTag (+0x20, 12 bytes).
 * - Virtual component accessors on CGameObject: AsCreature() (+0x28), GetScriptComponent() (+0x74), GetPositionComponent() (+0x78), GetVarTableComponent() (+0x7c), GetEffectComponent() (+0x80), GetTimerComponentA() (+0x84), GetTimerComponentB() (+0x88).
 * - pRes (CResGFF*), pStruct (CResStruct*): GFF reader and current struct handle (ret 0x8).
 * - g_pAppManager->m_pClient->m_nLoadMode (+0x350): skips loading the position component on creatures when m_nLoadMode == 2.
 * 
 * Algorithm & Side Effects:
 * 1. Reads 4-byte raw "BitArray" directly into m_nBitArray (+0x04) via ReadFieldVOID.
 * 2. Reads "ResRef" via ReadFieldCResRef (default "") and assigns it via inline SetResRef(CResRef), then reads "Tag" via ReadFieldCExoString (default "") into m_sTag (+0x20).
 * 3. Conditionally updates bit flags in m_nBitArray when the field exists (bSuccess != 0): bit 0 from "Active" (BYTE), bit 1 from "Untargetable" (dispatched via GetFieldType between ReadFieldBYTE and ReadFieldINT for backwards compatibility), and bit 2 from "Unselectable" (BYTE). Always sets/clears bit 5 (0x20) from "PlotObject" (BYTE).
 * 4. Reads "ObjectId" (DWORD, default g_oidInvalid = 0xffffffff) and updates m_oidObjectId (+0x08) if valid.
 * 5. Sequentially loads each non-null component (script, position unless creature with load mode 2, var table, effect, and both timer components), returning 0 immediately on any component failure or 1 when all succeed.
 * 
 * Compiler Codegen Notes:
 * - Passing "" via default parameter conversion (const CResRef& = "", const CExoString& = "") emits lea+push on the compiler temporary instead of push eax, matching both the exact 0x60 local frame and the scratch-register phase across all 253 instructions (253/253 exact match, /GS cookie from 16-byte CResRef, 2-state SEH for temporary CExoString).
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef(const char* szStr);
    CResRef operator=(const CResRef& resOther);
};

struct CResStruct;

struct CResGFF {
    int32_t GetFieldType(CResStruct* pStruct, const char* szField, int32_t nParam3);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, uint8_t nDefault);
    uint32_t ReadFieldDWORD(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, uint32_t nDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, int32_t nDefault);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, const CResRef& resDefault = "");
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, const CExoString& sDefault = "");
    void* ReadFieldVOID(CResStruct* pStruct, void* pDst, uint32_t nSize, const char* szField, int32_t* pbSuccess, void* pDefault);
};

struct CCreature;

struct CClientExoApp {
    unsigned char m_pad00[0x350];
    int32_t m_nLoadMode; // +0x350
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClient; // +0xa0
};

extern CAppManager* g_pAppManager;
extern const uint32_t g_oidInvalid;

struct CObjectScriptComponent {
    int32_t Load(CResGFF* pRes, CResStruct* pStruct);
};

struct CObjectPositionComponent {
    int32_t Load(CResGFF* pRes, CResStruct* pStruct);
};

struct CObjectVarTableComponent {
    int32_t Load(CResGFF* pRes, CResStruct* pStruct);
};

struct CObjectEffectComponent {
    int32_t Load(CResGFF* pRes, CResStruct* pStruct);
};

struct CObjectTimerComponent {
    int32_t Load(CResGFF* pRes, CResStruct* pStruct);
};

struct CGameObject {
    uint32_t m_nBitArray;     // +0x04
    uint32_t m_oidObjectId;   // +0x08
    CResRef m_resRef;         // +0x0c
    unsigned char m_pad1c[4]; // +0x1c
    CExoString m_sTag;        // +0x20

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CCreature* AsCreature(); // +0x28
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual CObjectScriptComponent* GetScriptComponent();     // +0x74
    virtual CObjectPositionComponent* GetPositionComponent(); // +0x78
    virtual CObjectVarTableComponent* GetVarTableComponent(); // +0x7c
    virtual CObjectEffectComponent* GetEffectComponent();     // +0x80
    virtual CObjectTimerComponent* GetTimerComponentA();      // +0x84
    virtual CObjectTimerComponent* GetTimerComponentB();      // +0x88

    inline void SetResRef(CResRef resRef) {
        m_resRef = resRef;
    }

    int32_t LoadObjectState(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CGameObject::LoadObjectState(CResGFF* pRes, CResStruct* pStruct) {
    int32_t bSuccess;
    CResRef resRef;

    pRes->ReadFieldVOID(pStruct, &m_nBitArray, 4, "BitArray", &bSuccess, 0);

    resRef = pRes->ReadFieldCResRef(pStruct, "ResRef", &bSuccess);
    SetResRef(resRef);

    m_sTag = pRes->ReadFieldCExoString(pStruct, "Tag", &bSuccess);

    int32_t bActive = pRes->ReadFieldBYTE(pStruct, "Active", &bSuccess, 0);
    if (bSuccess) {
        if (bActive) {
            m_nBitArray |= 1;
        } else {
            m_nBitArray &= ~1;
        }
    }

    int32_t bUntargetable;
    if (pRes->GetFieldType(pStruct, "Untargetable", 0) == 0) {
        bUntargetable = pRes->ReadFieldBYTE(pStruct, "Untargetable", &bSuccess, 0);
    } else {
        bUntargetable = pRes->ReadFieldINT(pStruct, "Untargetable", &bSuccess, 0);
    }
    if (bSuccess) {
        if (bUntargetable) {
            m_nBitArray |= 2;
        } else {
            m_nBitArray &= ~2;
        }
    }

    int32_t bUnselectable = pRes->ReadFieldBYTE(pStruct, "Unselectable", &bSuccess, 0);
    if (bSuccess) {
        if (bUnselectable) {
            m_nBitArray |= 4;
        } else {
            m_nBitArray &= ~4;
        }
    }

    if (pRes->ReadFieldBYTE(pStruct, "PlotObject", &bSuccess, 0)) {
        m_nBitArray |= 0x20;
    } else {
        m_nBitArray &= ~0x20;
    }

    uint32_t oid = pRes->ReadFieldDWORD(pStruct, "ObjectId", &bSuccess, g_oidInvalid);
    if (oid != g_oidInvalid) {
        m_oidObjectId = oid;
    }

    CObjectScriptComponent* pScript = GetScriptComponent();
    if (pScript != 0 && !pScript->Load(pRes, pStruct)) {
        return 0;
    }

    if (AsCreature() == 0 || g_pAppManager->m_pClient->m_nLoadMode != 2) {
        CObjectPositionComponent* pPos = GetPositionComponent();
        if (pPos != 0 && !pPos->Load(pRes, pStruct)) {
            return 0;
        }
    }

    CObjectVarTableComponent* pVar = GetVarTableComponent();
    if (pVar != 0 && !pVar->Load(pRes, pStruct)) {
        return 0;
    }

    CObjectEffectComponent* pEff = GetEffectComponent();
    if (pEff != 0 && !pEff->Load(pRes, pStruct)) {
        return 0;
    }

    CObjectTimerComponent* pTimerA = GetTimerComponentA();
    if (pTimerA != 0 && !pTimerA->Load(pRes, pStruct)) {
        return 0;
    }

    CObjectTimerComponent* pTimerB = GetTimerComponentB();
    if (pTimerB != 0 && !pTimerB->Load(pRes, pStruct)) {
        return 0;
    }

    return 1;
}

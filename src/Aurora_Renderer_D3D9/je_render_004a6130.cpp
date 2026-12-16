// Function: je_render_004a6130
// Address:  0x004a6130 (1704 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:18:51.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a6130
/*
 * Notes:
 * CResArea::ParseFile(void*) (VA 0x004a6130, 1,704 bytes, Aurora_Renderer_D3D9.cpp / BioWare static area GFF resource loader) deserializes an area GFF resource into the CResArea object, loading its layout ResRef, area event scripts, room list (with nested sub-entries), auxiliary entry list, and minimap dimensions/texture ResRef. ABI & Register Mapping: __thiscall member receiving CResArea* this in ECX (saved to ESI), 1 unused stack argument (ret 0x4), returning int32_t (1 on success, 0 on failure) in EAX. Uses an 8-byte stack-aligned frame (and esp, 0xfffffff8; sub esp, 0x9c) with a 6-state fs:0 SEH frame covering new[] array allocations and temporary CExoString instances, keeping EBX=-1 and EBP=0 across straight-line sections. Struct Layouts & Callees: CResArea (derived from CResGFF/CResStaticFile) stores void* m_pData (+0x94), CResStaticScriptArray m_ScriptArray (+0xa0, calling SetScript at 0x004a72b0 for slots 0x17, 0x03, 0x00), CResRef m_resAreaLayout (+0x118), CResRef m_resMiniMap (+0x128), int32_t m_nMiniMapHeight (+0x138, default 0x100), int32_t m_nMiniMapWidth (+0x13c, default 0x200), SAreaRoomEntry* m_pRooms (+0x140, stride 0x28), int32_t m_nNumRooms (+0x144), SAreaAuxEntry* m_pAuxEntries (+0x148, stride 0x24), and uint32_t m_nNumAuxEntries (+0x14c). Calls CResGFF helpers GetTopLevelStruct (0x651120), GetStruct (0x651960), GetList (0x6518b0), GetListCount (0x651030), GetListElement (0x651090), ReadFieldCResRef (0x651db0), ReadFieldCExoString (0x651e90), ReadFieldINT (0x651bf0), ReadFieldFLOAT (0x651c70), and ReadFieldBYTE. Edge Cases & Invariants: Rooms after index 0 inherit m_pRooms[0].m_nWidth/m_nHeight if their own fields read 0; empty lists leave pointers null. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Reading the final minimap width, height, and ResRef fields from &topStruct (matching target [esp+0x24] after 3 pushes = orig_esp+0x18) rather than &subStruct gives the exact reference-count ordering of the four 4-byte CResStruct locals (elem1 at 0x14, topStruct at 0x18, elem2 at 0x1c, subStruct at 0x20), while 8-byte CResList (int64_t) and 4-byte-aligned CResRef (uint32_t[4]) preserve the exact 0x9c frame without spurious /GS cookies for a 100% verbatim 484/484 instruction match.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef __int64 int64_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CResRef {
    uint32_t m_nData[4];
    CResRef(const char* szStr);
    CResRef operator=(const CResRef& other);
};

struct CResStruct {
    int32_t m_nStructId;
    CResStruct() : m_nStructId(-1) {}
};

struct CResList {
    int64_t m_nListId;
    CResList() : m_nListId(-1) {}
};

struct SAreaRoomSubEntry {
    CExoString m_sName;
    int32_t m_nFlagB;
    int32_t m_nFlagA;
    SAreaRoomSubEntry();
    ~SAreaRoomSubEntry();
};

struct SAreaRoomEntry {
    CExoString m_sName;
    int32_t m_nWidth;
    int32_t m_nHeight;
    int32_t m_nReserved14;
    int32_t m_nFlags;
    float m_fScale;
    SAreaRoomSubEntry* m_pSubEntries;
    uint32_t m_nSubEntryCount;
    SAreaRoomEntry();
    ~SAreaRoomEntry();
};

struct CResArea;

struct SAreaAuxEntry {
    uint8_t m_pad[0x20];
    int32_t m_nType;
    SAreaAuxEntry();
    ~SAreaAuxEntry();
    void Load(CResArea* pGFF, CResStruct* pStruct);
};

struct CResStaticScriptArray {
    int32_t SetScript(int32_t nSlot, CResArea* pGFF, CResStruct* pStruct, const char* szField);
};

struct CResArea {
    uint8_t m_pad0[0x94];
    void* m_pData;
    uint8_t m_pad1[0xa0 - 0x98];
    CResStaticScriptArray m_ScriptArray;
    uint8_t m_pad2[0x118 - 0xa1];
    CResRef m_resAreaLayout;
    CResRef m_resMiniMap;
    int32_t m_nMiniMapHeight;
    int32_t m_nMiniMapWidth;
    SAreaRoomEntry* m_pRooms;
    int32_t m_nNumRooms;
    SAreaAuxEntry* m_pAuxEntries;
    uint32_t m_nNumAuxEntries;

    __forceinline void* GetData() { return m_pData; }
    int32_t GetTopLevelStruct(CResStruct* pStruct);
    int32_t GetStruct(CResStruct* pOut, CResStruct* pParent, const char* szField);
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szField);
    uint32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pOut, CResList* pList, uint32_t nIndex);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CResRef& def);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoString& def);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, float fDef);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint8_t nDef);

    int32_t ParseFile(void* pUnused);
};

int32_t CResArea::ParseFile(void* pUnused) {
    CResStruct topStruct;
    CResStruct subStruct;
    int32_t bSuccess;

    if (GetData() == 0) {
        return 0;
    }
    if (!GetTopLevelStruct(&topStruct)) {
        return 0;
    }

    {
        CResRef rDef("");
        m_resAreaLayout = ReadFieldCResRef(&topStruct, "AreaLayout", bSuccess, rDef);
    }
    if (!bSuccess) {
        return 0;
    }

    if (!GetStruct(&subStruct, &topStruct, "Scripts")) {
        return 0;
    }

    bSuccess = m_ScriptArray.SetScript(0x17, this, &subStruct, "OnEnter");
    bSuccess = m_ScriptArray.SetScript(0x3, this, &subStruct, "OnExit");
    bSuccess = m_ScriptArray.SetScript(0x0, this, &subStruct, "OnHeartbeat");

    CResList list1;
    CResStruct elem1;
    m_nNumRooms = 0;
    m_pRooms = 0;

    if (GetList(&list1, &topStruct, "RoomList")) {
        int32_t nCount = GetListCount(&list1);
        m_nNumRooms = nCount;
        if (nCount != 0) {
            m_pRooms = new SAreaRoomEntry[nCount];
        }

        for (int32_t i = 0; i < m_nNumRooms; ++i) {
            GetListElement(&elem1, &list1, i);
            {
                CExoString sDef("");
                m_pRooms[i].m_sName = ReadFieldCExoString(&elem1, "RoomName", bSuccess, sDef);
            }
            m_pRooms[i].m_nWidth = ReadFieldINT(&elem1, "Width", bSuccess, 0);
            m_pRooms[i].m_nHeight = ReadFieldINT(&elem1, "Height", bSuccess, 0);
            if (i != 0) {
                if (m_pRooms[i].m_nWidth == 0) {
                    m_pRooms[i].m_nWidth = m_pRooms[0].m_nWidth;
                }
                if (m_pRooms[i].m_nHeight == 0) {
                    m_pRooms[i].m_nHeight = m_pRooms[0].m_nHeight;
                }
            }
            m_pRooms[i].m_nFlags = ReadFieldINT(&elem1, "Flags", bSuccess, 0);
            m_pRooms[i].m_fScale = ReadFieldFLOAT(&elem1, "Scale", bSuccess, 0.0f);
            m_pRooms[i].m_nSubEntryCount = 0;
            m_pRooms[i].m_pSubEntries = 0;

            CResList list2;
            CResStruct elem2;
            m_pRooms[i].m_nSubEntryCount = 0;
            if (GetList(&list2, &elem1, "SubList")) {
                m_pRooms[i].m_nSubEntryCount = GetListCount(&list2);
                m_pRooms[i].m_pSubEntries = 0;
                if (m_pRooms[i].m_nSubEntryCount != 0) {
                    m_pRooms[i].m_pSubEntries = new SAreaRoomSubEntry[m_pRooms[i].m_nSubEntryCount];
                } else {
                    m_pRooms[i].m_pSubEntries = 0;
                }
                for (uint32_t j = 0; j < m_pRooms[i].m_nSubEntryCount; ++j) {
                    GetListElement(&elem2, &list2, j);
                    {
                        CExoString sDef2("");
                        m_pRooms[i].m_pSubEntries[j].m_sName = ReadFieldCExoString(&elem2, "Name", bSuccess, sDef2);
                    }
                    m_pRooms[i].m_pSubEntries[j].m_nFlagA = ReadFieldBYTE(&elem2, "FlagA", bSuccess, 1);
                    m_pRooms[i].m_pSubEntries[j].m_nFlagB = ReadFieldBYTE(&elem2, "FlagB", bSuccess, 1);
                }
            } else {
                m_pRooms[i].m_pSubEntries = 0;
                m_pRooms[i].m_nSubEntryCount = 0;
            }
        }
    }

    m_nNumAuxEntries = 0;
    m_pAuxEntries = 0;
    if (GetList(&list1, &topStruct, "AuxList")) {
        uint32_t nCount2 = GetListCount(&list1);
        m_nNumAuxEntries = nCount2;
        if (nCount2 != 0) {
            m_pAuxEntries = new SAreaAuxEntry[nCount2];
        }
        for (uint32_t k = 0; k < m_nNumAuxEntries; ++k) {
            GetListElement(&elem1, &list1, k);
            m_pAuxEntries[k].m_nType = ReadFieldINT(&elem1, "Type", bSuccess, 0);
            m_pAuxEntries[k].Load(this, &elem1);
        }
    }

    m_nMiniMapWidth = ReadFieldINT(&topStruct, "MiniMapWidth", bSuccess, 0x200);
    m_nMiniMapHeight = ReadFieldINT(&topStruct, "MiniMapHeight", bSuccess, 0x100);
    {
        CResRef rDef2("");
        m_resMiniMap = ReadFieldCResRef(&topStruct, "MiniMap", bSuccess, rDef2);
    }
    return 1;
}

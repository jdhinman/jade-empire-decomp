// Function: je_game_004d8840
// Address:  0x004d8840 (474 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:12:56.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d8840
/*
 * Notes:
 * CSWSObject::SaveObject(CResGFF* pGFF, CResStruct* pStruct) serializes the base fields and optional virtual subcomponents of a game object into a GFF struct, returning 1 on success or 0 on any write failure.
 * 
 * Object layout and virtual component slots:
 * - +0x04 (4 B): CBitArray m_bitArray written as 4-byte VOID field "BitArray".
 * - +0x08 (4 B): unsigned long m_oid written as DWORD "ObjectId" when != OBJECT_INVALID (0xffffffff).
 * - +0x0c (16 B): CResRef m_resRef written as CResRef "ResRef" when non-empty.
 * - +0x20 (12 B): CExoString m_sTag written as CExoString "Tag" when non-empty.
 * - Vtable slots 29..34 (+0x74..+0x88): GetPositionComponent, GetScriptComponent, GetEffectComponent, GetActionComponent, GetLocalVarsComponent, and GetGlobalVarsComponent. Each non-null component has its Save(pGFF, pStruct) invoked; any zero return aborts immediately with 0.
 * 
 * Compiler details: an unused local CResRef triggers a /GS stack cookie and reserves 16 bytes at [esp+0x28]. Using the ternary expression `!(m_sTag == "" ? 1 : WriteFieldCExoString(...))` with implicit CExoString("") avoids MSVC 7.1's conditional-destructor guard flag and emits the exact `mov eax, 1 / sete bl / ~CExoString / test bl, bl` sequence with a 1-state EH frame and shrink-wrapped `push ebx`.
 */

class CResStruct;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* szStr);
    ~CExoString();
    int operator==(const CExoString& rhs);
};

class CResRef {
public:
    char m_szResRef[16];

    CResRef();
    CResRef(const char* szStr);
    int operator==(const CResRef& rhs);
};

class CResGFF {
public:
    int WriteFieldVOID(CResStruct* pStruct, void* pData, unsigned long nSize, const char* szLabel);
    int WriteFieldCResRef(CResStruct* pStruct, CResRef& resRef, const char* szLabel);
    int WriteFieldCExoString(CResStruct* pStruct, CExoString& sStr, const char* szLabel);
    int WriteFieldDWORD(CResStruct* pStruct, unsigned long nVal, const char* szLabel);
};

class CObjectPositionComponent {
public:
    int Save(CResGFF* pGFF, CResStruct* pStruct);
};

class CObjectScriptComponent {
public:
    int Save(CResGFF* pGFF, CResStruct* pStruct);
};

class CObjectEffectComponent {
public:
    int Save(CResGFF* pGFF, CResStruct* pStruct);
};

class CObjectActionComponent {
public:
    int Save(CResGFF* pGFF, CResStruct* pStruct);
};

class CObjectVarTableComponent {
public:
    int Save(CResGFF* pGFF, CResStruct* pStruct);
};

extern unsigned long OBJECT_INVALID;

class CBitArray {
public:
    unsigned long m_nBits;
};

class CSWSObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual CObjectPositionComponent* GetPositionComponent();   // +0x74 (slot 29)
    virtual CObjectScriptComponent* GetScriptComponent();       // +0x78 (slot 30)
    virtual CObjectEffectComponent* GetEffectComponent();       // +0x7c (slot 31)
    virtual CObjectActionComponent* GetActionComponent();       // +0x80 (slot 32)
    virtual CObjectVarTableComponent* GetLocalVarsComponent();  // +0x84 (slot 33)
    virtual CObjectVarTableComponent* GetGlobalVarsComponent(); // +0x88 (slot 34)

    CBitArray m_bitArray;           // +0x04
    unsigned long m_oid;            // +0x08
    CResRef m_resRef;               // +0x0c
    unsigned char m_pad1C[0x04];    // +0x1c
    CExoString m_sTag;              // +0x20

    int SaveObject(CResGFF* pGFF, CResStruct* pStruct);
};

int CSWSObject::SaveObject(CResGFF* pGFF, CResStruct* pStruct) {
    CResRef resTemp;

    CBitArray* pBitArray = &m_bitArray;
    if (pBitArray) {
        if (!pGFF->WriteFieldVOID(pStruct, pBitArray, 4, "BitArray")) {
            return 0;
        }
    }

    if (!(m_resRef == "" || pGFF->WriteFieldCResRef(pStruct, m_resRef, "ResRef"))) {
        return 0;
    }

    if (!(m_sTag == "" ? 1 : pGFF->WriteFieldCExoString(pStruct, m_sTag, "Tag"))) {
        return 0;
    }

    if (m_oid != OBJECT_INVALID && !pGFF->WriteFieldDWORD(pStruct, m_oid, "ObjectId")) {
        return 0;
    }

    CObjectPositionComponent* pPos = GetPositionComponent();
    if (pPos && !pPos->Save(pGFF, pStruct)) {
        return 0;
    }

    CObjectScriptComponent* pScript = GetScriptComponent();
    if (pScript && !pScript->Save(pGFF, pStruct)) {
        return 0;
    }

    CObjectEffectComponent* pEffect = GetEffectComponent();
    if (pEffect && !pEffect->Save(pGFF, pStruct)) {
        return 0;
    }

    CObjectActionComponent* pAction = GetActionComponent();
    if (pAction && !pAction->Save(pGFF, pStruct)) {
        return 0;
    }

    CObjectVarTableComponent* pLocalVars = GetLocalVarsComponent();
    if (pLocalVars && !pLocalVars->Save(pGFF, pStruct)) {
        return 0;
    }

    CObjectVarTableComponent* pGlobalVars = GetGlobalVarsComponent();
    if (pGlobalVars && !pGlobalVars->Save(pGFF, pStruct)) {
        return 0;
    }

    return 1;
}

// Function: je_ui_0046c980
// Address:  0x0046c980 (1042 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:41:59.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046c980
/*
 * Notes:
 * CStyleDescriptor::LoadWeapon (0x0046c980, 1,042 B) allocates and loads the weapon models and attachments for a combat style's right-hand and left-hand weapon slots, rolling back and asserting on load failure (defined in .\cstyledescriptor.cpp, __thiscall, 0 stack args).
 * 
 * Parameters & Key Offsets:
 * - `this` (CStyleDescriptor): m_pRefCount (+0xc8, heap-allocated 4-byte CWeaponRefCount initialized to 1), m_pRightHandModels (+0xcc, array of 0x58-byte CWeaponModel), m_pRightHandAttachments (+0xd0, array of 0x2c-byte CWeaponAttachment), m_pLeftHandModels (+0xd4), m_pLeftHandAttachments (+0xd8), m_RightHandSlot (+0xdc, 0x14-byte CWeaponSlotInfo containing 16-byte CResRef m_resModel and int m_nCount at +0x10), and m_LeftHandSlot (+0xf0).
 * - CWeaponModel has its virtual destructor at vtable slot 1 (+0x04) and virtual LoadModel(CResRef, int) at slot 6 (+0x18); CWeaponAttachment has its virtual destructor at vtable slot 0 (+0x00) and AttachToModel(CWeaponModel*, int).
 * 
 * Algorithm & Side Effects:
 * - Unloads existing right-hand weapons via UnloadRightHandWeapons(), nulls m_pRightHandModels/Attachments, vector-deletes m_pLeftHandModels and m_pLeftHandAttachments if non-null, and nulls both left-hand pointers.
 * - If m_RightHandSlot.m_nCount > 0, allocates a new CWeaponRefCount(1) and arrays of CWeaponModel[count] and CWeaponAttachment[count] under SEH states 0 and 1.
 * - If m_LeftHandSlot.m_nCount > 0, allocates arrays of CWeaponModel[count] and CWeaponAttachment[count] under SEH states 2 and 3.
 * - Loops i = 0..count-1 for both right-hand and left-hand slots, bitwise-ANDing bSuccess with LoadModel(resModel, 0xff) and AttachToModel(&models[i], 1).
 * - If bSuccess != 1, triggers an assertion ("CStyleDescriptor::LoadWeapon(): Couldn't load model" at line 0x3b5 of .\cstyledescriptor.cpp), repeats the unload/delete[] cleanup, clears m_RightHandSlot (CResRef = 0, count = 0), and returns bSuccess.
 * 
 * Compiler Codegen Notes:
 * - Declaring the shared loop index `int i;` before `int bSuccess = 1;` places `i` at `[esp+0x10]` and `bSuccess` at `[esp+0x14]` across both loops.
 * - Encapsulating the slot reset in `CWeaponSlotInfo::Clear()` causes MSVC 7.1 to emit `add esi, 0xdc` followed by `mov [esi+0x10], edi`, matching all 307 instructions exactly.
 */

struct CExoAssertHandler {
    void HandleAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssertHandler* m_pAssertHandler; // +0x08
};

extern CExoBase* g_pExoBase;

struct CResRef {
    int m_nData[4]; // 0x10 bytes

    CResRef operator=(const char* szStr);
};

struct CWeaponSlotInfo {
    CResRef m_resModel; // +0x00
    int m_nCount;       // +0x10

    void Clear() {
        m_resModel = (const char*)0;
        m_nCount = 0;
    }
};

struct CWeaponRefCount {
    int m_nCount;
    CWeaponRefCount() : m_nCount(1) {}
};

struct CWeaponModel {
    virtual void VFunc00();
    virtual ~CWeaponModel();             // +0x04 (slot 1)
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual int LoadModel(CResRef resModel, int nFlags); // +0x18 (slot 6)

    unsigned char m_pad04[0x54];         // total 0x58 bytes

    CWeaponModel();
};

struct CWeaponAttachment {
    virtual ~CWeaponAttachment();        // +0x00 (slot 0)

    unsigned char m_pad04[0x28];         // total 0x2c bytes

    CWeaponAttachment();
    int AttachToModel(CWeaponModel* pModel, int bFlag);
};

struct CStyleDescriptor {
    unsigned char m_pad00[0xc8];
    CWeaponRefCount* m_pRefCount;              // +0xc8
    CWeaponModel* m_pRightHandModels;          // +0xcc
    CWeaponAttachment* m_pRightHandAttachments;// +0xd0
    CWeaponModel* m_pLeftHandModels;           // +0xd4
    CWeaponAttachment* m_pLeftHandAttachments; // +0xd8
    CWeaponSlotInfo m_RightHandSlot;           // +0xdc (0x14 bytes)
    CWeaponSlotInfo m_LeftHandSlot;            // +0xf0 (0x14 bytes)

    void UnloadRightHandWeapons();
    int LoadWeapon();
};

int CStyleDescriptor::LoadWeapon()
{
    int i;
    int bSuccess = 1;

    UnloadRightHandWeapons();
    m_pRightHandModels = 0;
    m_pRightHandAttachments = 0;
    if (m_pLeftHandModels != 0) {
        delete[] m_pLeftHandModels;
    }
    if (m_pLeftHandAttachments != 0) {
        delete[] m_pLeftHandAttachments;
    }
    m_pLeftHandModels = 0;
    m_pLeftHandAttachments = 0;

    if (m_RightHandSlot.m_nCount > 0) {
        m_pRefCount = new CWeaponRefCount();
        m_pRightHandModels = new CWeaponModel[m_RightHandSlot.m_nCount];
        m_pRightHandAttachments = new CWeaponAttachment[m_RightHandSlot.m_nCount];
    }
    if (m_LeftHandSlot.m_nCount > 0) {
        m_pLeftHandModels = new CWeaponModel[m_LeftHandSlot.m_nCount];
        m_pLeftHandAttachments = new CWeaponAttachment[m_LeftHandSlot.m_nCount];
    }

    for (i = 0; i < m_RightHandSlot.m_nCount; i++) {
        bSuccess &= m_pRightHandModels[i].LoadModel(m_RightHandSlot.m_resModel, 0xff);
        bSuccess &= m_pRightHandAttachments[i].AttachToModel(&m_pRightHandModels[i], 1);
    }

    for (i = 0; i < m_LeftHandSlot.m_nCount; i++) {
        bSuccess &= m_pLeftHandModels[i].LoadModel(m_LeftHandSlot.m_resModel, 0xff);
        bSuccess &= m_pLeftHandAttachments[i].AttachToModel(&m_pLeftHandModels[i], 1);
    }

    if (bSuccess != 1) {
        g_pExoBase->m_pAssertHandler->HandleAssert(0x3b5, ".\\cstyledescriptor.cpp", "CStyleDescriptor::LoadWeapon(): Couldn't load model");
        UnloadRightHandWeapons();
        m_pRightHandModels = 0;
        m_pRightHandAttachments = 0;
        if (m_pLeftHandModels != 0) {
            delete[] m_pLeftHandModels;
        }
        if (m_pLeftHandAttachments != 0) {
            delete[] m_pLeftHandAttachments;
        }
        m_pLeftHandModels = 0;
        m_pLeftHandAttachments = 0;
        m_RightHandSlot.Clear();
    }

    return bSuccess;
}

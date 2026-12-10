// Function: je_crt_0049d470
// Address:  0x0049d470 (667 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:48:55.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049d470
/*
 * Notes:
 * Implements CNWVirtualMachineCommands::ExecuteCommandGetFirstOrNextEffect (0x0049d470, 667 bytes), the Aurora scripting VM command handler implementing both GetFirstEffect (nCommandId == 0x55) and GetNextEffect.
 * 
 * Parameters & Key Struct Layout:
 * - nCommandId (0x55 for GetFirstEffect, otherwise GetNextEffect), nParameters: standard VM command handler signature (ret 0x8).
 * - CGameObject: virtual HasEffects() (vtable +0x68) and GetEffectList() (vtable +0x80).
 * - CObjectEffectList: CExoArrayList<CGameEffect*> m_aEffects (+0x10: m_nCount at +0x00, m_nAllocated at +0x04, m_pElements at +0x08) and uint16_t m_nEffectIndex (+0x40).
 * - CGameEffect (0x100 bytes, non-virtual destructor): uint16_t m_nType (+0x08), uint16_t m_nSubType (+0x0a, low 3 bits mask subtype), int32_t m_bShowIcon (+0x24). Uses integer fields rather than byte padding arrays so local stack CGameEffect does not emit a /GS cookie.
 * 
 * Algorithm & Side Effects:
 * 1. Pops target oidObject from CVirtualMachine; returns -100 (0xffffff9c) on pop failure.
 * 2. Resolves pObject via CClientExoApp::GetGameObject. When lookup succeeds and pObject->HasEffects() is true, resets m_nEffectIndex to 0 for GetFirstEffect (0x55) or resumes from the stored index for GetNextEffect.
 * 3. Scans m_aEffects starting at nIdx for the first effect with m_bShowIcon != 0, type != g_nEffectTypeInvalid (9), and either subtype == g_nEffectSubTypeSupernatural (2) or IsScriptVisible() != 0.
 * 4. If found, returns that effect pointer and advances m_nEffectIndex to nIdx + 1. Otherwise resets m_nEffectIndex to 0, heap-allocates a temporary invalid CGameEffect(1) with m_nType = g_nEffectTypeNone (0), pushes it onto the VM stack as engine structure 0, and deletes the temporary copy.
 * 5. If object lookup fails or the object has no effect list, constructs a stack-local empty CGameEffect(1) (SEH state 1) with type g_nEffectTypeNone and pushes it onto the VM stack, returning -99 (0xffffff9d) on push failure or 0 on success.
 * 
 * Compiler Codegen Notes:
 * - Passing uint32_t oidObject to const int32_t& creates a scalar compiler temporary that shares the stack slot with bFromList and operator new's pointer temp, yielding the exact 0x110 frame size.
 * - Inline CExoArrayList::operator[] (with exobase.h:0x72b bounds assert) causes MSVC 7.1 to inline the first bounds-checked access inside the loop and emit out-of-line calls for the four subsequent accesses, matching the original binary 100% (189/189 insns).
 */

struct CExoDebug {
    void LogAssertion(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;
extern const uint8_t g_nGameObjectSuccess;
extern const uint16_t g_nEffectTypeNone;
extern const uint32_t g_nEffectTypeInvalid;
extern const uint16_t g_nEffectSubTypeSupernatural;

struct CGameEffect {
    int32_t m_nIdLo;
    int32_t m_nIdHi;
    uint16_t m_nType;     // +0x08
    uint16_t m_nSubType;  // +0x0a
    int32_t m_nPad0c[6];
    int32_t m_bShowIcon;  // +0x24
    int32_t m_nPad28[54]; // total size = 0x100

    CGameEffect(int32_t bGenId);
    ~CGameEffect();
    int32_t IsScriptVisible();
    inline uint16_t GetType() { return m_nType; }
    inline uint16_t GetSubType() { return m_nSubType & 7; }
};

template <class T>
struct CExoArrayList {
    int32_t m_nCount;     // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pElements;       // +0x08

    inline int32_t GetCount() { return m_nCount; }
    inline T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->LogAssertion(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0
            );
        }
        return m_pElements[nIndex];
    }
};

struct CObjectEffectList {
    unsigned char m_pad00[0x10];
    CExoArrayList<CGameEffect*> m_aEffects; // +0x10
    unsigned char m_pad1c[0x24];
    uint16_t m_nEffectIndex; // +0x40

    inline CExoArrayList<CGameEffect*>* GetEffects() { return &m_aEffects; }
};

struct CGameObject {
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
    virtual void VFunc28();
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
    virtual int32_t HasEffects(); // +0x68
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual CObjectEffectList* GetEffectList(); // +0x80
};

struct CClientExoApp {
    uint8_t GetGameObject(const int32_t& oid, CGameObject** ppObj);
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOid);
    int32_t StackPushEngineStructure(int32_t nStructId, void* pStruct);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CClientExoApp* m_pClient;           // +0xa0

    inline CClientExoApp* GetClient() { return m_pClient; }
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandGetFirstOrNextEffect(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetFirstOrNextEffect(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }

    CGameObject* pObject;
    uint8_t nStatus = g_pAppManager->GetClient()->GetGameObject(oidObject, &pObject);
    if (nStatus == g_nGameObjectSuccess && pObject != 0 && pObject->HasEffects()) {
        int32_t bFromList = 1;
        if (pObject != 0) {
            uint16_t nIdx;
            if (nCommandId == 0x55) {
                pObject->GetEffectList()->m_nEffectIndex = 0;
                nIdx = 0;
            } else {
                nIdx = pObject->GetEffectList()->m_nEffectIndex;
            }

            CExoArrayList<CGameEffect*>* pEffects = pObject->GetEffectList()->GetEffects();
            while ((int32_t)nIdx < pEffects->m_nCount) {
                if ((*pEffects)[nIdx]->m_bShowIcon != 0 &&
                    (*pEffects)[nIdx]->GetType() != g_nEffectTypeInvalid &&
                    ((*pEffects)[nIdx]->GetSubType() == g_nEffectSubTypeSupernatural ||
                     (*pEffects)[nIdx]->IsScriptVisible())) {
                    break;
                }
                nIdx++;
            }

            CGameEffect* pEffect;
            if ((int32_t)nIdx >= pEffects->GetCount()) {
                pObject->GetEffectList()->m_nEffectIndex = 0;
                pEffect = new CGameEffect(1);
                pEffect->m_nType = g_nEffectTypeNone;
                bFromList = 0;
            } else {
                pEffect = (*pEffects)[nIdx];
                pObject->GetEffectList()->m_nEffectIndex = nIdx + 1;
            }

            int32_t nErr = 0;
            if (!pVM->StackPushEngineStructure(0, pEffect)) {
                nErr = -99;
            }

            if (!bFromList && pEffect != 0) {
                delete pEffect;
            }

            if (nErr != 0) {
                return nErr;
            }
            goto done;
        }
    }

    {
        CGameEffect emptyEffect(1);
        emptyEffect.m_nType = g_nEffectTypeNone;
        if (!pVM->StackPushEngineStructure(0, &emptyEffect)) {
            return -99;
        }
    }
done:
    return 0;
}

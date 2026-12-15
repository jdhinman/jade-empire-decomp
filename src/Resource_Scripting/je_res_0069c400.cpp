// Function: je_res_0069c400
// Address:  0x0069c400 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:29:07.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069c400
/*
 * Notes:
 * Subsystem & Role:
 * Resource_Scripting.cpp — Default constructor for CResScriptHelper (a BioWare Aurora Engine CResHelper specialization used by the scripting subsystem to manage compiled script resources).
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, 0 stack arguments): pointer to the CResScriptHelper instance being constructed; returned in EAX.
 * - `+0x00`: vtable pointer (initialized first to the CResHelperBase vtable during the inlined base constructor, then updated to the CResScriptHelper derived vtable).
 * - `+0x04`: `int m_bAutoRequest` — flag indicating whether the resource should be automatically requested from the resource manager; cleared to 0.
 * - `+0x08`: `void* m_pRes` — pointer to the bound resource object (e.g., CResNCS); cleared to nullptr.
 * - `+0x0c`: `CResRef m_cResRef` (16 bytes, `+0x0c..+0x1b`) — 16-byte fixed-length resource reference name.
 * 
 * Algorithm & Side Effects:
 * The derived constructor inlines `CResHelperBase::CResHelperBase()`, which sets the base vtable, invokes the out-of-line `CResRef::CResRef()` default constructor on `m_cResRef`, clears `m_pRes` to 0, assigns the empty string `""` via `CResRef::operator=(const char*)`, and clears `m_bAutoRequest` to 0. Finally, the derived constructor installs the `CResScriptHelper` vtable and returns `this`.
 * 
 * Compiler Codegen Notes:
 * `CResRef::operator=(const char*)` returns a `CResRef` by value, causing MSVC 7.1 to allocate a 16-byte temporary (`sub esp, 0x10`) and pass its address as a hidden first parameter. Because `m_pRes = 0` is in the constructor body rather than the member initializer list, its store is scheduled after `CResRef::CResRef()` and interleaved with the `operator=` argument setup. No SEH frame is emitted because `CResRef` has a trivial destructor.
 */

class CResRef {
public:
    char m_resRef[16];
    CResRef();
    CResRef operator=(const char* sName);
};

class CResHelperBase {
public:
    int m_bAutoRequest;
    void* m_pRes;
    CResRef m_cResRef;

    CResHelperBase()
    {
        m_pRes = 0;
        m_cResRef = "";
        m_bAutoRequest = 0;
    }

    virtual ~CResHelperBase();
};

class CResScriptHelper : public CResHelperBase {
public:
    CResScriptHelper();
    virtual ~CResScriptHelper();
};

CResScriptHelper::CResScriptHelper()
{
}

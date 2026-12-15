// Function: je_game_00680950
// Address:  0x00680950 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:29:41.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00680950
/*
 * Notes:
 * Constructor for `CExoResourceHelper`, a dynamic-type BioWare Aurora Engine resource helper derived from `CResHelperBase`.
 * 
 * Role and Subsystem:
 * `CExoResourceHelper` manages on-demand loading and lifetime tracking for engine resources whose resource type and load mode are specified dynamically at runtime rather than fixed at compile time via a template parameter. Callers instantiate it on the stack or as an embedded member before requesting resource data by `CResRef`, resource type, and load mode.
 * 
 * Object Layout and Field Offsets:
 * - `0x00`: vtable pointer (initialized to `CResHelperBase` during base construction, then overwritten with `CExoResourceHelper` vtable)
 * - `0x04`: `int m_bAutoRequest` (inherited from `CResHelperBase`; initialized to `0`)
 * - `0x08`: `CRes* m_pRes` (inherited from `CResHelperBase`; initialized to `NULL`)
 * - `0x0C`..`0x1B`: `CResRef m_cResRef` (16-byte Aurora resource reference; default-constructed and then assigned the empty string `""`)
 * - `0x1C`: `int m_bLoaded` (tracks whether resource data is currently demanded/loaded; initialized to `0`)
 * - `0x20`: `uint16_t m_nResourceType` (active resource type ID; initialized to `0`)
 * - `0x22`: `uint8_t m_nLoadMode` (active load mode/flags byte; initialized to `0`)
 * 
 * Initialization Flow and Edge Cases:
 * 1. Installs the `CResHelperBase` vtable and default-constructs `m_cResRef` (zeroing all 16 bytes).
 * 2. Clears `m_pRes` to `NULL` and assigns `""` to `m_cResRef` via `CResRef::operator=(const char*)`, which returns a `CResRef` temporary by value into a 16-byte stack return buffer (`sub esp, 0x10`).
 * 3. Clears `m_bAutoRequest`, `m_bLoaded`, `m_nResourceType`, and `m_nLoadMode` to zero and installs the `CExoResourceHelper` vtable.
 * 4. Returns `this` in `EAX`. Because `m_bLoaded` starts at `0`, the destructor safely skips calling `m_pRes->OnResourceFreed()` if no resource is ever loaded.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2 /EHsc`) inlines `CResHelperBase::CResHelperBase()`, reuses a single zeroed register (`ebx`) for all scalar member initializations (`dword`, `word`, and `byte` stores), schedules the derived vtable store after the scalar member zero-stores, and omits an SEH unwind frame because no potentially throwing calls occur after base-class construction completes.
 */

struct CRes;

class CResRef {
public:
    char m_resRef[16];

    CResRef();
    CResRef operator=(const char* pszResRef);
};

class CResHelperBase {
public:
    int m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    CResHelperBase() {
        m_pRes = 0;
        m_cResRef = "";
        m_bAutoRequest = 0;
    }

    virtual ~CResHelperBase();
};

class CExoResourceHelper : public CResHelperBase {
public:
    int m_bLoaded;
    uint16_t m_nResourceType;
    uint8_t m_nLoadMode;

    CExoResourceHelper();
    virtual ~CExoResourceHelper();
};

CExoResourceHelper::CExoResourceHelper()
    : CResHelperBase()
{
    m_bLoaded = 0;
    m_nResourceType = 0;
    m_nLoadMode = 0;
}

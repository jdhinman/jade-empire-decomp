// Function: je_res_0069bcb0
// Address:  0x0069bcb0 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:54:34.529Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069bcb0
/*
 * Notes:
 * Script compiler constructor (`CScriptCompiler::CScriptCompiler`, `__thiscall`, `ret`) that constructs embedded resource, error-string, and symbol-table subobjects and zeroes compiler state fields.
 * 
 * Class Layout & Subobjects:
 * - `+0x08..+0x9c`: 38 `uint32_t` compiler state and table fields (leave `+0x00` and `+0x04` uninitialized in this constructor).
 * - `m_sourceFile` (`+0xa0`, `CScriptSourceFile` inheriting `CResHelperBase`): inlined base constructor installs the `CResHelperBase` vtable, default-constructs `CExoResRef m_resRef` (`+0xac`, 16 bytes), zeroes `m_pRes` (`+0xa8`), assigns `m_resRef = ""` (returning a temporary `CExoResRef` by value into the `0x10`-byte stack buffer), zeroes `m_bAutoRequest` (`+0xa4`), then installs the `CScriptSourceFile` vtable and zeroes `m_nSourceFlags` (`+0xbc`).
 * - `m_sErrorText` (`+0xc0`, 12-byte `CExoStringEx`): default-constructed under MSVC 7.1 `/EHsc` state `0`, then assigned `""` (`CExoStringEx::operator=(const char*)`) in the constructor body.
 * - `m_symbolTable` (`+0xcc`, `CScriptSymbolTable`): constructed under EH state `1` before entering the constructor body (EH state `2`).
 * 
 * Codegen Details:
 * - Zeroing `+0x08..+0x78` (with `+0x48` before `+0x44`) prior to `m_sErrorText = ""` and `+0x7c..+0x9c` afterward lets MSVC 7.1 hoist `push ""` and `mov ecx, ebx` ahead of the first zero-store block, matching all 82 instructions exactly.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocatorId;

    CExoStringEx();
    ~CExoStringEx();
    CExoStringEx& operator=(const char* szStr);
};

struct CExoResRef {
    uint32_t m_nData[4];

    CExoResRef();
    CExoResRef operator=(const char* szResRef);
};

struct CResHelperBase {
    uint32_t m_bAutoRequest;
    void* m_pRes;
    CExoResRef m_resRef;

    CResHelperBase() : m_resRef() {
        m_pRes = 0;
        m_resRef = "";
        m_bAutoRequest = 0;
    }
    virtual ~CResHelperBase();
};

struct CScriptSourceFile : public CResHelperBase {
    uint32_t m_nSourceFlags;

    CScriptSourceFile() : CResHelperBase() {
        m_nSourceFlags = 0;
    }
    virtual ~CScriptSourceFile();
};

struct CScriptSymbolTable {
    uint32_t m_nDummy;

    CScriptSymbolTable();
    ~CScriptSymbolTable();
};

struct CScriptCompiler {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    uint32_t m_nField20;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2C;
    uint32_t m_nField30;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_nField40;
    uint32_t m_nField44;
    uint32_t m_nField48;
    uint32_t m_nField4C;
    uint32_t m_nField50;
    uint32_t m_nField54;
    uint32_t m_nField58;
    uint32_t m_nField5C;
    uint32_t m_nField60;
    uint32_t m_nField64;
    uint32_t m_nField68;
    uint32_t m_nField6C;
    uint32_t m_nField70;
    uint32_t m_nField74;
    uint32_t m_nField78;
    uint32_t m_nField7C;
    uint32_t m_nField80;
    uint32_t m_nField84;
    uint32_t m_nField88;
    uint32_t m_nField8C;
    uint32_t m_nField90;
    uint32_t m_nField94;
    uint32_t m_nField98;
    uint32_t m_nField9C;
    CScriptSourceFile m_sourceFile;    // +0xa0
    CExoStringEx m_sErrorText;         // +0xc0
    CScriptSymbolTable m_symbolTable;  // +0xcc

    CScriptCompiler();
};

CScriptCompiler::CScriptCompiler()
    : m_sourceFile(), m_sErrorText(), m_symbolTable() {
    m_nField08 = 0;
    m_nField0C = 0;
    m_nField10 = 0;
    m_nField14 = 0;
    m_nField18 = 0;
    m_nField1C = 0;
    m_nField20 = 0;
    m_nField24 = 0;
    m_nField28 = 0;
    m_nField2C = 0;
    m_nField30 = 0;
    m_nField34 = 0;
    m_nField38 = 0;
    m_nField3C = 0;
    m_nField40 = 0;
    m_nField48 = 0;
    m_nField44 = 0;
    m_nField4C = 0;
    m_nField50 = 0;
    m_nField54 = 0;
    m_nField58 = 0;
    m_nField5C = 0;
    m_nField60 = 0;
    m_nField64 = 0;
    m_nField68 = 0;
    m_nField6C = 0;
    m_nField70 = 0;
    m_nField74 = 0;
    m_nField78 = 0;
    m_sErrorText = "";
    m_nField7C = 0;
    m_nField80 = 0;
    m_nField84 = 0;
    m_nField88 = 0;
    m_nField8C = 0;
    m_nField90 = 0;
    m_nField94 = 0;
    m_nField98 = 0;
    m_nField9C = 0;
}

#pragma once
#include <windows.h>
#include <Psapi.h>
#include "../util/scan.h"
#include "../util/logger.h"

namespace il2cpp_offsets
{
    static inline HMODULE module_base;
    static inline DWORD module_size;

    // direct pattern
#define PATTERN(pattern)  reinterpret_cast<PVOID>(scan::find_pattern(pattern, reinterpret_cast<char*>(module_base), module_size))

    // xref pattern for short call (call ?? ?? ?? ??)
#define PATTERN_CALL(pattern) reinterpret_cast<PVOID>(scan::find_pattern_xref(pattern, reinterpret_cast<char*>(module_base), module_size, 1, 5))

    // load from exports
#define IMPORT(name) reinterpret_cast<PVOID>(scan::import(name))

    // worse case scenario, static offset from the exported address to skip the protection
#define IMPORT_OFFSET(name, offset) reinterpret_cast<PVOID>(scan::import(name) + (offset))

    static inline PVOID il2cpp_class_from_name;
    static inline PVOID il2cpp_class_get_nested_types;
    static inline PVOID il2cpp_class_get_field_from_name;
    static inline PVOID il2cpp_class_get_method_from_name;
    static inline PVOID il2cpp_domain_get;
    static inline PVOID il2cpp_domain_get_assemblies;
    static inline PVOID il2cpp_field_static_get_value;
    static inline PVOID il2cpp_field_static_set_value;
    static inline PVOID il2cpp_string_new;
    static inline PVOID il2cpp_type_get_object;

    inline void init()
    {
        logger::info("Loading Il2CPP API");

        module_base = GetModuleHandleA("GameAssembly.dll");
        MODULEINFO info = {};
        GetModuleInformation(GetCurrentProcess(), module_base, &info, sizeof(MODULEINFO));
        module_size = info.SizeOfImage;

        il2cpp_class_from_name = IMPORT("il2cpp_class_from_name");
        il2cpp_class_get_nested_types = IMPORT("il2cpp_class_get_nested_types");
        il2cpp_class_get_field_from_name = IMPORT("il2cpp_class_get_field_from_name");
        il2cpp_class_get_method_from_name = IMPORT("il2cpp_class_get_method_from_name");
        il2cpp_domain_get = IMPORT("il2cpp_domain_get");
        il2cpp_domain_get_assemblies = IMPORT("il2cpp_domain_get_assemblies");
        il2cpp_field_static_get_value = IMPORT("il2cpp_field_static_get_value");
        il2cpp_field_static_set_value = IMPORT("il2cpp_field_static_set_value");
        il2cpp_string_new = IMPORT("il2cpp_string_new");
        il2cpp_type_get_object = IMPORT("il2cpp_type_get_object");

        logger::info("Il2CPP API Loaded");
    }
}

#pragma once

// Some concat macros that i do not understand xxd
// OK basically, it prevents the name redefinition via generating a compile time name
// This will be used with __LINE__ to generate names with line number
#define DIAG_CONCAT_IMPL(a, b) a##b
#define DIAG_CONCAT(a, b) DIAG_CONCAT_IMPL(a, b)

// This macro adds the diag value into its own DiagnosticCollector with a given type of diag
#define DIAGNOSTIC_ADD(ptr, diag) DiagnosticCollector<decltype(diag)>::SafeAdd(ptr, diag)

// This macro initializes the local collector and updating the global one.
// While destructing, it deletes the dangling pointer of global one.
// _THROWS makes the collector to throw the given diag value while adding
#define DIAGNOSTIC_INIT(type, global)                              \
    DiagnosticCollector<type> DIAG_CONCAT(_diag_local_, __LINE__); \
    ScopeGuard<DiagnosticCollector<type>> DIAG_CONCAT(_diag_guard_, __LINE__)(global, DIAG_CONCAT(_diag_local_, __LINE__))

#define DIAGNOSTIC_INIT_THROWS(type, global)                             \
    DiagnosticCollector<type> DIAG_CONCAT(_diag_local_, __LINE__)(true); \
    ScopeGuard<DiagnosticCollector<type>> DIAG_CONCAT(_diag_guard_, __LINE__)(global, DIAG_CONCAT(_diag_local_, __LINE__))

// This returns the diagnostics records, for better code reading
#define DIAGNOSTIC_GET(global) global->GetDiagnostics();
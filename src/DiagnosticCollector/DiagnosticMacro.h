#pragma once

// Basically, they prevent the name redefinition via generating a compile time name
// They will be used with __LINE__ to generate names with line number
// Used two macros to achieve this.
// Why: ## operator pastes parameter without expanding them.
// If we used one macro, the resuld would be like name__LINE__.
// Two macros solve this problem by expanding the parameters in the first call.
// After that second call would already be 'numbered'
#define DIAG_CONCAT_IMPL(a, b) a##b
#define DIAG_CONCAT(a, b) DIAG_CONCAT_IMPL(a, b)

// This macro adds the diag value into its own DiagnosticCollector with a given type of diag
#define DIAGNOSTIC_ADD(ptr, diag) DiagnosticCollector<decltype(diag)>::SafeAdd(ptr, diag)

// Those next two macros initialize the local collector and updating the global one.
// While destructing, it deletes the dangling pointer of global one.
#define DIAGNOSTIC_INIT(type, global)                              \
    DiagnosticCollector<type> DIAG_CONCAT(_diag_local_, __LINE__); \
    ScopeGuard<DiagnosticCollector<type>> DIAG_CONCAT(_diag_guard_, __LINE__)(global, DIAG_CONCAT(_diag_local_, __LINE__))

// _THROWS makes the collector to throw the given diag value while adding
#define DIAGNOSTIC_INIT_THROWS(type, global)                             \
    DiagnosticCollector<type> DIAG_CONCAT(_diag_local_, __LINE__)(true); \
    ScopeGuard<DiagnosticCollector<type>> DIAG_CONCAT(_diag_guard_, __LINE__)(global, DIAG_CONCAT(_diag_local_, __LINE__))

// This returns the diagnostics records, for better code reading
#define DIAGNOSTIC_GET(global) global->GetDiagnostics();
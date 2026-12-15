#pragma once

#include <vector>

template <typename DiagnosticType>
class DiagnosticCollector
{
public:
    DiagnosticCollector() : throwWhenAdding(false) {}
    explicit DiagnosticCollector(bool throwWhenAdding) : throwWhenAdding(throwWhenAdding) {}

public:
    void Add(DiagnosticType diag)
    {
        /* While adding, if user marked this collector to throw the diagnostic, do not push_back (just throw) */
        if (throwWhenAdding)
        {
            throw diag;
        }
        else
        {
            items.push_back(diag);
        }
    }

    bool Empty() const { return items.empty(); }

    const std::vector<DiagnosticType> &GetDiagnostics() const { return items; }

public:
    static void SafeAdd(DiagnosticCollector *ptr, DiagnosticType diag)
    {
        /*
            If there is a collector, use it
            otherwise, throw diag directly
        */

        if (ptr)
            ptr->Add(diag);
        else
            throw diag;
    }

private:
    std::vector<DiagnosticType> items;

private:
    bool throwWhenAdding; // TODO: Consider making it compile time calculated
};
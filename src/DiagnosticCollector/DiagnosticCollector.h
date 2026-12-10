#pragma once

#include <vector>

template <typename DiagnosticType>
class DiagnosticCollector
{
public:
    void Add(DiagnosticType diag)
    {
        items.push_back(diag);
    }

    bool Empty() const { return items.empty(); }

    const std::vector<DiagnosticType> &GetDiagnostics() const { return items; }

private:
    std::vector<DiagnosticType> items;
};
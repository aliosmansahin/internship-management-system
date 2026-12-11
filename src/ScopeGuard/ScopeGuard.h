#pragma once

/*

    This class prevents the dangling pointers with its constructor and destructor
    Takes the target which means the global or member pointer, assigns it the local variable

    It it is not used, the target might become dangling after deletion of the local

    At the end of the scope, the instance of this class is deleted too,
    while destructing it nulls the target too, so the target outside becomes nullptr (it becomes nullptr most of the time,
    it considers the previous state of the pointer)

*/

template <typename Type>
class ScopeGuard
{
public:
    ScopeGuard(Type *&target, Type &local)
        : targetState(target), prevState(target) // Initial values are previous state
    {
        targetState = &local;
    }

    ~ScopeGuard()
    {
        if (targetState)
        {
            targetState = prevState;
        }
    }

    ScopeGuard(const ScopeGuard &) = delete;
    ScopeGuard &operator=(const ScopeGuard &) = delete;
    ScopeGuard(ScopeGuard &&) = delete;
    ScopeGuard &operator=(ScopeGuard &&) = delete;

private:
    Type *prevState;
    Type *&targetState;
};
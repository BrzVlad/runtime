// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.

#ifndef _INTERPTIMING_H_
#define _INTERPTIMING_H_

#include <chrono>
#include <stdint.h>

enum class InterpTimingKind
{
    CompileMethod,
    CopyProp
};

void RecordInterpTiming(InterpTimingKind kind, uint64_t nanoseconds);

class InterpTimingScope
{
    using Clock = std::chrono::steady_clock;

    InterpTimingKind m_kind;
    bool m_enabled;
    Clock::time_point m_start;

public:
    InterpTimingScope(InterpTimingKind kind, bool enabled)
        : m_kind(kind), m_enabled(enabled)
    {
        if (m_enabled)
            m_start = Clock::now();
    }

    ~InterpTimingScope()
    {
        if (m_enabled)
        {
            uint64_t nanoseconds = static_cast<uint64_t>(
                std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - m_start).count());
            RecordInterpTiming(m_kind, nanoseconds);
        }
    }

    void Cancel() { m_enabled = false; }
};

#endif // _INTERPTIMING_H_

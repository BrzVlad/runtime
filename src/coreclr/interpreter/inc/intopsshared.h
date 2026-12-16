// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.

#ifndef _INTOPSSHARED_H_
#define _INTOPSSHARED_H_

// Uncomment to trace executed opcodes and their stack offsets without crossing basic blocks.
// The file is <prefix>.<pid>.bin; set DOTNET_InterpOpTraceFile to override the prefix "interp-optrace".
// #define INTERP_TRACE_OPS

#define OPDEF(a,b,c,d,e,f) a,
typedef enum
{
#include "intops.def"
    INTOP_LAST
} InterpOpcode;
#undef OPDEF

#endif

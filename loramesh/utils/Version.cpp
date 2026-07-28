/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Version.cpp
 *  Description : SDK version implementation.
 *
 ******************************************************************************/

#include "Version.h"
#include "BuildInfo.h"

#ifndef LORAMESH_GIT_HASH
#define LORAMESH_GIT_HASH "Unknown"
#endif

#ifndef LORAMESH_GIT_BRANCH
#define LORAMESH_GIT_BRANCH "Unknown"
#endif

#ifndef LORAMESH_BUILD_TYPE
#define LORAMESH_BUILD_TYPE "Release"
#endif

#ifndef LORAMESH_COMPILER
#if defined(__clang__)
#define LORAMESH_COMPILER "Clang " __clang_version__
#elif defined(__GNUC__)
#define LORAMESH_COMPILER "GCC " __VERSION__
#elif defined(_MSC_VER)
#define LORAMESH_COMPILER "MSVC"
#else
#define LORAMESH_COMPILER "Unknown Compiler"
#endif
#endif

namespace LoRaMesh
{

//--------------------------------------------------------------------------
// Static Version Object
//--------------------------------------------------------------------------

static constexpr Version kSDKVersion
{
    SDK_VERSION_MAJOR,
    SDK_VERSION_MINOR,
    SDK_VERSION_PATCH
};

//--------------------------------------------------------------------------
// Static Version String
//--------------------------------------------------------------------------

namespace
{

constexpr char kVersionString[] =
    "4.0.0";

} // anonymous namespace

//--------------------------------------------------------------------------
// API
//--------------------------------------------------------------------------

const Version& GetVersion() noexcept
{
    return kSDKVersion;
}

const char* GetVersionString() noexcept
{
    return kVersionString;
}

const char* GetCompilerString() noexcept
{
    return LORAMESH_COMPILER;
}

const char* GetBuildDate() noexcept
{
    return __DATE__;
}

const char* GetBuildTime() noexcept
{
    return __TIME__;
}

const char* GetGitHash() noexcept
{
    return LORAMESH_GIT_HASH;
}

const char* GetGitBranch() noexcept
{
    return LORAMESH_GIT_BRANCH;
}

const BuildInfo& GetBuildInfo() noexcept
{
    static const BuildInfo info{
        kSDKVersion,
        __DATE__,
        __TIME__,
        LORAMESH_COMPILER,
        LORAMESH_GIT_HASH,
        LORAMESH_GIT_BRANCH,
        LORAMESH_BUILD_TYPE,
        CurrentPlatform,
        CurrentArchitecture,
        CurrentEndian,
        kHasRTOS,
        SupportsBLE,
        SupportsWiFi,
        SupportsOTA,
        SupportsLoRa,
        kSupportsThreads};
    return info;
}

} // namespace LoRaMesh
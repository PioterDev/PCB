/**
 * Copyright (c) 2025 Piotr Mikolajewski
 *
 * This is PCB, a header-only general purpose C library
 * with build capabilities.
 *
 * PCB is free software: you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later version.
 *
 * PCB is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with PCB. If not, see
 * <https://www.gnu.org/licenses/>.
 */
#ifndef PCB_H
#define PCB_H

/*
 * NOTE: The key words "MUST", "MUST NOT", "REQUIRED", "SHALL", "SHALL NOT",
 * "SHOULD", "SHOULD NOT", "RECOMMENDED", "MAY", and "OPTIONAL" used
 * throughout this library are to be interpreted as described
 * in BCP 14 [RFC2119] [RFC8174] when, and only when, they appear
 * in all capitals, as shown here.
 */

#ifndef PCB_VERSION_MAJOR
#define PCB_VERSION_MAJOR 0
#endif //PCB_VERSION_MAJOR

#ifndef PCB_VERSION_MINOR
#define PCB_VERSION_MINOR 10
#endif //PCB_VERSION_MINOR

#ifndef PCB_VERSION_PATCH
#define PCB_VERSION_PATCH 21
#endif //PCB_VERSION_PATCH

#ifndef PCB_VERSION
#define PCB_VERSION (PCB_VERSION_MAJOR * 1000000 + PCB_VERSION_MINOR * 1000 + PCB_VERSION_PATCH)
#endif //PCB_VERSION


//Section 0: The preamble.
/* -------------------------------------------------------------------------
 * ----------------------------- Thread safety -----------------------------
 * -------------------------------------------------------------------------
 *
 * This section describes the various thread safety terms used within
 * the documentation.
 * NOTE: This section reuses certain terms described in
 * the Linux attributes(7) manual, which itself is based on glibc's
 * "POSIX Safety Concepts" manual. Further background on the topics described
 * here can be found in both of the mentioned manuals.
 *
 * - MT-Safe ("Multi Thread" Safe): The interface can be safely used from
 *   multiple threads without additional constraints.
 *
 * - MT-Unsafe ("Multi Thread" Unsafe): The interface cannot be safely used
 *   from multiple threads.
 *
 * - MT-Safe <=> R1+R2+...: The interface is MT-Safe, if and only if
 *   R1, R2, ... requirements are met.
 *
 * - MT-Safe <=> `expr`: The interface is MT-Safe, if and only if
 *   `expr` will evaluate as true.
 *
 * - MT-Safe <=> A {comment}: The comment refers to requirement A.
 *
 * Conditional MT-Safety requirements:
 * - Arg(arg): The argument `arg` passed to a function cannot be safely
 *   modified from multiple threads.
 *   -------------------------------------------------------------------------
 *   Safety requirement: Concurrent calls to functions with the same `arg`
 *   MUST be externally synchronized.

 * - Init: The function performs an MT-Unsafe initialization when it's first called.
 *   -------------------------------------------------------------------------
 *   Safety requirement: Call the function once prior to concurrent use.
 *
 * - Env: The interface may access the environment.
 *   -------------------------------------------------------------------------
 *   Safety requirement: Make sure that the environment is not concurrently
 *   modified when using the interface.
 *   -------------------------------------------------------------------------
 *   On some platforms, for example Windows, the environment *can* be safely
 *   accessed without assuming its immutability. If the interface can arrange
 *   that, it shall be stated as such and the requirement is lifted on that platform.
 *
 * - Locale: The interface may access the global locale.
 *   -------------------------------------------------------------------------
 *   Safety requirement: Make sure that the global locale is not concurrently
 *   modified when using the interface.
 *
 * - CWD: The interface may access the process' working directory.
 *   -------------------------------------------------------------------------
 *   Safety requirement: Make sure that the working directory is not concurrently
 *   modified when using the interface.
 *   -------------------------------------------------------------------------
 *   POSIX systems don't have this problem as getcwd & chdir are required to be
 *   thread-safe. However, even if access itself is safe, it doesn't mean that
 *   concurrently reading & writing the working directory will yield correct
 *   (from the POV of userspace) results.
 *
 * - PFN: The interface may access library-local globally accessible function pointers.
 *   -------------------------------------------------------------------------
 *   Safety requirement: Call `PCB_eagerly_load_lazily_loaded_pfns_for_thread_safety`
 *   or any PFN-marked function once before concurrent use.
 *
 * If thread safety is not explicitly stated,
 * MT-Safe <=> Arg(<all observable modifiable arguments*>) should be assumed.
 * In certain cases Env, Locale & CWD may be conservatively added if the caller
 * isn't sure the environment, locale and CWD are not accessed.
 * * - typically means "passed by non-const reference/pointer" and includes all
 * values not regarded as const that are reachable through the pointer.
 */


//Section 1: The preprocessor shenanigans
//Section 1.1: Identify the target platform

//https://sourceforge.net/p/predef/wiki/OperatingSystems/
#ifndef PCB_PLATFORM
#if defined(_WIN32) || defined(WIN32) || defined(__WIN32__) || defined(__NT__) || \
    defined(_WIN64) || defined(__WIN32__) || defined(__TOS_WIN__) || \
    defined(__WINDOWS__)
#define PCB_PLATFORM_WINDOWS 1
#define PCB_PLATFORM "Windows"
#elif defined(__linux__)
#ifdef __ANDROID__
#define PCB_PLATFORM_ANDROID 1
#define PCB_PLATFORM "Android"
#else
#define PCB_PLATFORM_LINUX 1
#define PCB_PLATFORM "Linux"
#endif //Android cannot be considered Linux because the kernel is different
#elif defined(__FreeBSD__) || defined(__FreeBSD_kernel__)
#define PCB_PLATFORM_FREEBSD 1
#define PCB_PLATFORM "FreeBSD"
#elif defined(__NetBSD__)
#define PCB_PLATFORM_NETBSD 1
#define PCB_PLATFORM "NetBSD"
#elif defined(__OpenBSD__)
#define PCB_PLATFORM_OPENBSD 1
#define PCB_PLATFORM "OpenBSD"
#elif defined(__DragonFly__)
#define PCB_PLATFORM_DRAGONFLY 1
#define PCB_PLATFORM "DragonFly BSD"
#elif defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IOS
#define PCB_PLATFORM_IOS 1
#define PCB_PLATFORM "iOS"
#elif TARGET_OS_MAC
#define PCB_PLATFORM_MACOS 1
#define PCB_PLATFORM "Mac OS"
#else
#define PCB_PLATFORM "Unidentified (Bad) Apple"
#endif //Apple platforms
#elif defined(__sun) || defined(sun)
#if defined(__SVR4) || defined(__svr4__)
#define PCB_PLATFORM_SOLARIS 1
#define PCB_PLATFORM "Solaris"
#else
#define PCB_PLATFORM_SUNOS 1
#define PCB_PLATFORM "SunOS"
#endif //Solaris || SunOS
#define PCB_PLATFORM_SUN 1
#elif defined(VMS) || defined(__VMS)
#define PCB_PLATFORM_VMS 1
#define PCB_PLATFORM "OpenVMS"
#elif defined(_hpux) || defined(hpux) || defined(__hpux)
#define PCB_PLATFORM_HPUX 1
#define PCB_PLATFORM "HP-UX"
#elif defined(_AIX) || defined(__TOS_AIX__)
#define PCB_PLATFORM_AIX 1
#define PCB_PLATFORM "IBM AIX"
#elif defined(MSDOS) || defined(__MSDOS__) || defined(_MSDOS) || defined(__DOS__)
#define PCB_PLATFORM_DOS 1
#define PCB_PLATFORM "MS-DOS"
#elif defined(__wasm__)
#define PCB_PLATFORM_WASM 1
#define PCB_PLATFORM "WebAssembly"
#else
#define PCB_PLATFORM_BARE 1
#define PCB_PLATFORM "Bare metal"
#endif //platform

#ifndef PCB_PLATFORM_WINDOWS
#define PCB_PLATFORM_WINDOWS 0
#endif //PCB_PLATFORM_WINDOWS
#ifndef PCB_PLATFORM_LINUX
#define PCB_PLATFORM_LINUX 0
#endif //PCB_PLATFORM_LINUX
#ifndef PCB_PLATFORM_ANDROID
#define PCB_PLATFORM_ANDROID 0
#endif //PCB_PLATFORM_ANDROID
#ifndef PCB_PLATFORM_FREEBSD
#define PCB_PLATFORM_FREEBSD 0
#endif //PCB_PLATFORM_FREEBSD
#ifndef PCB_PLATFORM_NETBSD
#define PCB_PLATFORM_NETBSD 0
#endif //PCB_PLATFORM_NETBSD
#ifndef PCB_PLATFORM_OPENBSD
#define PCB_PLATFORM_OPENBSD 0
#endif //PCB_PLATFORM_OPENBSD
#ifndef PCB_PLATFORM_DRAGONFLY
#define PCB_PLATFORM_DRAGONFLY 0
#endif //PCB_PLATFORM_DRAGONFLY
#ifndef PCB_PLATFORM_IOS
#define PCB_PLATFORM_IOS 0
#endif //PCB_PLATFORM_IOS
#ifndef PCB_PLATFORM_MACOS
#define PCB_PLATFORM_MACOS 0
#endif //PCB_PLATFORM_MACOS
#ifndef PCB_PLATFORM_SOLARIS
#define PCB_PLATFORM_SOLARIS 0
#endif //PCB_PLATFORM_SOLARIS
#ifndef PCB_PLATFORM_SUNOS
#define PCB_PLATFORM_SUNOS 0
#endif //PCB_PLATFORM_SUNOS
#ifndef PCB_PLATFORM_SUN
#define PCB_PLATFORM_SUN 0
#endif //PCB_PLATFORM_SUN
#ifndef PCB_PLATFORM_VMS
#define PCB_PLATFORM_VMS 0
#endif //PCB_PLATFORM_VMS
#ifndef PCB_PLATFORM_HPUX
#define PCB_PLATFORM_HPUX 0
#endif //PCB_PLATFORM_HPUX
#ifndef PCB_PLATFORM_AIX
#define PCB_PLATFORM_AIX 0
#endif //PCB_PLATFORM_AIX
#ifndef PCB_PLATFORM_DOS
#define PCB_PLATFORM_DOS 0
#endif //PCB_PLATFORM_DOS
#ifndef PCB_PLATFORM_WASM
#define PCB_PLATFORM_WASM 0
#endif //PCB_PLATFORM_WASM
#ifndef PCB_PLATFORM_BARE
#define PCB_PLATFORM_BARE 0
#endif //PCB_PLATFORM_BARE
#endif //PCB_PLATFORM

//This macro is used for certain #include's of system headers
//and some function implementations.
//Platforms implementing a reasonable subset of POSIX can safely share implementations.
//Other platforms require dedicated implementations (*ekhem* Windows...).
#ifndef PCB_PLATFORM_POSIX
#if PCB_PLATFORM_WINDOWS
#define PCB_PLATFORM_POSIX 0
#elif PCB_PLATFORM_LINUX || PCB_PLATFORM_ANDROID || \
      PCB_PLATFORM_FREEBSD || PCB_PLATFORM_NETBSD || \
      PCB_PLATFORM_OPENBSD || PCB_PLATFORM_DRAGONFLY || \
      PCB_PLATFORM_MACOS || PCB_PLATFORM_IOS || \
      PCB_PLATFORM_SOLARIS || PCB_PLATFORM_HPUX || PCB_PLATFORM_AIX
#define PCB_PLATFORM_POSIX 1
#else
#define PCB_PLATFORM_POSIX 0
#endif //platform
#endif //PCB_PLATFORM_POSIX

#if PCB_PLATFORM_POSIX
#if PCB_PLATFORM_LINUX
#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif //_GNU_SOURCE
#elif PCB_PLATFORM_AIX
//See "General Programming Concepts: Writing and Debugging Programs"
//at https://www.ibm.com/docs/en/aix/5.3.0?topic=aix-older-versions.
//#defined for O_DIRECT.
#ifndef _ALL_SOURCE
#define _ALL_SOURCE 1
#endif //_ALL_SOURCE
#else
#if !defined(_XOPEN_SOURCE) && !defined(_POSIX_C_SOURCE)
#define _XOPEN_SOURCE 700
#endif //only #define if no feature test macro is #defined
#endif //Use _GNU_SOURCE on Linux

//There is very little reason to not use the 64 bits for files, but for special
//legitimate cases it can't be assumed that we can enable 64 bits.
//Use this macro with care as it changes the binary layout of many library structures.
#ifndef PCB_NO_64BIT_FILES
#define _FILE_OFFSET_BITS 64
#endif //PCB_NO_64BIT_FILES
#endif //POSIX sources used locally

//BSD variants/systems based on BSD implement similar APIs and
//can also share certain implementations that are separate from POSIX.
#if PCB_PLATFORM_FREEBSD || PCB_PLATFORM_NETBSD || \
    PCB_PLATFORM_OPENBSD || PCB_PLATFORM_DRAGONFLY || \
    PCB_PLATFORM_MACOS || PCB_PLATFORM_IOS || \
    PCB_PLATFORM_SUNOS
#define PCB_PLATFORM_BSD 1
#endif //PCB_PLATFORM_BSD



//Section 1.2: Identify the compiler used to compile this code

#ifndef PCB_COMPILER
#if defined(__GNUC__) && !defined(__clang__) && !defined(__INTEL_COMPILER) && !defined(__TINYC__)
//https://gcc.gnu.org/onlinedocs/cpp/Common-Predefined-Macros.html
#define PCB_COMPILER_GCC (__GNUC__*100*100 + (__GNUC_MINOR__+0)*100 + (__GNUC_PATCHLEVEL__+0))
#if PCB_PLATFORM_WINDOWS
#define PCB_COMPILER "MinGW"
#else
#define PCB_COMPILER "GCC"
#endif //platform
#ifdef __cplusplus
#define PCB_COMPILER_PATH "g++"
#define PCB_COMPILER_PATH_ALT "gcc"
#else
#define PCB_COMPILER_PATH "gcc"
#define PCB_COMPILER_PATH_ALT "g++"
#endif //C++?
#elif defined(__clang__)
//same schema as GCC
#define PCB_COMPILER_CLANG (__clang_major__*100*100 + (__clang_minor__+0)*100 + __clang_patchlevel__+0)
#define PCB_COMPILER "Clang"
#ifdef __cplusplus
#define PCB_COMPILER_PATH "clang++"
#define PCB_COMPILER_PATH_ALT "clang"
#else
#define PCB_COMPILER_PATH "clang"
#define PCB_COMPILER_PATH_ALT "clang++"
#endif //C++?
#elif defined(_MSC_VER) && !defined(__clang__)
//MSVC uses a different versioning scheme, https://learn.microsoft.com/en-us/cpp/overview/compiler-versions
#define PCB_COMPILER_MSVC (_MSC_VER)
#define PCB_COMPILER "MSVC"
#define PCB_COMPILER_PATH "cl"
#define PCB_COMPILER_PATH_ALT PCB_COMPILER_PATH
#elif defined(__TINYC__)
//TCC currently is in 0.x and uses 100s to denote the minor version.
//TODO: Version checks for attributes and other macros
#define PCB_COMPILER_TCC (__TINYC__)
#define PCB_COMPILER_PATH "tcc"
#define PCB_COMPILER_PATH_ALT PCB_COMPILER_PATH
//This probably doesn't compile on Windows. For now I don't care.
//TCC has support for various GNU `__attribute__`s, but glibc defines a macro
//that strips all `__attribute__` if `__GNUC__` or `__clang__` (*) if not defined.
//I've spent like 4 hours debugging TCC in thought that it skips them interally
//(multiple locations in the parser suggested that it's being skipped).
//It really didn't help that the codebase is, with all due respect to maintainers
//of TCC, a steaming piece of garbage. This much global state sprinkled everywhere
//should be illegal.
//This behavior of glibc is unacceptable.
//Maybe it made sense back in the 1990s when the only compiler with GNU extensions
//was GCC and glibc wasn't used by everybody. That is not the case in 2026.
//It is the user's responsibility to make sure that compiler extensions are
//not used if unavailable. Not a single library shall decide this, not even libc.
//Code using extensions when unavailable SHOULD NOT compile. End of story.
//What if someone uses GNU extensions with glibc and a compiler that
//is detected by glibc as "not supporting GNU extensions", living in belief that
//these extensions are used, then replaces glibc
//with, for example, musl, that doesn't strip off `__attribute__`?
//On top of that, it is infuriating that such thing is tucked neatly deep
//inside system headers without a SINGLE mention anywhere.
//(*) - This was "fixed" (i.e. TCC became recognized by glibc as a compiler
//supporting GNU extensions) in commit 3ac0112b.
//Nevertheless, we still `#undef __attribute__` whenever `#define`d.
#include <features.h>
#ifdef __attribute__
#undef __attribute__
#endif //glibc thinks that GCC and Clang have monopoly for __attribute__. We know better.
#else
#define PCB_COMPILER "Unknown"
#define PCB_COMPILER_PATH NULL
#define PCB_COMPILER_PATH_ALT NULL
#endif //compiler
#endif //PCB_COMPILER

#ifndef PCB_COMPILER_GCC
#define PCB_COMPILER_GCC 0
#endif //PCB_COMPILER_GCC
#ifndef PCB_COMPILER_CLANG
#define PCB_COMPILER_CLANG 0
#endif //PCB_COMPILER_CLANG
#ifndef PCB_COMPILER_MSVC
#define PCB_COMPILER_MSVC 0
#endif //PCB_COMPILER_MSVC
#ifndef PCB_COMPILER_TCC
#define PCB_COMPILER_TCC 0
#endif //PCB_COMPILER_TCC

#ifndef PCB_COMPILER_VERSION
#if PCB_COMPILER_GCC
#define PCB_COMPILER_VERSION PCB_COMPILER_GCC
#elif PCB_COMPILER_CLANG
#define PCB_COMPILER_VERSION PCB_COMPILER_CLANG
#elif PCB_COMPILER_MSVC
#define PCB_COMPILER_VERSION PCB_COMPILER_MSVC
#elif PCB_COMPILER_TCC
#define PCB_COMPILER_VERSION PCB_COMPILER_TCC
#else
#define PCB_COMPILER_VERSION 0
#endif //compiler
#endif //PCB_COMPILER_VERSION

#ifndef PCB_STRICT_ISO
#if defined(__STRICT_ANSI__)
#define PCB_STRICT_ISO 1
#else
#define PCB_STRICT_ISO 0
#endif //ISO C/C++ compliance detection
#endif //PCB_STRICT_ISO

#if !defined(__STDC_VERSION__) && !defined(__cplusplus)
#define PCB_LOCAL_STRIP_INLINE
#if PCB_COMPILER_GCC
#define inline __inline__
#else
#define inline
#endif //compilers
#endif //lower the number of errors if someone tries to compile with C89

#ifndef PCB_HAS_STMT_EXPR
#if PCB_COMPILER_GCC >= 29503 || PCB_COMPILER_CLANG >= 30100
#define PCB_HAS_STMT_EXPR 1
#else
#define PCB_HAS_STMT_EXPR 0
#endif //compilers
#endif //PCB_HAS_STMT_EXPR



//Section 1.3: Identify the target architecture
#ifndef PCB_ARCH
//https://stackoverflow.com/questions/152016/detecting-cpu-architecture-compile-time
//https://sourceforge.net/p/predef/wiki/Architectures/
#if PCB_COMPILER_MSVC
//https://learn.microsoft.com/en-us/cpp/preprocessor/predefined-macros
#if defined(_M_X64) || defined(_M_AMD64)
#define PCB_ARCH_x86_64 1
#define PCB_ARCH_x64 1
#define PCB_ARCH "x64"
#define _X64_
#define _AMD64_
#elif defined(_M_IX86)
#define PCB_ARCH_i386 1
#define PCB_ARCH_i686 1
#define PCB_ARCH_x86 1
#define PCB_ARCH "x86"
#define _X86_
#elif defined(_M_ARM64)
#define PCB_ARCH_AArch64 1
#define PCB_ARCH_ARM64 1
#define PCB_ARCH "ARM64"
#define _ARM64_
#elif defined(_M_ARM)
#define PCB_ARCH_ARM _M_ARM
#define PCB_ARCH "ARMv?"
#define _ARM_
#elif defined(_M_ALPHA)
#define PCB_ARCH_Alpha 1
#define PCB_ARCH "Alpha"
#elif defined(_M_PPC)
#define PCB_ARCH_PowerPC 1
#define PCB_ARCH "PowerPC"
#define _MPPC_
#endif //architectures
#elif PCB_COMPILER_GCC || PCB_COMPILER_CLANG
#if defined(__x86_64__) || defined(__x86_64) || \
    defined(__amd64__)  || defined(__amd64) || \
    defined(__k8__)     || defined(__k8)
#define PCB_ARCH_x86_64 1
#define PCB_ARCH_x64 1
#define PCB_ARCH "x86_64"
#elif defined(__i386) || defined(__i386__) || defined(i386) || \
      defined(__i686) || defined(__i686__)
#define PCB_ARCH_i386 1
#define PCB_ARCH_i686 1
#define PCB_ARCH_x86 1
#define PCB_ARCH "i386"
#elif defined(__aarch64__)
#define PCB_ARCH_AArch64 1
#define PCB_ARCH_ARM64 1
#define PCB_ARCH "AArch64"
#elif defined(__arm__)
#if defined(__ARM_ARCH_2__)
#define PCB_ARCH_ARM 2
#define PCB_ARCH_ARMv2 1
#define PCB_ARCH "ARMv2"
#elif defined(__ARM_ARCH_3__) || defined(__ARM_ARCH_3M__)
#define PCB_ARCH_ARM 3
#define PCB_ARCH_ARMv3 1
#define PCB_ARCH "ARMv3"
#elif defined(__ARM_ARCH_4T__) || defined(__TARGET_ARM_4T)
#define PCB_ARCH_ARM 4
#define PCB_ARCH_ARMv4T 1
#define PCB_ARCH "ARMv4T"
#elif defined(__ARM_ARCH_5_) || defined(__ARM_ARCH_5E_)
#define PCB_ARCH_ARM 5
#define PCB_ARCH_ARMv5 1
#define PCB_ARCH "ARMv5"
#elif defined(__ARM_ARCH_5T__) || defined(__ARM_ARCH_5TE__) || \
      defined(__ARM_ARCH_5TEJ__)
#define PCB_ARCH_ARM 5
#define PCB_ARCH_ARMv5T 1
#define PCB_ARCH "ARMv5T"
#elif defined(__ARM_ARCH_6T2__)
#define PCB_ARCH_ARM 6
#define PCB_ARCH_ARMv6T2 1
#define PCB_ARCH "ARMv6T2"
#elif defined(__ARM_ARCH_6__)  || defined(__ARM_ARCH_6J__) || \
      defined(__ARM_ARCH_6K__) || defined(__ARM_ARCH_6Z__) || \
      defined(__ARM_ARCH_6ZK__)
#define PCB_ARCH_ARM 6
#define PCB_ARCH_ARMv6 1
#define PCB_ARCH "ARMv6"
#elif defined(__ARM_ARCH_7__)  || defined(__ARM_ARCH_7A__) || \
      defined(__ARM_ARCH_7R__) || defined(__ARM_ARCH_7M__) || \
      defined(__ARM_ARCH_7S__)
#define PCB_ARCH_ARM 7
#if defined(__ARM_ARCH_7A__)
#define PCB_ARCH_ARMv7A 1
#define PCB_ARCH "ARMv7A"
#elif defined(__ARM_ARCH_7R__)
#define PCB_ARCH_ARMv7R 1
#define PCB_ARCH "ARMv7R"
#elif defined(__ARM_ARCH_7M__)
#define PCB_ARCH_ARMv7M 1
#define PCB_ARCH "ARMv7M"
#elif defined(__ARM_ARCH_7S__)
#define PCB_ARCH_ARMv7S 1
#define PCB_ARCH "ARMv7S"
#endif //ARMv7
#endif //different ARM ISAs
#elif defined(__alpha__)
//TODO: Versions
#define PCB_ARCH_Alpha 1
#define PCB_ARCH "Alpha"
#elif defined(__m68k__)
//TODO: Versions
#define PCB_ARCH_M68k 1
#define PCB_ARCH "Motorola 68k"
#elif defined(__mips__) || defined(mips)
//TODO: Versions
#define PCB_ARCH_MIPS 1
#define PCB_ARCH "MIPS"
//What in bloody hell is this?! Are you OK, GNU people?
#elif defined(__powerpc)   || defined(__powerpc__) || defined(__powerpc64__) || \
      defined(__POWERPC__) || defined(__ppc__)     || defined(__ppc64__) || \
      defined(__PPC__)     || defined(__PPC64__)   || \
      defined(_ARCH_PPC)   || defined(_ARCH_PPC64)
//TODO: Versions
#define PCB_ARCH_PowerPC 1
#define PCB_ARCH "PowerPC"
#elif defined(__sparc__)
//TODO: Versions
#define PCB_ARCH_SPARC 1
#define PCB_ARCH "SPARC"
#endif //architectures
#else //TODO: other compilers
#endif //compiler

#ifndef PCB_ARCH_x86_64
#define PCB_ARCH_x86_64 0
#endif //PCB_ARCH_x86_64
#ifndef PCB_ARCH_x64
#define PCB_ARCH_x64 0
#endif //PCB_ARCH_x64
#ifndef PCB_ARCH_i386
#define PCB_ARCH_i386 0
#endif //PCB_ARCH_i386
#ifndef PCB_ARCH_i686
#define PCB_ARCH_i686 0
#endif //PCB_ARCH_i686
#ifndef PCB_ARCH_x86
#define PCB_ARCH_x86 0
#endif //PCB_ARCH_x86
#ifndef PCB_ARCH_ARM64
#define PCB_ARCH_ARM64 0
#endif //PCB_ARCH_ARM64
#ifndef PCB_ARCH_AArch64
#define PCB_ARCH_AArch64 0
#endif //PCB_ARCH_AArch64
#ifndef PCB_ARCH_ARM
#define PCB_ARCH_ARM 0
#endif //PCB_ARCH_ARM
#ifndef PCB_ARCH_ARMv2
#define PCB_ARCH_ARMv2 0
#endif //PCB_ARCH_ARMv2
#ifndef PCB_ARCH_ARMv3
#define PCB_ARCH_ARMv3 0
#endif //PCB_ARCH_ARMv3
#ifndef PCB_ARCH_ARMv4T
#define PCB_ARCH_ARMv4T 0
#endif //PCB_ARCH_ARMv4T
#ifndef PCB_ARCH_ARMv5
#define PCB_ARCH_ARMv5 0
#endif //PCB_ARCH_ARMv5
#ifndef PCB_ARCH_ARMv5T
#define PCB_ARCH_ARMv5T 0
#endif //PCB_ARCH_ARMv5T
#ifndef PCB_ARCH_ARMv6T2
#define PCB_ARCH_ARMv6T2 0
#endif //PCB_ARCH_ARMv6T2
#ifndef PCB_ARCH_ARMv6
#define PCB_ARCH_ARMv6 0
#endif //PCB_ARCH_ARMv6
#ifndef PCB_ARCH_ARMv7A
#define PCB_ARCH_ARMv7A 0
#endif //PCB_ARCH_ARMv7A
#ifndef PCB_ARCH_ARMv7R
#define PCB_ARCH_ARMv7R 0
#endif //PCB_ARCH_ARMv7R
#ifndef PCB_ARCH_ARMv7M
#define PCB_ARCH_ARMv7M 0
#endif //PCB_ARCH_ARMv7M
#ifndef PCB_ARCH_ARMv7S
#define PCB_ARCH_ARMv7S 0
#endif //PCB_ARCH_ARMv7S
#ifndef PCB_ARCH_Alpha
#define PCB_ARCH_Alpha 0
#endif //PCB_ARCH_Alpha
#ifndef PCB_ARCH_M68k
#define PCB_ARCH_M68k 0
#endif //PCB_ARCH_M68k
#ifndef PCB_ARCH_MIPS
#define PCB_ARCH_MIPS 0
#endif //PCB_ARCH_MIPS
#ifndef PCB_ARCH_PowerPC
#define PCB_ARCH_PowerPC 0
#endif //PCB_ARCH_PowerPC
#ifndef PCB_ARCH_SPARC
#define PCB_ARCH_SPARC 0
#endif //PCB_ARCH_SPARC

#ifndef PCB_ARCH
#define PCB_ARCH "Unknown"
#endif //PCB_ARCH

#endif //PCB_ARCH

//Please always compare values against these symbolic constants instead of
//things like "if(is_little_endian())".
#define PCB_LITTLE_ENDIAN 0
#define PCB_BIG_ENDIAN 1

//Also see https://stackoverflow.com/questions/8978935/detecting-endianness.
#ifndef PCB_ENDIANNESS
#ifdef __BYTE_ORDER__
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define PCB_ENDIANNESS PCB_LITTLE_ENDIAN
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define PCB_ENDIANNESS PCB_BIG_ENDIAN
#endif //__BYTE_ORDER__
#elif PCB_ARCH_x86 || PCB_ARCH_x86_64
//x86(_64) is effectively guaranteed to be little endian.
#define PCB_ENDIANNESS PCB_LITTLE_ENDIAN
#endif //checks for (1) compiler-defined endianness, (2) target architecture

#ifdef PCB_ENDIANNESS
#define PCB_ENDIANNESS_KNOWN_AT_COMPILE_TIME 1
#else
#define PCB_ENDIANNESS_KNOWN_AT_COMPILE_TIME 0
#define PCB_ENDIANNESS PCB_getEndianness()
#endif //whether endianness is known at compile time
#endif //PCB_ENDIANNESS

#ifndef PCB_ENDIANNESS_KNOWN_AT_COMPILE_TIME
#define PCB_ENDIANNESS_KNOWN_AT_COMPILE_TIME 0
#endif //PCB_ENDIANNESS_KNOWN_AT_COMPILE_TIME

#ifndef PCB_CACHELINE_BYTES
#if defined(__cplusplus) && defined(__cpp_lib_hardware_interference_size)
#include <new>
#define PCB_CACHELINE_BYTES std::hardware_constructive_interference_size
#else
//TODO: 64 is not universal across architectures
#define PCB_CACHELINE_BYTES 64
#endif //C++
#endif //PCB_CACHELINE_BYTES

#ifndef PCB_Target_ISA
#if PCB_COMPILER_GCC >= 40407 || PCB_COMPILER_CLANG >= 40000
#define PCB_Target_ISA(isa) __attribute__((__target__(isa)))
#else
#define PCB_Target_ISA(isa)
#endif //compilers
#endif //PCB_Target_ISA


//Section 1.4: Define useful, but often compiler-specific macros

#ifndef PCB_DO_PRAGMA
#if PCB_COMPILER_MSVC
//https://learn.microsoft.com/en-us/cpp/preprocessor/pragma-directives-and-the-pragma-keyword
//MSVC, could you stop being an annoying b*tch FOR FIVE MINUTES!?
#define PCB_DO_PRAGMA(x) __pragma(x)
#else
#define PCB_DO_PRAGMA(x) _Pragma(#x)
#endif //MSVC...
#endif //PCB_DO_PRAGMA

#ifndef PCB_EmitWarning
//https://stackoverflow.com/questions/471935/user-warnings-on-msvc-and-gcc
//https://releases.llvm.org/3.3/tools/clang/docs/UsersManual.html
#if PCB_COMPILER_GCC >= 40800 || PCB_COMPILER_CLANG >= 30300
#define PCB_EmitWarning(w) PCB_DO_PRAGMA(GCC warning w)
#elif PCB_COMPILER_GCC >= 40407 || PCB_COMPILER_MSVC >= 1500
#define PCB_EmitWarning(w) PCB_DO_PRAGMA(message w)
#else
#ifdef PCB_ALLOW_UNKNOWN_PRAGMAS_FOR_USER_WARNINGS
#define PCB_EmitWarning(w) PCB_DO_PRAGMA(user_warn w)
#else
#define PCB_EmitWarning(w)
#endif //opt-in, otherwise won't compile if some idiot treats every single warning as error
#endif //compilers
#endif //PCB_EmitWarning

//Save current diagnostic state.
#ifndef PCB_PushDiagnostics
#if PCB_COMPILER_GCC >= 40600 || PCB_COMPILER_CLANG >= 30100
#define PCB_PushDiagnostics() PCB_DO_PRAGMA(GCC diagnostic push)
#elif PCB_COMPILER_MSVC
#define PCB_PushDiagnostics() PCB_DO_PRAGMA(warning(push))
#else
#define PCB_PushDiagnostics()
#endif //compilers
#endif //PCB_PushDiagnostics

//Disable the specified diagnostic.
//MSVC has a completely different diagnostic naming (of course it does),
//so you still need an additional layer of #ifs for compiler detection.
#ifndef PCB_IgnoreDiagnostic
#if PCB_COMPILER_GCC >= 40600 || PCB_COMPILER_CLANG >= 30100
#define PCB_IgnoreDiagnostic(w) PCB_DO_PRAGMA(GCC diagnostic ignored w)
#elif PCB_COMPILER_MSVC
#define PCB_IgnoreDiagnostic(w) PCB_DO_PRAGMA(warning(disable: w))
#else
#define PCB_IgnoreDiagnostic(w)
#endif //compilers
#endif //PCB_IgnoreDiagnostic

//Elevate the specified warning to an error.
//Same deal as with `PCB_IgnoreDiagnostic`.
#ifndef PCB_ElevateWarning
#if PCB_COMPILER_GCC >= 40600 || PCB_COMPILER_CLANG >= 30100
#define PCB_ElevateWarning(w) PCB_DO_PRAGMA(GCC diagnostic error w)
#elif PCB_COMPILER_MSVC
#define PCB_ElevateWarning(w) PCB_DO_PRAGMA(warning(error: w))
#else
#define PCB_ElevateWarning(w)
#endif //compilers
#endif //PCB_ElevateWarning

//Here would be `GCC diagnostic warning ...`, but MSVC doesn't have an equivalent (of course it doesn't).

//Restore previous diagnostic state.
#ifndef PCB_PopDiagnostics
#if PCB_COMPILER_GCC >= 40600 || PCB_COMPILER_CLANG >= 30100
#define PCB_PopDiagnostics() PCB_DO_PRAGMA(GCC diagnostic pop)
#elif PCB_COMPILER_MSVC
#define PCB_PopDiagnostics() PCB_DO_PRAGMA(warning(pop))
#else
#define PCB_PopDiagnostics()
#endif //compilers
#endif //PCB_PopDiagnostics


#ifndef PCB_Nodiscard
#if (defined(__cplusplus) && __cplusplus+0 >= 201703L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_Nodiscard [[nodiscard]]
#elif PCB_COMPILER_GCC >= 30406 || PCB_COMPILER_CLANG >= 40000
#define PCB_Nodiscard __attribute__((__warn_unused_result__))
#else
#define PCB_Nodiscard
#endif //(C++17+ || C23+) || (GCC >= 3.4.6 || Clang >= 4)
#endif //PCB_Nodiscard

//`reason` must be a string literal.
#ifndef PCB_NodiscardReason
#if (defined(__cplusplus) && __cplusplus+0 >= 201703L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_NodiscardReason(reason) [[nodiscard(reason)]]
#elif PCB_COMPILER_GCC >= 30406 || PCB_COMPILER_CLANG >= 40000
#define PCB_NodiscardReason(reason) __attribute__((__warn_unused_result__))
#else
#define PCB_NodiscardReason(reason)
#endif //(C++17+ || C23+) || (GCC >= 3.4.6 || Clang >= 4)
#endif //PCB_NodiscardReason

#ifndef PCB_Deprecated
#if (defined(__cplusplus) && __cplusplus+0 >= 201402L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_Deprecated [[deprecated]]
#elif PCB_COMPILER_GCC >= 30101 || PCB_COMPILER_CLANG >= 30100
#define PCB_Deprecated __attribute__((__deprecated__))
#elif PCB_COMPILER_MSVC
#define PCB_Deprecated __declspec(deprecated)
#else
#define PCB_Deprecated PCB_EmitWarning("Deprecated")
#endif //(C++14+ || C23+) || (GCC >= 3.1.1 || Clang >= 3.1) || MSVC
#endif //PCB_Deprecated

//`reason` must be a string literal.
#ifndef PCB_DeprecatedReason
#if (defined(__cplusplus) && __cplusplus+0 >= 201402L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_DeprecatedReason(reason) [[deprecated(reason)]]
#elif PCB_COMPILER_GCC >= 30101 || PCB_COMPILER_CLANG >= 30100
#define PCB_DeprecatedReason(reason) __attribute__((__deprecated__(reason)))
#elif PCB_COMPILER_MSVC
#define PCB_DeprecatedReason(reason) __declspec(deprecated(reason))
#else
#define PCB_DeprecatedReason(reason) PCB_EmitWarning("Deprecated:" reason)
#endif //(C++14+ || C23+) || (GCC >= 3.1.1 || Clang >= 3.1) || MSVC
#endif //PCB_DeprecatedReason

#ifndef PCB_Noreturn
#if (defined(__cplusplus) && __cplusplus+0 >= 201103L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_Noreturn [[noreturn]]
#elif defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 201112L
#define PCB_Noreturn _Noreturn
#elif PCB_COMPILER_GCC >= 29503 || PCB_COMPILER_CLANG >= 30100 || PCB_COMPILER_TCC
#define PCB_Noreturn __attribute__((__noreturn__))
#elif PCB_COMPILER_MSVC
#define PCB_Noreturn __declspec(noreturn)
#else
PCB_EmitWarning("PCB_Noreturn does not mark function as one that doesn't return")
#define PCB_Noreturn
#endif //(C++11+ || C23+) || (C11+) || compilers
#endif //PCB_Noreturn

#ifndef PCB_Unused
#if (defined(__cplusplus) && __cplusplus+0 >= 201703L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_Unused [[maybe_unused]]
#elif PCB_COMPILER_GCC >= 29503 || PCB_COMPILER_CLANG >= 40000 || \
      PCB_COMPILER_TCC
#define PCB_Unused __attribute__((__unused__))
#else
#define PCB_Unused
#endif //(C++17+ || C23+) || compilers
       //GCC 2.95.3 || Clang 4.0.0 docs are the oldest versions mentioning this attribute.
       //As of 2026-02-16, TCC recognizes, but ignores this attribute.
#endif //PCB_Unused

#ifndef PCB_ForceInline
#if PCB_COMPILER_GCC >= 30101 || PCB_COMPILER_CLANG || \
    PCB_COMPILER_TCC
#define PCB_ForceInline inline __attribute__((__always_inline__))
#elif PCB_COMPILER_MSVC
#define PCB_ForceInline __forceinline
#else
#define PCB_ForceInline inline
#endif //Compilers
#endif //PCB_ForceInline

#ifndef PCB_NoInline
#if PCB_COMPILER_GCC >= 30101 || PCB_COMPILER_CLANG || PCB_COMPILER_TCC
#define PCB_NoInline __attribute__((__noinline__))
#elif PCB_COMPILER_MSVC
#define PCB_NoInline __declspec(noinline)
#else
#define PCB_NoInline
#endif //Compilers
#endif //PCB_NoInline

#ifndef PCB_restrict
#if defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 199901L
#define PCB_restrict restrict
#elif PCB_COMPILER_GCC || PCB_COMPILER_CLANG || PCB_COMPILER_MSVC
#define PCB_restrict __restrict
#else
#define PCB_restrict
#endif //why tf is there no "restrict" keyword in C++?!
#endif //PCB_restrict

#ifndef PCB_PureFn
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG
#define PCB_PureFn __attribute__((__pure__))
#else
#define PCB_PureFn
#endif //compilers
#endif //PCB_PureFn

#ifndef PCB_ConstFn
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG
#define PCB_ConstFn __attribute__((__const__))
#else
#define PCB_ConstFn
#endif //compilers
#endif //PCB_ConstFn

#ifndef PCB_Nullable
#if PCB_COMPILER_CLANG >= 40000
/*
 * NOTE: *ONLY* use if you're ready to mark EVERY SINGLE pointer
 * with this, `PCB_Nonnull` or `PCB_Null_Unspecified` *if* you're using Clang.
 * Otherwise it's HIGHLY ADVISED to NOT use it.
*/
#define PCB_Nullable _Nullable
#else
#define PCB_Nullable
#endif //compilers
#endif //PCB_Nullable

#ifndef PCB_Nonnull
#if PCB_COMPILER_CLANG >= 40000
/*
 * NOTE: *ONLY* use if you're ready to mark EVERY SINGLE pointer
 * with this, `PCB_Nullable` or `PCB_Null_Unspecified` *if* you're using Clang.
 * Otherwise it's HIGHLY ADVISED to NOT use it.
*/
#define PCB_Nonnull _Nonnull
#else
#define PCB_Nonnull
#endif //compilers
#endif //PCB_Nonnull

#ifndef PCB_Null_Unspecified
#if PCB_COMPILER_CLANG >= 40000
/*
 * NOTE: *ONLY* use if you're ready to mark EVERY SINGLE pointer
 * with this, `PCB_Nullable` or `PCB_Nonnull` *if* you're using Clang.
 * Otherwise it's HIGHLY ADVISED to NOT use it.
*/
#define PCB_Null_Unspecified _Null_unspecified
#else
#define PCB_Null_Unspecified
#endif //compilers
#endif //PCB_Null_Unspecified

/*
 * GNU people of course had to make their own version of nonnull...
 * Used on function declarations with indices of parameters regarded as
 * "not allowed to be NULL".
 * `PCB_Nonnull` would be better for this, but GCC doesn't support it, while
 * Clang mandates to mark LITERALLY EVERY F***ING POINTER WITH IT after marking
 * just ONE.
 * No Clang, I WILL NOT bend to your stupid demands, SHUT UP!
 */
#ifndef PCB_Nonnull_Arg
#if PCB_COMPILER_GCC >= 30306 || PCB_COMPILER_CLANG >= 40000
#define PCB_Nonnull_Arg(...) __attribute__((__nonnull__(__VA_ARGS__)))
#ifndef PCB_HAS_NONNULL_ARG
#define PCB_HAS_NONNULL_ARG
#endif //PCB_HAS_NONNULL_ARG
#else
#define PCB_Nonnull_Arg(...)
#endif //compilers
#endif //PCB_Nonnull_Arg

#ifndef PCB_Nonnull_Return
#if PCB_COMPILER_GCC >= 40904 || PCB_COMPILER_CLANG >= 40000
#define PCB_Nonnull_Return __attribute__((__returns_nonnull__))
#else
#define PCB_Nonnull_Return
#endif //compilers
#endif //PCB_Nonnull_Return

#ifndef PCB_Sentinel_Null
#if PCB_COMPILER_GCC >= 40004 || PCB_COMPILER_CLANG >= 40000
/**
 * @brief Used on function declarations with variadic arguments where the last
 * argument MUST be a null pointer.
 */
#define PCB_Sentinel_Null __attribute__((__sentinel__))
#else
#define PCB_Sentinel_Null
#endif //compilers
#endif //PCB_Sentinel_Null

#ifndef PCB_BeforeMain
#ifdef __cplusplus
//Using C++'s constructor trickery we can construct
//an empty object with a static lifetime, which means
//running a function at startup.
#define PCB_BeforeMain(f)           \
static void f(void);                \
struct f##_i { f##_i() { f(); } };  \
static f##_i f##_i_;                \
static void f(void)
#else //C
#if PCB_COMPILER_MSVC
//https://stackoverflow.com/questions/1113409/attribute-constructor-equivalent-in-vc
//https://github.com/nodejs/node/issues/41852
#define PCB_INITIALIZER_(f,p) PCB_DO_PRAGMA(section(".CRT$XCU",read)) \
static void f(void); \
__declspec(allocate(".CRT$XCU")) void (*f##_)(void) = f; \
__pragma(comment(linker,"/include:" p #f "_")) \
static void f(void)
#ifdef _WIN64
#define PCB_BeforeMain(f) PCB_INITIALIZER_(f,"")
#else
#define PCB_BeforeMain(f) PCB_INITIALIZER_(f,"_")
#endif
#elif PCB_COMPILER_GCC >= 29503 || PCB_COMPILER_CLANG || \
      PCB_COMPILER_TCC
#define PCB_BeforeMain(f) static __attribute__((__constructor__)) void f(void)
#else
#define PCB_BeforeMain(f) \
PCB_EmitWarning("This function will not run before main because the compiler used does not support it") \
static void f(void)
#endif //Compilers
#endif //C++?
#endif //PCB_BeforeMain

#ifndef PCB_AfterMain
#ifdef __cplusplus
#define PCB_AfterMain(f)            \
static void f(void);                \
struct f##_o { ~f##_o() { f(); } }; \
static f##_o f##_o_;                \
static void f(void)
#else
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG || \
    PCB_COMPILER_TCC
#define PCB_AfterMain(f) static __attribute__((__destructor__)) void f(void)
#elif PCB_COMPILER_MSVC
//https://learn.microsoft.com/en-us/cpp/preprocessor/data-seg?view=msvc-140
//https://www.gonwan.com/2014/02/13/pre-post-main-function-call-implementation-in-c/
//https://www.codeguru.com/cplusplus/running-code-before-and-after-main/
#define PCB_AfterMain(f)            \
static void f(void);                \
PCB_DO_PRAGMA(data_seg(".CRT$XPU")) \
static void (*f##_)(void) = f;      \
PCB_DO_PRAGMA(data_seg())           \
static void f(void)
#else
#define PCB_AfterMain(f) \
PCB_EmitWarning("This function will not run after main because the compiler used does not support it") \
static void f(void)
#endif //compilers
#endif //C++?
#endif //PCB_AfterMain

#ifndef PCB_InitFn
#define PCB_InitFn(f) PCB_BeforeMain(f)
#endif //PCB_InitFn
#ifndef PCB_DeinitFn
#define PCB_DeinitFn(f) PCB_AfterMain(f)
#endif //PCB_DeinitFn

#ifndef PCB_Unreachable
#ifdef PCB_DEBUG
#define PCB_Unreachable PCB_assert(!"Reached an unreachable statement.")
#else
#if defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L
#define PCB_Unreachable unreachable()
#elif defined(__cplusplus) && __cplusplus+0 >= 202302L
#include <utility>
#define PCB_Unreachable std::unreachable()
#elif PCB_COMPILER_GCC >= 40500 || PCB_COMPILER_CLANG >= 30400 || \
      PCB_COMPILER_TCC
#define PCB_Unreachable __builtin_unreachable()
#elif PCB_COMPILER_MSVC
#define PCB_Unreachable (__assume(false))
#else
#define PCB_Unreachable PCB_assert(!"Reached an unreachable statement.")
#endif //Compilers
#endif //PCB_DEBUG
#endif //PCB_Unreachable

#ifndef PCB_Printf_Format
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG || \
    PCB_COMPILER_TCC
#define PCB_Printf_Format(fmtIndex, rest) __attribute__((__format__(printf, fmtIndex, rest)))
#else
#define PCB_Printf_Format(fmtIndex, rest)
#endif //compilers (TCC recognizes, but ignores this attribute)
#endif //PCB_Printf_Format

#ifndef PCB_Cleanup
#ifdef PCB_WANT_CLEANUP
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG || \
    PCB_COMPILER_TCC
#define PCB_Cleanup(f) __attribute__((__cleanup__(f)))
#else
#error "Cleanup attribute is unavailable with the current compiler or the compiler is not supported."
#define PCB_Cleanup(f)
#endif //Compilers
#endif //PCB_WANT_CLEANUP
#endif //PCB_Cleanup

//Hints the optimizer that the branch is "likely" to be taken.
//If you think that this is useless and "the compiler knows best", you're wrong.
#ifndef PCB_likely
#if PCB_COMPILER_GCC >= 30004 || PCB_COMPILER_CLANG >= 100000
#define PCB_likely(cond) __builtin_expect((cond), 1)
#else
#define PCB_likely(cond) cond
#endif //compilers
#endif //PCB_likely

#ifndef PCB_unlikely
#if PCB_COMPILER_GCC >= 30004 || PCB_COMPILER_CLANG >= 100000
#define PCB_unlikely(cond) __builtin_expect((cond), 0)
#else
#define PCB_unlikely(cond) cond
#endif //compilers
#endif //PCB_unlikely

/**
 * @brief Inform the compiler that `expr` holds true at runtime.
 * `expr` is guaranteed to not be evaluated at runtime.
 * If `expr` turns out to be false, the behavior is undefined. Use with care.
 */
#ifndef PCB_assume
//https://stackoverflow.com/questions/63493968/reproducing-clangs-builtin-assume-for-gcc
//GCC for inexplicable reasons defines `__has_cpp_attribute` in C.
#if defined(__cplusplus) && defined(__has_cpp_attribute)
#if __has_cpp_attribute(assume) >= 202207L
#if !defined(__STRICT_ANSI__) || (defined(__STRICT_ANSI__) && __cplusplus >= 202302L)
#define PCB_assume(expr) [[assume(expr)]]
#endif //Clang provides this attribute in older standards
       //and then warns that it's an extension, smh
#endif //__has_cpp_attribute(assume)
#endif //C++

#ifndef PCB_assume
#if PCB_COMPILER_GCC >= 130100
#define PCB_assume(expr) __attribute__((__assume__(expr)))
#elif PCB_COMPILER_CLANG >= 40000
#define PCB_assume(expr) __builtin_assume(expr)
#elif PCB_COMPILER_MSVC
#define PCB_assume(expr) __assume(expr)
#else
#define PCB_assume(expr)
#endif //non-standard sources of assume
#endif //PCB_assume (nonstandard sources)
#endif //PCB_assume

/**
 * @brief Enforce alignment in bytes of a type/variable.
 * Needs to be placed at the start of a declaration, for example
 * `PCB_alignas(8) static Type foo;`.
 * In C++11+ or C11+ you can specify a type in place of `bytes`, but that is
 * incompatible with compiler extensions. Use `sizeof(type)` for uniform behavior.
 *
 * Portable applications MUST check whether `PCB_alignas` is #defined before use.
 * Also be aware that this affects the ABI, so use with care for externally-facing
 * declarations.
 */
#ifndef PCB_alignas
#if (defined(__cplusplus) && __cplusplus+0 >= 201103L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_alignas(bytes) alignas(bytes)
#elif defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 201112L
#define PCB_alignas(bytes) _Alignas(bytes)
#elif PCB_COMPILER_GCC >= 30406 || PCB_COMPILER_CLANG >= 40000 || \
      PCB_COMPILER_TCC
#define PCB_alignas(bytes) __attribute__((__aligned__(bytes)))
#elif PCB_COMPILER_MSVC
#define PCB_alignas(bytes) __declspec(align(bytes))
#endif //different alignment sources
#endif //PCB_aligned

#ifndef PCB_alignas_cacheline
#ifdef PCB_alignas
#define PCB_alignas_cacheline PCB_alignas(PCB_CACHELINE_BYTES)
#else
#define PCB_alignas_cacheline
#endif //PCB_alignas?
#endif //PCB_alignas_cacheline

/**
 * @brief "thread" storage class specifier.
 *
 * Portable applications MUST check whether `PCB_thread_local` is #defined before use.
 */
#ifndef PCB_thread_local
#ifndef PCB_RTLOAD
#if (defined(__cplusplus ) && __cplusplus+0 >= 201103L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_thread_local thread_local
#elif defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 201112L
#define PCB_thread_local _Thread_local
#elif PCB_COMPILER_GCC || PCB_COMPILER_CLANG
#define PCB_thread_local __thread
#elif PCB_COMPILER_MSVC
#define PCB_thread_local __declspec(thread)
#endif //different "thread-local"-ness sources
#endif //"thread-local"-ness for "plugins" is highly platform-dependent, better to disallow it completely
#endif //PCB_thread_local

//Get type of expression.
//Portable applications MUST check whether `PCB_Typeof(_unqual)` is #defined before use.
//In C++11+, `PCB_Typeof` expands to `decltype` if it is available.
//Because of this, `PCB_Typeof` cannot be applied on types. This isn't the case in C.
//NOTE: Be *very* careful when using in external-facing declarations. This WILL cause problems!
#ifndef PCB_Typeof
#if defined(__cplusplus) && defined(__cpp_decltype) && __cpp_decltype+0 >= 200707L
#define PCB_Typeof(expr) decltype(expr)
#define PCB_Typeof_unqual(expr) typename std::remove_cv<decltype(expr)>::type
#else
#if PCB_COMPILER_GCC
#if PCB_COMPILER_GCC >= 130000
#if defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L
#define PCB_Typeof(expr) typeof(expr)
#define PCB_Typeof_unqual(expr) typeof_unqual(expr)
#else
#define PCB_Typeof(expr) __typeof__(expr)
#define PCB_Typeof_unqual(expr) __typeof_unqual__(expr)
#endif //C23
#else
#define PCB_Typeof(expr) __typeof__(expr)
#endif //GCC 13+
#elif PCB_COMPILER_CLANG
#if PCB_COMPILER_CLANG >= 160000
#if defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L
#define PCB_Typeof(expr) typeof(expr)
#define PCB_Typeof_unqual(expr) typeof_unqual(expr)
#else
#define PCB_Typeof(expr) __typeof__(expr)
#if PCB_COMPILER_CLANG >= 190000
#define PCB_Typeof_unqual(expr) __typeof_unqual__(expr)
#endif //Clang 19+
#endif //C23
#else
#define PCB_Typeof(expr) __typeof__(expr)
#endif //Clang 16+
#elif PCB_COMPILER_MSVC
#if PCB_COMPILER_MSVC >= 1939
#if defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L
#define PCB_Typeof(expr) typeof(expr)
#define PCB_Typeof_unqual(expr) typeof_unqual(expr)
#else
#define PCB_Typeof(expr) __typeof__(expr)
#define PCB_Typeof_unqual(expr) __typeof_unqual__(expr)
#endif //C23
#endif //VS 2022 17.9
#elif PCB_COMPILER_TCC
#if PCB_COMPILER_TCC >= 913
#define PCB_Typeof(expr) __typeof__(expr)
#endif //TCC 0.9.13+
//As of v0.9.28, TCC doesn't support typeof_unqual.
#endif //compilers
#endif //C++ && __cpp_decltype || C
#endif //PCB_Typeof

//NOTE: For compatibility with older language versions, you need to *always*
//pass `msg`, but it may be an empty token, i.e. passing ',' after `expr`
//is enough to satisfy this macro.
#ifndef PCB_static_assert
#if defined(__cplusplus) && defined(__cpp_static_assert) && __cpp_static_assert+0 >= 200410L
#define PCB_static_assert(expr, msg) static_assert(expr, msg "")
#elif defined(__STDC_VERSION__)
#if __STDC_VERSION__+0 >= 202311L
#if PCB_COMPILER_GCC >= 90000 || PCB_COMPILER_CLANG >= 90000 || PCB_COMPILER_MSVC
#define PCB_static_assert(expr, msg) static_assert(expr, msg "")
#endif //GCC 9 || Clang 9 || surprisingly MSVC?
#elif __STDC_VERSION__ >= 201112L
//https://releases.llvm.org/3.0/docs/ClangReleaseNotes.html
#if PCB_COMPILER_GCC >= 40600 || PCB_COMPILER_CLANG >= 30000 || PCB_COMPILER_MSVC
#define PCB_static_assert(expr, msg) _Static_assert(expr, msg "")
#endif //GCC 4.6 || Clang 3 || surprisingly MSVC?
#endif //C23 || C11
#endif //C++ && __cpp_static_assert FTM || C

#ifndef PCB_static_assert
/*
 * Sorry, MSVC99 users, you'll have to live with "unused variable" warnings.
 * It's only like this for MSVC99 because otherwise it'd make using this macro annoying for everyone.
 * The workaround is as follows:
 * ```c
 * PCB_PushDiagnostics()
 * PCB_IgnoreDiagnostic(4189) //or another
 * PCB_static_assert(...);
 * PCB_PopDiagnostics()
 *```
 */
#define PCB_static_assert(expr, msg)    \
PCB_Unused static char PCB_MANGLE(static_assert_at_line)[expr ? 1 : -1]
#endif //hackish fallbacks
#endif //PCB_static_assert

#ifndef PCB_HAS_INCLUDE
#if (defined(__cplusplus) && __cplusplus+0 >= 201703L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L) || \
    (PCB_COMPILER_GCC >= 50000) || \
    (PCB_COMPILER_CLANG >= 30100) || \
    (PCB_COMPILER_TCC)
#define PCB_HAS_INCLUDE __has_include
#else
//assume that #include is available
#define PCB_HAS_INCLUDE(header) 1
#endif //whether __has_include is available
#endif //PCB_HAS_INCLUDE



//Section 1.5: Import libc, unless `PCB_USE_LIBC` is defined as 0
#ifndef PCB_USE_LIBC
#define PCB_USE_LIBC 1
#endif //PCB_USE_LIBC

//for "_s" functions
#ifndef __STDC_WANT_LIB_EXT1__
#define __STDC_WANT_LIB_EXT1__ 1
#endif //__STDC_WANT_LIB_EXT1__

//Microsoft strikes again.
#ifndef __STDC_WANT_SECURE_LIB__
#define __STDC_WANT_SECURE_LIB__ 1
#endif //__STDC_WANT_SECURE_LIB__


//These should be universally available on every single platform in
//a conforming C99+ implementation.
#include <stdarg.h>
#if (defined(__cplusplus) && __cplusplus+0 >= 201103L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 199901L)
#define PCB_HAS_VA_COPY
#endif //PCB_HAS_VA_COPY
//deprecated since C23, keywords in C++
#if defined(__STDC_VERSION__) && __STDC_VERSION__+0 < 202311L
#include <stdbool.h>
//C89 fallback for no booleans
#elif !defined(__cplusplus) && !defined(__STDC_VERSION__) && !defined(bool)
#ifndef PCB_BOOL_LOCALLY_DEFINED
#define PCB_BOOL_LOCALLY_DEFINED
//C99 doesn't define that a specific integral type is used for _Bool, so to
//preserve ABI compatibility, we can't use either int or unsigned char and
//have to hope that the compiler gives _Bool in C89 as an extension.
#define bool _Bool
#define true 1
#define false 0
#endif //PCB_BOOL_LOCALLY_DEFINED
#endif //bool
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

#if defined(PCB_USE_LIBC) && PCB_USE_LIBC+0 && __STDC_HOSTED__ == 1

#ifndef PCB_HAS_STDIO_H
#if PCB_HAS_INCLUDE(<stdio.h>)
#define PCB_HAS_STDIO_H
#endif //has stdio.h
#endif //PCB_HAS_STDIO_H

#ifndef PCB_HAS_STDLIB_H
#if PCB_HAS_INCLUDE(<stdlib.h>)
#define PCB_HAS_STDLIB_H
#endif //has stdlib.h
#endif //PCB_HAS_STDLIB_H

#ifndef PCB_HAS_ASSERT_H
#if PCB_HAS_INCLUDE(<assert.h>)
#include <assert.h>
#define PCB_HAS_ASSERT_H
#endif //has assert.h
#endif //PCB_HAS_ASSERT_H

#ifndef PCB_HAS_STRING_H
#if PCB_HAS_INCLUDE(<string.h>)
#ifndef PCB_NO_INLINE_EXPORTS
#include <string.h>
#endif //needed for inline string functions
#define PCB_HAS_STRING_H
#endif //has string.h
#endif //PCB_HAS_STRING_H

#ifndef PCB_HAS_WCHAR_H
#if PCB_HAS_INCLUDE(<wchar.h>)
#ifndef PCB_NO_INLINE_EXPORTS
#include <wchar.h>
#endif //needed for inline string functions
#define PCB_HAS_WCHAR_H
#endif //has wchar.h
#endif //PCB_HAS_WCHAR_H

#if defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 201112L && PCB_HAS_INCLUDE(<uchar.h>)
#include <uchar.h>
#define PCB_HAS_UCHAR_H
#endif //C11's uchar
//A useful command to list errno info: errno -l | sort -k2 -n
#if PCB_HAS_INCLUDE(<errno.h>)
#define PCB_HAS_ERRNO_H
#else
#ifndef errno
PCB_DeprecatedReason("errno is unavailable, this is a stub.") extern int errno_stub;
#define errno errno_stub
#endif //errno stub
#endif //has errno.h
#if PCB_HAS_INCLUDE(<inttypes.h>)
#define PCB_HAS_INTTYPES_H
#endif //has inttypes.h
#if PCB_HAS_INCLUDE(<ctype.h>)
#define PCB_HAS_CTYPE_H
#endif //has ctype.h
#if PCB_HAS_INCLUDE(<time.h>)
#define PCB_HAS_TIME_H
#endif //has time.h

#if defined(__cplusplus) && __cplusplus+0 >= 201103L
#include <type_traits>
#endif //C++

#if PCB_PLATFORM_POSIX
#if PCB_HAS_INCLUDE(<strings.h>)
#define PCB_HAS_STRINGS_H
#endif //has strings.h
#endif //POSIX-only header

#endif //PCB_USE_LIBC?

//Section 1.6: Define functions/macros that the library uses from libc.
#ifndef PCB_realloc
#ifdef PCB_HAS_STDLIB_H
#define PCB_realloc(oldPtr, newSize) realloc(oldPtr, newSize)
#else
#error "PCB requires PCB_realloc defined, but none is available. Perhaps you can't use libc, in which case you need to #define it manually."
#define PCB_realloc(oldPtr, newSize) NULL //stub
#endif //PCB_HAS_STDLIB_H
#endif //PCB_realloc

#ifndef PCB_free
#ifdef PCB_HAS_STDLIB_H
#define PCB_free(ptr) free(ptr)
#else
#error "PCB requires PCB_free defined, but none is available. Perhaps you can't use libc, in which case you need to #define it manually."
#define PCB_free(ptr) //stub
#endif //PCB_HAS_STDLIB_H
#endif //PCB_free

#ifndef PCB_memcpy
#ifdef PCB_HAS_STRING_H
#define PCB_memcpy memcpy
#endif //PCB_HAS_STRING_H
#endif //PCB_memcpy

#ifndef PCB_memmove
#ifdef PCB_HAS_STRING_H
#define PCB_memmove memmove
#endif //PCB_HAS_STRING_H
#endif //PCB_memmove

#ifndef PCB_memset
#ifdef PCB_HAS_STRING_H
#define PCB_memset memset
#endif //PCB_HAS_STRING_H
#endif //PCB_memset

#ifndef PCB_memcmp
#ifdef PCB_HAS_STRING_H
#define PCB_memcmp memcmp
#endif //PCB_HAS_STRING_H
#endif //PCB_memcmp

#ifndef PCB_strcmp
#ifdef PCB_HAS_STRING_H
#define PCB_strcmp strcmp
#endif //PCB_HAS_STRING_H
#endif //PCB_strcmp

#ifndef PCB_strncmp
#ifdef PCB_HAS_STRING_H
#define PCB_strncmp strncmp
#endif //PCB_HAS_STRING_H
#endif //PCB_strncmp

#ifndef PCB_strncasecmp
#ifdef PCB_HAS_STRINGS_H
#define PCB_strncasecmp strncasecmp
#endif //PCB_HAS_STRINGS_H
#endif //PCB_strncasecmp

#ifndef PCB_strlen
#ifdef PCB_HAS_STRING_H
#define PCB_strlen strlen
#endif //PCB_HAS_STRING_H
#endif //PCB_strlen

#ifndef PCB_strnlen
#if defined(PCB_HAS_STRING_H)
#ifdef __GLIBC__
#if __GLIBC__ >= 2 && __GLIBC_MINOR__ >= 10
#if defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE+0 >= 200809L
#define PCB_strnlen strnlen
#endif //POSIX source of strnlen
#else
#if defined(_GNU_SOURCE)
#define PCB_strnlen strnlen
#endif //GNU source of strnlen
#endif //glibc 2.10 checks
#endif //glibc
#endif //PCB_HAS_STRING_H
#endif //PCB_strnlen
//TODO: strpbrk

#ifndef PCB_wmemcmp
#ifdef PCB_HAS_WCHAR_H
#define PCB_wmemcmp wmemcmp
#endif //PCB_HAS_WCHAR_H
#endif //PCB_wmemcmp

#ifndef PCB_wcscmp
#ifdef PCB_HAS_WCHAR_H
#define PCB_wcscmp wcscmp
#endif //PCB_HAS_WCHAR_H
#endif //PCB_wcscmp

#ifndef PCB_wcsncmp
#ifdef PCB_HAS_WCHAR_H
#define PCB_wcsncmp wcsncmp
#endif //PCB_HAS_WCHAR_H
#endif //PCB_wcsncmp

#ifndef PCB_wcslen
#ifdef PCB_HAS_WCHAR_H
#define PCB_wcslen wcslen
#endif //PCB_HAS_WCHAR_H
#endif //PCB_wcslen

#ifndef PCB_wcsnlen
#ifdef PCB_HAS_WCHAR_H
#define PCB_wcsnlen wcsnlen
#endif //PCB_HAS_WCHAR_H
#endif //PCB_wcsnlen

#ifndef PCB_isspace
#ifdef PCB_HAS_CTYPE_H
#define PCB_isspace isspace
#endif //PCB_HAS_CTYPE_H
#endif //PCB_isspace

#ifdef PCB_HAS_STDIO_H
//MSVC, again being an outlier, doesn't natively support positional argument
//syntax. Therefore we need to #define macros specifically for it...smh.
//https://learn.microsoft.com/en-us/cpp/c-runtime-library/printf-p-positional-parameters
//PCB_printf is not used by the library, but is provided anyway since
//`printf` is the most widely used function from the printf family.
#ifndef PCB_printf
#if PCB_COMPILER_MSVC
#define PCB_printf _printf_p
#else
#define PCB_printf printf
#endif //MSVC scheiße
#endif //PCB_printf

#ifndef PCB_fprintf
#if PCB_COMPILER_MSVC
#define PCB_fprintf _fprintf_p
#else
#define PCB_fprintf fprintf
#endif //MSVC scheiße
#endif //PCB_fprintf

#ifndef PCB_vfprintf
#if PCB_COMPILER_MSVC
#define PCB_vfprintf _vfprintf_p
#else
#define PCB_vfprintf vfprintf
#endif //MSVC scheiße
#endif //PCB_vfprintf

#ifndef PCB_snprintf
#if PCB_COMPILER_MSVC
//This one is weird. It's named as if it was sprintf, but takes in buffer size...
//TODO: verify that this function *actually* behaves like snprintf
#define PCB_snprintf _sprintf_p
#else
#define PCB_snprintf snprintf
#endif //MSVC scheiße
#endif //PCB_snprintf

#ifndef PCB_vsnprintf
#if PCB_COMPILER_MSVC
//Another weird one.
#define PCB_vsnprintf _vsprintf_p
#else
#define PCB_vsnprintf vsnprintf
#endif //MSVC scheiße
#endif //PCB_vsnprintf

//wchar_t variants
#ifndef PCB_wprintf
#if PCB_COMPILER_MSVC
#define PCB_wprintf _wprintf_p
#else
#define PCB_wprintf wprintf
#endif //MSVC scheiße
#endif //PCB_wprintf

#ifndef PCB_fwprintf
#if PCB_COMPILER_MSVC
#define PCB_fwprintf _fwprintf_p
#else
#define PCB_fwprintf fwprintf
#endif //MSVC scheiße
#endif //PCB_fwprintf

#ifndef PCB_vfwprintf
#if PCB_COMPILER_MSVC
#define PCB_vfwprintf _vfwprintf_p
#else
#define PCB_vfwprintf vfwprintf
#endif //MSVC scheiße
#endif //PCB_vfwprintf

//This one is even weirder than `snprintf`. There is no `snwprintf`/`swprintf`
//pair, only `swprintf` that functions like `snprintf`.
#ifndef PCB_swprintf
#if PCB_COMPILER_MSVC
#define PCB_swprintf _swprintf_p
#else
#define PCB_swprintf swprintf
#endif //MSVC scheiße
#endif //PCB_swprintf

#ifndef PCB_vswprintf
#if PCB_COMPILER_MSVC
//Another weird one.
#define PCB_vswprintf _vswprintf_p
#else
#define PCB_vswprintf vswprintf
#endif //MSVC scheiße
#endif //PCB_vswprintf

#ifndef PCB_fflush
#define PCB_fflush fflush
#endif //PCB_fflush

#ifndef PCB_stdout
#define PCB_stdout stdout
#endif //PCB_stdout

#ifndef PCB_stderr
#define PCB_stderr stderr
#endif //PCB_stderr


#endif //PCB_HAS_STDIO_H

//TODO: somehow provide assertions in environments without libc
#ifndef PCB_assert
#ifdef PCB_HAS_ASSERT_H
#define PCB_assert(expr) assert(expr)
#define PCB__ASSERT_HANDLED
#else
#define PCB_assert(expr) ((expr) ? (void)0 : PCB__assert_fail(#expr, __FILE__, __LINE__, __func__))
#endif //sources of assert
#else
#define PCB__ASSERT_HANDLED //assume available
#endif //PCB_assert

#ifndef PCB_abort
#ifdef PCB_HAS_STDLIB_H
#define PCB_abort() abort()
#else
#error "PCB requires a way to abort execution in case of detected invariant or security violations."
#endif
#endif //PCB_abort

//Section 1.7: Define other useful macros
//Section 1.7.1: General purpose macros
#ifndef PCB_TODO
#define PCB_TODO(msg) PCB_assert(0 && msg " not yet implemented")
#endif //PCB_TODO

#ifndef PCB_ARRAY_LEN
//Get `arr`'s length. `arr` must be an array, otherwise the result is incorrect.
#define PCB_ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))
#endif //PCB_ARRAY_LEN

#ifndef PCB_SHIFT_UNCHECKED
//Bash-like shifting of `args` counted by `count`. If `count == 0`,
//the behavior is undefined.
#define PCB_SHIFT_UNCHECKED(count, args) (--(count), *(args)++)
#endif //PCB_SHIFT_UNCHECKED

#ifndef PCB_SHIFT
#ifdef PCB_DISABLE_ASSERT
#define PCB_SHIFT(count, args) PCB_SHIFT_UNCHECKED(count, args)
#else
//Bash-like shifting of `args` counted by `count`. Asserts that `count > 0`.
#define PCB_SHIFT(count, args) (PCB_assert((count) > 0), --(count), *(args)++)
#endif //PCB_DISABLE_ASSERT
#endif //PCB_SHIFT

#ifndef PCB__STRINGIFY
//Turn `x` preprocessor token into a string literal (helper).
#define PCB__STRINGIFY(x) #x
#endif //PCB__STRINGIFY

#ifndef PCB_STRINGIFY
//Turn `x` preprocessor token into a string literal.
#define PCB_STRINGIFY(x) PCB__STRINGIFY(x)
#endif //PCB_STRINGIFY

#ifndef PCB__CONCAT
//Concatenate `x` & `y` preprocessor tokens (helper).
#define PCB__CONCAT(x, y) x##y
#endif //PCB__CONCAT

#ifndef PCB_CONCAT
//Concatenate `x` & `y` preprocessor tokens.
#define PCB_CONCAT(x, y) PCB__CONCAT(x, y)
#endif //PCB_CONCAT

#ifndef PCB_LOC
#define PCB_LOC __FILE__ ":" PCB_STRINGIFY(__LINE__)
#endif //PCB_LOC

#ifndef PCB_LOC_FMT
#define PCB_LOC_FMT "%s:%d"
#endif //PCB_LOC_FMT

#ifndef PCB_LOC_ARG
#define PCB_LOC_ARG __FILE__, __LINE__
#endif //PCB_LOC_ARG

//Macro used for "mangling" names by adding the line number to the name.
//Portable and sufficient for most use cases.
//You may find this useful in your code, hence it's public.
#ifndef PCB_MANGLE
#define PCB_MANGLE(x) PCB_CONCAT(PCB_CONCAT(x, _), __LINE__)
#endif //PCB_MANGLE

//Macro controlling certain safety checks within the library.
#ifndef PCB_SAFETY_CHECKS
#define PCB_SAFETY_CHECKS 1
#endif //PCB_SAFETY_CHECKS

//Macro used for state validation within the library.
//You may find this useful in your code, hence it's public.
#ifndef PCB_CHECK
#if PCB_SAFETY_CHECKS < 0
//If a safety check fails, abort.
#define PCB_CHECK(cond, retValOnTrue) PCB_assert(!(cond))
#elif PCB_SAFETY_CHECKS <= 2
//Fail gracefully (default).
#define PCB_CHECK(cond, retValOnTrue) if(cond) return retValOnTrue
#elif PCB_SAFETY_CHECKS > 2
//Disable safety checks. Improves performance, but risks undefined behavior.
#define PCB_CHECK(cond, retValOnTrue)
#endif //different levels of `PCB_SAFETY_CHECKS`
#endif //PCB_CHECK

//Macro used in "methods" (in a C++ sense) to validate that the instance passed
//is non-NULL. Disabled by default.
#ifndef PCB_CHECK_SELF
#if PCB_SAFETY_CHECKS <= 0
#ifndef PCB_HAS_NONNULL_ARG
//Verify the instance argument. Action taken depends on `PCB_SAFETY_CHECKS`.
#define PCB_CHECK_SELF(self, retValOnTrue) PCB_CHECK((self) == NULL, retValOnTrue)
#else
//Compiler will hopefully diagnose it.
#define PCB_CHECK_SELF(self, retValOnTrue)
#endif //has nonnull compiler attribute
#else
//Do not verify the instance argument (default).
#define PCB_CHECK_SELF(self, retValOnTrue)
#endif //different levels of `PCB_SAFETY_CHECKS`
#endif //PCB_CHECK_SELF

#ifndef PCB_CHECK_NULL
#ifndef PCB_HAS_NONNULL_ARG
#if PCB_SAFETY_CHECKS < 0
//If a NULL check fails, abort.
#define PCB_CHECK_NULL(arg, retValOnTrue) PCB_assert((arg) != NULL)
#elif PCB_SAFETY_CHECKS <= 2
//Fail gracefully (default).
#define PCB_CHECK_NULL(arg, retValOnTrue) if((arg) == NULL) return retValOnTrue
#elif PCB_SAFETY_CHECKS > 2
//Disable NULL checks. Improves performance, but risks undefined behavior.
#define PCB_CHECK_NULL(arg, retValOnTrue)
#endif //different levels of `PCB_SAFETY_CHECKS`
#else
//Compiler will hopefully diagnose it.
#define PCB_CHECK_NULL(arg, retValOnTrue)
#endif //has nonnull compiler attribute
#endif //PCB_CHECK_NULL

//Macro used for pointer variables that should not point to the same memory,
//but it might not be the case for safety reasons.
#ifndef PCB_maybe_restrict
#if PCB_SAFETY_CHECKS > 1
//Assume the underlying thing is not aliased by any other pointer.
//Improves performance, but risks undefined behavior.
#define PCB_maybe_restrict PCB_restrict
#else
//Assume the underlying thing may be aliased by another pointer (default).
#define PCB_maybe_restrict
#endif //PCB_SAFETY_CHECKS > 1
#endif //PCB_maybe_restrict

#ifndef PCB_maybe_inline
#ifdef PCB_NO_INLINE_EXPORTS
#define PCB_maybe_inline PCBAPI
#else
#define PCB_maybe_inline static PCB_ForceInline
#endif //PCB_NO_INLINE_EXPORTS
#endif //PCB_maybe_inline

#ifndef PCB_defer_varl
/**
 * @brief Set the `var` variable to `val` and jump to `label`.
 */
#define PCB_defer_varl(var, val, label) do { var = val; goto label; } while(0)
#endif //PCB_defer_varl

#ifndef PCB_defer_l
/**
 * @brief Set the `result` variable to `val` and jump to `label`.
 * Parameterized version of `PCB_defer_varl` for `label`.
 */
#define PCB_defer_l(val, label) PCB_defer_varl(result, val, label)
#endif //PCB_defer_l

#ifndef PCB_return_defer_var
/**
 * @brief Set the `var` variable to `val` and jump to `defer`.
 * Parameterized version of `PCB_return_defer` for `var`.
 * See `PCB_defer_varl` for a more generic version.
 */
#define PCB_return_defer_var(var, val) PCB_defer_varl(var, val, defer)
#endif //PCB_return_defer_var

#ifndef PCB_return_defer
/**
 * @brief Set the `result` variable to `val` and jump to `defer`.
 * Used for resource cleanup at function exit.
 *
 * This macro uses `result` as the return variable and `defer` as the final
 * cleanup label by convention.
 * See `PCB_return_defer_var` for a more generic version.
 *
 * You can safely #define this macro in your code to whatever is best suited
 * for you prior to #include'ing the library. The library uses a private
 * version.
 */
#define PCB_return_defer(val) PCB_return_defer_var(result, val)
#endif //PCB_return_defer

/**
 * @brief Macro used for ensuring a particular storage type for enums.
 *
 * Portable applications MUST check whether `PCB_Enum_Fixed` is #defined before use.
 */
#ifndef PCB_Enum_Fixed
//Natively supported since C++11 and C23.
#if (defined(__cplusplus) && __cplusplus+0 >= 201103L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_Enum_Fixed(name, type) \
    enum name : type; typedef enum name name; enum name : type
//GCC >=15.1.0 supports fixed-width enums in older language versions as an extension.
//See https://gcc.gnu.org/onlinedocs/gcc-15.1.0/gcc/Enum-Extensions.html.
#elif PCB_COMPILER_GCC >= 150100
#ifdef __cplusplus
//This will complain about using C++11 extensions in C++98.
//__extension__ for some reason doesn't suppress this. Use `-Wno-c++11-extensions`.
#define PCB_Enum_Fixed(name, type) enum name : type
#else
#define PCB_Enum_Fixed(name, type)  \
    __extension__ enum name : type; \
    typedef enum name name;         \
    __extension__ enum name : type
#endif //C++
//Clang >=8.0.0 also seems to support this extension.
//See https://reviews.llvm.org/D52339.
#elif PCB_COMPILER_CLANG >= 80000
#if defined(__has_extension) && __has_extension(cxx_fixed_enum)+0
#define PCB_Enum_Fixed(name, type)  \
    __extension__ enum name : type; \
    typedef enum name name;         \
    __extension__ enum name : type
#endif //behind extension flag
#endif //(C++11+ || C23+) || GCC >= 15.1.0 || Clang >= 8.0.0
#endif //PCB_Enum_Fixed

/**
 * @brief Macro used for setting a particular storage type for enums.
 *
 * Important! In C below C23, enumeration constants cannot portably
 * have values that aren't representable as `int`. If you want portability,
 * you cannot define any enumeration constant greater than 32767 because `int`
 * is, at worst, 15 bits wide, excluding the sign bit.
 * To define values above that you MUST use macros or use `const` variables.
 * Neither will tell you that you're missing something in a switch statement.
 *
 * If you want a hard guarantee for enum storage, use `PCB_Enum_Fixed`.
 * Do note that it is not portable.
 */
#ifndef PCB_Enum
#ifdef PCB_Enum_Fixed
#define PCB_Enum(name, type) PCB_Enum_Fixed(name, type)
#else
#define PCB_Enum(name, type) \
    typedef type name; enum
#endif
#endif //PCB_Enum


//Section 1.7.2: template<*> struct vector in C let's goooo

#ifndef PCB_VEC_INITIAL_CAPACITY
#define PCB_VEC_INITIAL_CAPACITY 64
#endif //PCB_VEC_INITIAL_CAPACITY

#define PCB_VEC_OK 0
//Out Of Memory
#define PCB_VEC_OOM 1
//Integer OVerflow
#define PCB_VEC_IOV 2

#ifndef PCB_Vec_iov
//Check if `newcap` would cause a signed integer overflow.
//This guarantees that calculating a capacity in bytes will never cause an
//unsigned integer overflow.
//This also guarantees that a conversion of the number of elements & capacity
//fields to a signed size type will never overflow.
#define PCB_Vec_iov(vec, newcap) ((newcap) > (SIZE_MAX/2) / sizeof(*(vec)->data))
#endif //PCB_Vec_iov

#ifndef PCB_Vec_try_reserve
#ifdef __cplusplus
#define PCB_Vec_try_reserve(vec, howMany, res) do {                     \
    size_t PCB_MANGLE(N) = (howMany), PCB_MANGLE(c) = (vec)->capacity;  \
    (res) = PCB_VEC_OK;                                                 \
    if(PCB_MANGLE(N) == 0) break;                                       \
    if(PCB_MANGLE(c) == 0) PCB_MANGLE(c) = PCB_VEC_INITIAL_CAPACITY;    \
    while((vec)->length + PCB_MANGLE(N) > PCB_MANGLE(c)) {PCB_MANGLE(c) *= 2;}  \
    if(PCB_MANGLE(c) <= (vec)->capacity) break;                         \
    if(PCB_Vec_iov(vec, PCB_MANGLE(c))) {(res) = PCB_VEC_IOV; break;}   \
    void* PCB_MANGLE(d) = PCB_realloc((vec)->data, PCB_MANGLE(c)*sizeof(*(vec)->data)); \
    if(PCB_MANGLE(d) == nullptr) {(res) = PCB_VEC_OOM; break;}          \
    PCB_memcpy(&(vec)->data, &PCB_MANGLE(d), sizeof(PCB_MANGLE(d)));    \
    (vec)->capacity = PCB_MANGLE(c);                                    \
} while(0)
#else
/**
 * @brief Reserves `howMany` additional slots in `vec`.
 * The result of the operation is saved in `res`, which SHOULD be a local
 * integer variable. See `PCB_VEC_OK` and adjacent values.
 */
#define PCB_Vec_try_reserve(vec, howMany, res) do {                     \
    size_t PCB_MANGLE(N) = (howMany), PCB_MANGLE(c) = (vec)->capacity;  \
    void *PCB_MANGLE(d);                                                \
    (res) = PCB_VEC_OK;                                                 \
    if(PCB_MANGLE(N) == 0) break;                                       \
    if(PCB_MANGLE(c) == 0) PCB_MANGLE(c) = PCB_VEC_INITIAL_CAPACITY;    \
    while((vec)->length + PCB_MANGLE(N) > PCB_MANGLE(c)) {PCB_MANGLE(c) *= 2;}  \
    if(PCB_MANGLE(c) <= (vec)->capacity) break;                         \
    if(PCB_Vec_iov(vec, PCB_MANGLE(c))) {(res) = PCB_VEC_IOV; break;}   \
    PCB_MANGLE(d) = PCB_realloc((vec)->data, PCB_MANGLE(c)*sizeof(*(vec)->data)); \
    if(PCB_MANGLE(d) == NULL) {(res) = PCB_VEC_OOM; break;}             \
    (vec)->data = PCB_MANGLE(d); (vec)->capacity = PCB_MANGLE(c);       \
} while(0)
#endif //C++
#endif //PCB_Vec_try_reserve

#ifndef PCB_Vec_reserve
#ifdef __cplusplus
#define PCB_Vec_reserve(vec, howMany) do {                              \
    size_t PCB_MANGLE(N) = (howMany), PCB_MANGLE(c) = (vec)->capacity;  \
    if(PCB_MANGLE(N) == 0) break;                                       \
    if(PCB_MANGLE(c) == 0) PCB_MANGLE(c) = PCB_VEC_INITIAL_CAPACITY;    \
    while((vec)->length + PCB_MANGLE(N) > PCB_MANGLE(c)) {PCB_MANGLE(c) *= 2;}  \
    if(PCB_MANGLE(c) <= (vec)->capacity) break;                         \
    PCB_assert(!PCB_Vec_iov(vec, PCB_MANGLE(c)) && "Download more address space lmao"); \
    void* PCB_MANGLE(d) = PCB_realloc((vec)->data, PCB_MANGLE(c)*sizeof(*(vec)->data)); \
    PCB_assert(PCB_MANGLE(d) != nullptr && "Download more RAM lmao");   \
    PCB_memcpy(&(vec)->data, &PCB_MANGLE(d), sizeof(PCB_MANGLE(d)));    \
    (vec)->capacity = PCB_MANGLE(c);                                    \
} while(0)
#else
/**
 * @brief Reserves `howMany` additional slots in `vec`.
 * Asserts that capacity didn't overflow or reallocation failed.
 */
#define PCB_Vec_reserve(vec, howMany) do {                              \
    size_t PCB_MANGLE(N) = (howMany), PCB_MANGLE(c) = (vec)->capacity;  \
    void *PCB_MANGLE(d);                                                \
    if(PCB_MANGLE(N) == 0) break;                                       \
    if(PCB_MANGLE(c) == 0) PCB_MANGLE(c) = PCB_VEC_INITIAL_CAPACITY;    \
    while((vec)->length + PCB_MANGLE(N) > PCB_MANGLE(c)) {PCB_MANGLE(c) *= 2;}  \
    if(PCB_MANGLE(c) <= (vec)->capacity) break;                         \
    PCB_assert(!PCB_Vec_iov(vec, PCB_MANGLE(c)) && "Download more address space lmao"); \
    PCB_MANGLE(d) = PCB_realloc((vec)->data, PCB_MANGLE(c) * sizeof(*(vec)->data));     \
    PCB_assert(PCB_MANGLE(d) != NULL && "Download more RAM lmao");      \
    (vec)->data = PCB_MANGLE(d); (vec)->capacity = PCB_MANGLE(c);       \
} while(0)
#endif //C++
#endif //PCB_Vec_reserve

#ifndef PCB_Vec_free
#define PCB_Vec_free(vec) PCB_free((vec)->data)
#endif //PCB_Vec_free

#ifndef PCB_Vec_destroy
/**
 * @brief Destroys `vec`, i.e. frees its buffer and resets fields
 * to their default values (0 and NULL).
 */
#define PCB_Vec_destroy(vec) do {           \
    PCB_Vec_free(vec); (vec)->data = NULL;  \
    (vec)->length = (vec)->capacity = 0;    \
} while(0)
#endif //PCB_Vec_destroy

#ifndef PCB_Vec_do_append_unchecked
/**
 * @brief Actually appends `item` to `vec`.
 * If `vec->length >= vec->capacity`, the behavior is undefined.
 * You can use this instead of `PCB_Vec_append` if you know you have enough
 * space to append to reduce binary size.
 */
#define PCB_Vec_do_append_unchecked(vec, item) \
    (vec)->data[(vec)->length++] = (item)
#endif //PCB_Vec_do_append_unchecked

#ifndef PCB_Vec_do_append
#ifdef PCB_DISABLE_ASSERT
#define PCB_Vec_do_append(vec, item) PCB_Vec_do_append_unchecked(vec, item)
#else
#define PCB_Vec_do_append(vec, item) \
    (vec)->data[(PCB_assert((vec)->length < (vec)->capacity), (vec)->length++)] = (item)
#endif //PCB_DISABLE_ASSERT
#endif //PCB_Vec_do_append

#ifndef PCB_Vec_do_append_multiple
#define PCB_Vec_do_append_multiple(vec, items, howMany) do {                    \
    for(size_t PCB_MANGLE(j) = 0; PCB_MANGLE(j) < (howMany); PCB_MANGLE(j)++) { \
        (vec)->data[PCB_MANGLE(j) + (vec)->length] = (items)[PCB_MANGLE(j)];    \
    } (vec)->length += (howMany);                                               \
} while(0)
#endif //PCB_Vec_do_append_multiple

#ifndef PCB_Vec_append
/**
 * @brief Appends `item` to `vec`.
 */
#define PCB_Vec_append(vec, item) do {      \
    PCB_Vec_reserve(vec, 1);                \
    PCB_Vec_do_append_unchecked(vec, item); \
} while(0)
#endif //PCB_Vec_append

#ifndef PCB_Vec_try_append
/**
 * @brief Appends `item` to `vec`, but only if reserving its slot succeeded.
 * NOTE: `item` MAY be evaluated even if reallocation fails and therefore
 * SHOULD NOT be an expression with side effects.
 * @sa PCB_Vec_try_reserve
 */
#define PCB_Vec_try_append(vec, item, res) do {                     \
    PCB_Vec_try_reserve(vec, 1, res);                               \
    if((res) == PCB_VEC_OK) PCB_Vec_do_append_unchecked(vec, item); \
} while(0)
#endif //PCB_Vec_try_append

#ifndef PCB_Vec_append_multiple
/**
 * @brief Appends `howMany` `items` to `vec`.
 *
 * There is also `PCB_Vec_append_variadic`, which is more convenient in use,
 * but requires specifying the type of arguments provided since C doesn't have
 * type inference before C23 and `typeof` is a GNU extension, so it's not portable.
 */
#define PCB_Vec_append_multiple(vec, items, howMany) do {   \
    const size_t PCB_MANGLE(M) = (howMany);                 \
    PCB_Vec_reserve(vec, PCB_MANGLE(M));                    \
    PCB_Vec_do_append_multiple(vec, items, PCB_MANGLE(M));  \
} while(0)
#endif //PCB_Vec_append_multiple

#ifndef PCB_Vec_try_append_multiple
/**
 * @brief Appends `howMany` `items` to `vec`, but only if reserving their slots succeeds.
 * @sa PCB_Vec_try_reserve
 */
#define PCB_Vec_try_append_multiple(vec, items, howMany, res) do {  \
    const size_t PCB_MANGLE(M) = (howMany);                         \
    PCB_Vec_try_reserve(vec, PCB_MANGLE(M), res);                   \
    if((res) == PCB_VEC_OK) PCB_Vec_do_append_multiple(vec, items, PCB_MANGLE(M)); \
} while(0)
#endif //PCB_Vec_try_append_multiple

#ifndef PCB_Vec_append_variadic
/**
 * @brief Appends a variadic number of elements to `vec`.
 *
 * The `type` of a variadic argument is needed since C doesn't have
 * type inference before C23 and `typeof` is a GNU
 * extension that is not portable.
 */
#define PCB_Vec_append_variadic(vec, type, ...) do {                    \
    type PCB_MANGLE(items)[] = { __VA_ARGS__ };                         \
    size_t PCB_MANGLE(count) = PCB_ARRAY_LEN(PCB_MANGLE(items));        \
    PCB_Vec_append_multiple(vec, PCB_MANGLE(items), PCB_MANGLE(count)); \
} while(0)
#endif //PCB_Vec_append_variadic

//There is no `try` variant for `append_variadic` because it can't be retried.
//Use `PCB_Vec_try_append_multiple`.

#ifndef PCB_Vec_pop_unchecked
/**
 * @brief Pops the last element from `vec`.
 * If `vec->length == 0`, the behavior is undefined.
 */
#define PCB_Vec_pop_unchecked(vec) ((vec)->data[--(vec)->length])
#endif //PCB_Vec_pop_unchecked

#ifndef PCB_Vec_pop
#ifdef PCB_DISABLE_ASSERT
#define PCB_Vec_pop(vec) PCB_Vec_pop_unchecked(vec)
#else
/**
 * @brief Pops the last element from `vec`.
 */
#define PCB_Vec_pop(vec) \
    (vec)->data[PCB_assert((vec)->length > 0), --(vec)->length]
#endif //PCB_DISABLE_ASSERT
#endif //PCB_Vec_pop

#ifndef PCB_Vec_last_unchecked
/**
 * @brief Returns a pointer to the last element of `vec`.
 * If `vec->length == 0`, the behavior is undefined.
 */
#define PCB_Vec_last_unchecked(vec) (&(vec)->data[(vec)->length - 1])
#endif //PCB_Vec_last_unchecked

#ifndef PCB_Vec_last
#ifdef PCB_DISABLE_ASSERT
#define PCB_Vec_last(vec) PCB_Vec_last_unchecked(vec)
#else
/**
 * @brief Returns a pointer to the last element of `vec`.
 */
#define PCB_Vec_last(vec) \
    (&(vec)->data[PCB_assert((vec)->length > 0), (vec)->length - 1])
#endif //PCB_DISABLE_ASSERT
#endif //PCB_Vec_last

#ifndef PCB_Vec_clear
/**
 * @brief Clears `vec`...which literally only resets its length.
 * Use `PCB_Vec_clear_d` if elements hold data that needs to be destroyed.
 */
#define PCB_Vec_clear(vec) ((vec)->length = 0)
#endif //PCB_Vec_clear

#ifndef PCB_Vec_clear_d
/**
 * @brief Executes `destructor(ptr-to-element)` on each element and sets
 * the number of elements to 0.
 */
#define PCB_Vec_clear_d(vec, destructor) do {       \
    for(                                            \
        size_t PCB_MANGLE(i) = 0;                   \
        PCB_MANGLE(i) < (vec)->length;              \
        PCB_MANGLE(i)++                             \
    ) { destructor(&(vec)->data[PCB_MANGLE(i)]); }  \
    (vec)->length = 0;                              \
} while(0)
#endif //PCB_Vec_clear_d

//Aliases
#ifndef PCB_Vec_reset
#define PCB_Vec_reset(vec) PCB_Vec_clear(vec)
#endif //PCB_Vec_reset

#ifndef PCB_Vec_reset_d
#define PCB_Vec_reset_d(vec, destructor) PCB_Vec_clear_d(vec, destructor)
#endif //PCB_Vec_reset_d

//This (op) is kind of a stupid way to not make a 2nd macro, but it works...
#ifndef PCB__Vec_check_index
#ifdef PCB_VEC_OOB_SAFE
#define PCB__Vec_check_index(vec, index, op) if((index) op (vec)->length) break
#else
#ifdef PCB_DISABLE_ASSERT
#define PCB__Vec_check_index(vec, index, op)
#else
#define PCB__Vec_check_index(vec, index, op) PCB_assert(!((index) op (vec)->length))
#endif //PCB_DISABLE_ASSERT
#endif //PCB_VEC_OOB_SAFE
#endif //PCB__Vec_check_index

#ifndef PCB_Vec_do_insert_unchecked
#define PCB_Vec_do_insert_unchecked(vec, item, index) do {  \
    PCB_memmove(                                            \
        (vec)->data + (index) + 1,                          \
        (vec)->data + (index),                              \
        ((vec)->length - (index)) * sizeof(*(vec)->data)    \
    );                                                      \
    (vec)->data[(index)] = (item); ++(vec)->length;         \
} while(0)
#endif //PCB_Vec_do_insert_unchecked

#ifndef PCB_Vec_insert
/**
 * @brief Inserts `item` into `vec` at position `index`.
 */
#define PCB_Vec_insert(vec, item, index) do {               \
    const size_t PCB_MANGLE(i) = (index);                   \
    PCB__Vec_check_index(vec, PCB_MANGLE(i), >);            \
    PCB_Vec_reserve(vec, 1);                                \
    PCB_Vec_do_insert_unchecked(vec, item, PCB_MANGLE(i));  \
} while(0)
#endif //PCB_Vec_insert

#ifndef PCB_Vec_insert_unchecked
/**
 * @brief Inserts `item` into `vec` at position `index`.
 * If `index` > current length of `vec`, the behavior is undefined.
 */
#define PCB_Vec_insert_unchecked(vec, item, index) do { \
    PCB_Vec_reserve(vec, 1);                            \
    PCB_Vec_do_insert_unchecked(vec, item, index);      \
} while(0)
#endif //PCB_Vec_insert_unchecked

#ifndef PCB_Vec_try_insert
/**
 * @brief Inserts `item` into `vec` at position `index`,
 * but only if reserving its slot succeeds.
 */
#define PCB_Vec_try_insert(vec, item, index, res) do {          \
    const size_t PCB_MANGLE(i) = (index);                       \
    PCB__Vec_check_index(vec, PCB_MANGLE(i), >);                \
    PCB_Vec_try_insert_unchecked(vec, item, PCB_MANGLE(i), res);\
} while(0)
#endif //PCB_Vec_insert

#ifndef PCB_Vec_try_insert_unchecked
/**
 * @brief Inserts `item` into `vec` at position `index`,
 * but only if reserving its slot succeeds.
 * If `index` > current length of `vec`, the behavior is undefined.
 */
#define PCB_Vec_try_insert_unchecked(vec, item, index, res) do {\
    PCB_Vec_try_reserve(vec, 1, res);                           \
    if((res) != PCB_VEC_OK) break;                              \
    PCB_Vec_do_insert_unchecked(vec, item, index);              \
} while(0)
#endif //PCB_Vec_try_insert_unchecked

#ifndef PCB_Vec_do_erase_unchecked
#define PCB_Vec_do_erase_unchecked(vec, index) do {         \
    PCB_memmove(                                            \
        (vec)->data + (index), (vec)->data + (index) + 1,   \
        ((vec)->length - (index) - 1)*sizeof(*(vec)->data)  \
    ); --(vec)->length;                                     \
} while(0)
#endif //PCB_Vec_do_erase_unchecked

#ifndef PCB_Vec_erase
/**
 * @brief Erases the element at index `index` from `vec`.
 *
 * If the element holds any important value, it needs to be copied beforehand.
 */
#define PCB_Vec_erase(vec, index) do {              \
    const size_t PCB_MANGLE(i) = (index);           \
    PCB__Vec_check_index(vec, PCB_MANGLE(i), >=);   \
    PCB_Vec_do_erase_unchecked(vec, PCB_MANGLE(i)); \
}
#endif //PCB_Vec_erase

#ifndef PCB_Vec_erase_unchecked
/**
 * @brief Erases the element at index `index` from `vec`.
 * If `index` >= current length of `vec`, the behavior is undefined.
 */
#define PCB_Vec_erase_unchecked(vec, index) PCB_Vec_do_erase_unchecked(vec, index)
#endif //PCB_Vec_erase_unchecked

#ifndef PCB_Vec_erase_unordered
/**
 * @brief Erases the element at index `index` from `vec`, replacing it with
 * the last element for O(1) deletion, at the cost of not preserving order.
 */
#define PCB_Vec_erase_unordered(vec, index) do {                \
    const size_t PCB_MANGLE(i) = (index);                       \
    PCB__Vec_check_index(vec, PCB_MANGLE(i), >=);               \
    (vec)->data[PCB_MANGLE(i)] = (vec)->data[--(vec)->length];  \
} while(0)
#endif //PCB_Vec_erase_unordered

#ifndef PCB_Vec_erase_unordered_unchecked
/**
 * @brief Erases the element at index `index` from `vec`, replacing it with
 * the last element for O(1) deletion, at the cost of not preserving order.
 * If `index` >= current length of `vec`, the behavior is undefined.
 */
#define PCB_Vec_erase_unordered_unchecked(vec, index) \
    (vec)->data[index] = (vec)->data[--(vec)->length]
#endif //PCB_Vec_erase_unordered_unchecked

#ifndef PCB_Vec_isEmpty
#define PCB_Vec_isEmpty(vec) ((vec)->data == NULL || (vec)->length == 0)
#endif //PCB_Vec_isEmpty

#ifndef PCB_Vec_forEach
/**
 * @brief Executes `expr` on every element of `vec`.
 *
 * `expr` can be a function receiving a pointer to the element
 * or a macro for inline expressions.
 * An example usage with a macro is as follows:
 * ```c
 * //struct with `data`, `length` and `capacity` fields
 * typedef struct {
 *   int* data;
 *   size_t length;
 *   size_t capacity;
 * } Ints v = PCB_ZEROED;
 * ...
 * #define EXPR(ptr) printf("%d ", *ptr)
 * PCB_Vec_forEach(&v, EXPR);
 * #undef EXPR
 * ...
 * ```
 */
#define PCB_Vec_forEach(vec, expr)      \
for(                                    \
    size_t PCB_MANGLE(i) = 0;           \
    PCB_MANGLE(i) < (vec)->length;      \
    PCB_MANGLE(i)++                     \
) { expr(&(vec)->data[PCB_MANGLE(i)]); }
#endif //PCB_Vec_forEach

#ifndef PCB_Vec_forEach_it
/**
 * @brief Traditional for-each with an iterator.
 * Adding elements is not allowed as it may invalidate the iterator.
 *
 * An example usage is as follows:
 * ```c
 * typedef struct { int* data; size_t length; size_t capacity; } Ints;
 * ...
 * Ints v = PCB_ZEROED;
 * ...
 * PCB_Vec_forEach_it(&v, it, int) {
 *  (*it) += 69;
 * }
 * ...
 * ```
 */
#define PCB_Vec_forEach_it(vec, itName, underlyingType) \
for(                                                    \
    underlyingType *itName = (vec)->data;               \
    itName != (vec)->data + (vec)->length; itName++     \
)
#endif //PCB_Vec_forEach_it

#ifndef PCB_Vec_enumerate
/**
 * @brief Enumerate `vec` with index `i` and pointer-to-element `it`.
 * Due to limitations of C, `i` and `it` have to be wrapped inside a struct
 * named `enumPair`.
 * `i` is of type `size_t`. For now it's not possible to change that.
 * Adding elements is not allowed as it may invalidate the iterator.
 *
 * An example usage is as follows:
 * ```c
 * typedef struct {
 *     const char **data;
 *     size_t length, capacity;
 * } CStrings;
 * ...
 * CStrings cstrs = PCB_ZEROED;
 * ...
 * PCB_Vec_enumerate(&cstrs, i, it, iter, const char*) {
 *     printf("%4lu | %s\n", iter.i, *iter.it);
 * }
 * ```
 */
#define PCB_Vec_enumerate(vec, i, it, enumPair, elemType)               \
typedef struct { size_t i; elemType *it; } PCB_MANGLE(dummytypename_v); \
for(                                                                    \
    PCB_MANGLE(dummytypename_v) enumPair = { 0, (vec)->data };          \
    enumPair.i < (vec)->length; enumPair.i++, enumPair.it++             \
)
#endif //PCB_Vec_enumerate

//Section 1.7.3: Macros for C++ compatibility
#ifndef PCB_ZEROED
#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__+0 >= 202311L)
#define PCB_ZEROED {}
#else
#define PCB_ZEROED {0}
#endif //C++ || >=C23
#endif //PCB_ZEROED

#ifndef PCB_ZEROED_T
#ifdef __cplusplus
#define PCB_ZEROED_T(T) T{}
#else
#define PCB_ZEROED_T(T) (T)PCB_ZEROED
#endif //C++?
#endif //PCB_ZEROED_T

#ifndef PCB_CLITERAL
#ifdef __cplusplus
#define PCB_CLITERAL(Type) Type
#else
#define PCB_CLITERAL(Type) (Type)
#endif //C++
#endif //PCB_CLITERAL

//Sometimes, for whatever reason, code is compiled as either C or C++ and
//only a specific function needs to have C linkage.
#ifndef PCB_extern_C
#ifdef __cplusplus
#define PCB_extern_C extern "C"
#else
#define PCB_extern_C
#endif //C++
#endif //PCB_extern_C

#ifndef PCB_reinterpret_cast
#ifdef __cplusplus
#define PCB_reinterpret_cast(Type) reinterpret_cast<Type>
#else
#define PCB_reinterpret_cast(Type) (Type)
#endif //C++
#endif //PCB_reinterpret_cast

#ifndef PCB_const_cast
#ifdef __cplusplus
#define PCB_const_cast(Type) const_cast<Type>
#else
#define PCB_const_cast(Type) (Type)
#endif //C++
#endif //PCB_const_cast


//Section 1.7.4: Macros for views, slices
#ifndef PCB_View_Vec_unchecked
/**
 * @brief Constructs a view on vector `vec` in the range of
 * [`start`, `end`). If `vec->data == NULL` or `start > end` or
 * `end > vec->length`, the behavior is undefined.
 */
#define PCB_View_Vec_unchecked(vec, start, end) \
    { (vec)->data + (start), (size_t)((end) - (start)) }
#endif //PCB_View_Vec_unchecked

#ifndef PCB_View_Arr_unchecked
/**
 * @brief Constructs a view on array (!) `arr` in the range of [`start`, `end`).
 * Used similarly to `PCB_View_Vec_unchecked`, except it's only valid for arrays,
 * like `int arr[16];`.
 * If `start > end`, the behavior is undefined.
 */
#define PCB_View_Arr_unchecked(arr, start, end) \
    { &(arr)[start], (size_t)((end) - (start)) }
#endif //PCB_View_Arr_unchecked

#ifndef PCB_View_Ptr_unchecked
/**
 * @brief Constructs a view on a pointer `ptr` in the range of [`start`, `end`).
 * If `ptr == NULL || start > end` or `end` goes out of bounds,
 * the behavior is undefined.
 */
#define PCB_View_Ptr_unchecked(ptr, start, end) \
    { (ptr) + (start), (size_t)((end) - (start)) }
#endif //PCB_View_Ptr_unchecked

#ifndef PCB_View_Vec
#ifdef PCB_DISABLE_ASSERT
#define PCB_View_Vec(vec, start, end) PCB_View_Vec_unchecked(vec, start, end)
#else
/**
 * @brief Constructs a view on vector `vec` in the range of
 * [`start`, `end`).
 *
 * Example:
 * ```c
 * typedef struct { int* data; size_t length; size_t capacity; } Ints;
 * typedef struct { const int* data; size_t length; } Ints_view;
 * ...
 * Ints my_cool_integers = {0};
 * ...
 * Ints_view look_at_my_integers = PCB_View_Vec(&my_cool_integers, 6, 9);
 * ```
 */
#define PCB_View_Vec(vec, start, end)  {                                \
    ((end) - (start) != 0 ? PCB_assert((vec)->data != NULL) : (void)0,  \
     (vec)->data + (start)),                                            \
    (PCB_assert((PCB_ssize_t)(start) <= (PCB_ssize_t)(end)),            \
     PCB_assert((PCB_ssize_t)(end)   <= (PCB_ssize_t)(vec)->length),    \
     (size_t)((end) - (start)))                                         \
}
//For those wondering about casts to ssize_t: it's to suppress warnings about
//"unsigned comparison with 0 is always <true/false>" when passing literals
//to `start`/`end`.
//Same deal with casts to size_t, but this time to suppress
//"narrowing conversion", again for literals.
//There is no other way around it.
#endif //PCB_DISABLE_ASSERT
#endif //PCB_View_Vec

#ifndef PCB_View_Arr
#ifdef PCB_DISABLE_ASSERT
#define PCB_View_Arr(arr, start, end) PCB_View_Arr_unchecked(arr, start, end)
#else
/**
 * @brief Constructs a view on array (!) `arr` in the range of [`start`, `end`).
 * Used similarly to `PCB_View_Vec`, except it's only valid for arrays,
 * like `int arr[16];`.
 */
#define PCB_View_Arr(arr, start, end) {                         \
     &(arr)[start],                                             \
    (PCB_assert((PCB_ssize_t)(start) <= (PCB_ssize_t)(end)),    \
     PCB_assert((PCB_ssize_t)(end)   <= PCB_ARRAY_LEN(arr)),    \
     (size_t)((end) - (start)))                                 \
}
#endif //PCB_DISABLE_ASSERT
#endif //PCB_View_Arr

#ifndef PCB_View_Ptr
#ifdef PCB_DISABLE_ASSERT
#define PCB_View_Ptr(ptr, start, end) PCB_View_Ptr_unchecked(ptr, start, end)
#else
/**
 * @brief Constructs a view on pointer `ptr` in the range of [`start`, `end`).
 * If `end` goes out of bounds, the behavior is undefined.
 */
#define PCB_View_Ptr(ptr, start, end) {                         \
    ((end) - (start) != 0 ? PCB_assert((ptr) != NULL) : (void)0,\
     (ptr) + (start)),                                          \
    (PCB_assert((PCB_ssize_t)(start) <= (PCB_ssize_t)(end)),    \
     (size_t)((end) - (start)))                                 \
}
#endif //PCB_DISABLE_ASSERT
#endif //PCB_View_Ptr


#ifndef PCB_View_Vec_T
/**
 * @brief Constructs a view of type `viewType` on vector `vec` in the range of
 * [`start`, `end`).
 * Primarily meant to be used when passing views by value to functions.
 * Example:
 * ```c
 * typedef struct { int* data; size_t length; size_t capacity; } Ints;
 * typedef struct { const int* data; size_t length; } Ints_view;
 * void print_ints(Ints_view ints) {
 *     for(size_t i = 0; i < ints.length; i++) {
 *         printf("%d ", ints.data[i]);
 *     }
 *     printf("\n");
 * }
 * ...
 * Ints my_cool_integers = {0};
 * ...
 * print_ints(PCB_View_Vec_T(&my_cool_integers, 6, 9, Ints_view));
 * ```
 */
#define PCB_View_Vec_T(vec, start, end, viewType) \
    (PCB_CLITERAL(viewType) PCB_View_Vec(vec, start, end))
#endif //PCB_View_Vec_T

#ifndef PCB_View_Arr_T
/**
 * @brief Constructs a view of type `viewType` on array (!) `arr` in the range of
 * [`start`, `end`).
 * Used similarly to `PCB_View_Vec_T`, except it's only valid for arrays,
 * like `int arr[16];`.
 */
#define PCB_View_Arr_T(arr, start, end, viewType) \
    (PCB_CLITERAL(viewType) PCB_View_Arr(arr, start, end))
#endif //PCB_View_Arr_T

#ifndef PCB_View_Ptr_T
/**
 * @brief Constructs a view of type `viewType` on pointer `ptr` in the range of
 * [`start`, `end`).
 * If `end` goes out of bounds, the behavior is undefined.
 */
#define PCB_View_Ptr_T(ptr, start, end, viewType) \
    (PCB_CLITERAL(viewType) PCB_View_Ptr(ptr, start, end))
#endif //PCB_View_Ptr_T



#ifndef PCB_View_Vec_A
/**
 * @brief Constructs a view on the entire vector `vec`.
 */
#define PCB_View_Vec_A(vec) PCB_View_Vec(vec, 0, (vec)->length)
#endif //PCB_View_Vec_A

#ifndef PCB_View_Arr_A
/**
 * @brief Constructs a view on the entire array (!) `arr`.
 * Used similarly to `PCB_View_Vec_A`, except it's only valid for arrays,
 * like `int arr[16];`.
 */
#define PCB_View_Arr_A(arr) PCB_View_Arr(arr, 0, PCB_ARRAY_LEN(arr))
#endif //PCB_View_Arr_A

#ifndef PCB_View_Ptr_A
/**
 * @brief Constructs a view on pointer `ptr` in the range of [0, `end`).
 * This differs from both `PCB_View_Vec_A` and `PCB_View_Arr_A` where `end` is
 * known. In the case of pointers, you are the one that provides the upper bound.
 *
 * If `end` goes out of bounds, the behavior is undefined.
 */
#define PCB_View_Ptr_A(ptr, end) PCB_View_Ptr(ptr, 0, end)
#endif //PCB_View_Ptr_A


#ifndef PCB_View_Vec_A_T
/**
 * @brief Constructs a view of type `viewType` on the entire vector `vec`.
 */
#define PCB_View_Vec_A_T(vec, viewType) \
    PCB_View_Vec_T(vec, 0, (vec)->length, viewType)
#endif //PCB_View_Vec_A_T

#ifndef PCB_View_Arr_A_T
/**
 * @brief Constructs a view of type `viewType` on the entire array (!) `arr`.
 * Used similarly to `PCB_View_Vec_A_T`, except it's only valid for arrays,
 * like `int arr[16];`.
 */
#define PCB_View_Arr_A_T(arr, viewType) \
    PCB_View_Arr_T(arr, 0, PCB_ARRAY_LEN(arr), viewType)
#endif //PCB_View_Arr_A_T

#ifndef PCB_View_Ptr_A_T
/**
 * @brief Constructs a view of type `viewType` on a pointer `ptr`
 * in the range of [0, `end`).
 * This differs from both `PCB_View_Vec_A_T` and `PCB_View_Arr_A_T` where `end` is
 * known. In the case of pointers, you are the one that provides the upper bound.
 *
 * If `end` goes out of bounds, the behavior is undefined.
 */
#define PCB_View_Ptr_A_T(ptr, viewType, end) PCB_View_Ptr_T(ptr, 0, end, viewType)
#endif //PCB_View_Ptr_A_T

#ifndef PCB_View_raw
/**
 * @brief Constructs a view from a raw pointer and length.
 * Syntax sugar for `PCB_View_Ptr_A`.
 */
#define PCB_View_raw(ptr, len) PCB_View_Ptr_A(ptr, len)
#endif //PCB_View_raw

#ifndef PCB_View_raw_T
/**
 * @brief Constructs a view of type `viewType` from a raw pointer and length.
 * Syntax sugar for `PCB_View_Ptr_A_T`.
 */
#define PCB_View_raw_T(ptr, len, viewType) PCB_View_Ptr_A_T(ptr, viewType, len)
#endif //PCB_View_raw_T



#ifndef PCB_Slice_Vec
/**
 * @brief Constructs a slice of vector `vec` in the range of
 * [`start`, `end`).
 * Functionally identical to `PCB_View_Vec`. Use with slice types for clarity.
 */
#define PCB_Slice_Vec(vec, start, end) PCB_View_Vec(vec, start, end)
#endif //PCB_Slice_Vec

#ifndef PCB_Slice_Arr
/**
 * @brief Constructs a slice of array (!) `arr` in the range of
 * [`start`, `end`).
 * Functionally identical to `PCB_View_Arr`. Use with slice types for clarity.
 */
#define PCB_Slice_Arr(arr, start, end) PCB_View_Arr(arr, start, end)
#endif //PCB_Slice_Arr

#ifndef PCB_Slice_Ptr
/**
 * @brief Constructs a slice of pointer `ptr` in the range of
 * [`start`, `end`).
 * Functionally identical to `PCB_View_Ptr`. Use with slice types for clarity.
 */
#define PCB_Slice_Ptr(ptr, start, end) PCB_View_Ptr(ptr, start, end)
#endif //PCB_Slice_Ptr


#ifndef PCB_Slice_Vec_T
/**
 * @brief Constructs a slice of type `sliceType` on vector `vec`
 * in the range of [`start`, `end`).
 * Functionally identical to `PCB_View_Vec_T`. Use with slice types for clarity.
 */
#define PCB_Slice_Vec_T(vec, start, end, sliceType) \
    PCB_View_Vec_T(vec, start, end, sliceType)
#endif //PCB_Slice_Vec_T

#ifndef PCB_Slice_Arr_T
/**
 * @brief Constructs a slice of type `sliceType` on array (!) `arr`
 * in the range of [`start`, `end`).
 * Functionally identical to `PCB_View_Arr_T`. Use with slice types for clarity.
 */
#define PCB_Slice_Arr_T(arr, start, end, sliceType) \
    PCB_View_Arr_T(arr, start, end, sliceType)
#endif //PCB_Slice_Arr_T

#ifndef PCB_Slice_Ptr_T
/**
 * @brief Constructs a slice of type `sliceType` on pointer `ptr`
 * in the range of [`start`, `end`).
 * Functionally identical to `PCB_View_Ptr_T`. Use with slice types for clarity.
 */
#define PCB_Slice_Ptr_T(ptr, start, end, sliceType) \
    PCB_View_Ptr_T(ptr, start, end, sliceType)
#endif //PCB_Slice_Ptr_T


#ifndef PCB_Slice_Vec_A
/**
 * @brief Constructs a slice on the entire vector `vec`.
 * Functionally identical to `PCB_View_Vec_A`. Use with slice types for clarity.
 */
#define PCB_Slice_Vec_A(vec) PCB_Slice_Vec(vec, 0, (vec)->length)
#endif //PCB_Slice_Vec_A

#ifndef PCB_Slice_Arr_A
/**
 * @brief Constructs a slice on the entire array (!) `arr`.
 * Functionally identical to `PCB_View_Arr_A`. Use with slice types for clarity.
 */
#define PCB_Slice_Arr_A(arr) PCB_Slice_Arr(arr, 0, PCB_ARRAY_LEN(arr))
#endif //PCB_Slice_Arr_A

#ifndef PCB_Slice_Ptr_A
/**
 * @brief Constructs a slice on pointer `ptr` in the range of [0, `end`).
 * This differs from both `PCB_Slice_Vec_A` and `PCB_Slice_Arr_A` where `end` is
 * known. In the case of pointers, you are the one that provides the upper bound.
 *
 * Functionally identical to `PCB_View_Ptr_A`. Use with slice types for clarity.
 */
#define PCB_Slice_Ptr_A(ptr, end) PCB_Slice_Ptr(ptr, 0, end)
#endif //PCB_Slice_Ptr_A


#ifndef PCB_Slice_Vec_A_T
/**
 * @brief Constructs a slice of type `sliceType` on the entire vector `vec`.
 * Functionally identical to `PCB_View_Vec_A_T`. Use with slice types for clarity.
 */
#define PCB_Slice_Vec_A_T(vec, sliceType) \
    PCB_Slice_Vec_T(vec, 0, (vec)->length, sliceType)
#endif //PCB_Slice_Vec_A_T

#ifndef PCB_Slice_Arr_A_T
/**
 * @brief Constructs a slice of type `sliceType` on the entire array (!) `arr`.
 * Functionally identical to `PCB_View_Arr_A_T`. Use with slice types for clarity.
 */
#define PCB_Slice_Arr_A_T(arr, sliceType) \
    PCB_Slice_Arr_T(arr, 0, PCB_ARRAY_LEN(arr), sliceType)
#endif //PCB_Slice_Arr_A_T

#ifndef PCB_Slice_Ptr_A_T
/**
 * @brief Constructs a slice of type `viewType` on a pointer `ptr`
 * in the range of [0, `end`).
 * This differs from both `PCB_Slice_Vec_A_T` and `PCB_Slice_Arr_A_T` where `end` is
 * known. In the case of pointers, you are the one that provides the upper bound.
 *
 * Functionally identical to `PCB_View_Ptr_A_T`. Use with slice types for clarity.
 */
#define PCB_Slice_Ptr_A_T(ptr, sliceType, end) \
    PCB_Slice_Ptr_T(ptr, 0, end, sliceType)
#endif //PCB_Slice_Ptr_A_T

#ifndef PCB_Slice_raw
/**
 * @brief Constructs a slice from a raw pointer and length.
 * Syntax sugar for `PCB_Slice_Ptr_A`.
 */
#define PCB_Slice_raw(ptr, len) PCB_Slice_Ptr_A(ptr, len)
#endif //PCB_Slice_raw

#ifndef PCB_Slice_raw_T
/**
 * @brief Constructs a slice of type `sliceType` from a raw pointer and length.
 * Syntax sugar for `PCB_Slice_Ptr_A_T`.
 */
#define PCB_Slice_raw_T(ptr, len, sliceType) PCB_Slice_Ptr_A_T(ptr, sliceType, len)
#endif //PCB_Slice_raw_T



//Section 1.7.5: Other macros
//Even though C99 describes "z" as the format specifier for size_t, it was not
//historically recognized for a long time by various printf implementations.
//This macro provides a portable alternative using appropiate integral types.
#ifndef PCB_SIZE_FMT
#if SIZE_MAX == UINT_MAX
#define PCB_SIZE_FMT "%u"
#elif SIZE_MAX == ULONG_MAX
#define PCB_SIZE_FMT "%lu"
#elif SIZE_MAX == ULLONG_MAX
#define PCB_SIZE_FMT "%llu"
#else
#error "size_t must be at least 16 bits wide. This system isn't compliant with ISO C99."
#define PCB_SIZE_FMT "%u" //stub
#endif //sizes of size_t
#endif //PCB_SIZE_FMT

//Same for ssize_t.
#ifndef PCB_SSIZE_FMT
#if SIZE_MAX == UINT_MAX
#define PCB_SSIZE_FMT "%d"
#elif SIZE_MAX == ULONG_MAX
#define PCB_SSIZE_FMT "%ld"
#elif SIZE_MAX == ULLONG_MAX
#define PCB_SSIZE_FMT "%lld"
#else
#error "size_t must be at least 16 bits wide. This system isn't compliant with ISO C99."
#define PCB_SSIZE_FMT "%d" //stub
#endif //sizes of size_t
#endif //PCB_SSIZE_FMT

#ifndef PCB_VA_forEach_until
#define PCB_VA_forEach_until(args, argType, end, name)  \
for(                                                    \
    argType name = va_arg((args), argType);             \
    name != (end);                                      \
    name = va_arg((args), argType)                      \
)
#endif //PCB_VA_forEach_until

//for-each for arrays. See `PCB_Vec_forEach_it` for details.
#ifndef PCB_Arr_forEach_it
#define PCB_Arr_forEach_it(arr, itName, underlyingType) \
for(                                                    \
    underlyingType *itName = &(arr)[0];                 \
    itName != &(arr)[PCB_ARRAY_LEN(arr)]; itName++      \
)
#endif //PCB_Arr_forEach_it

//Enumeration for arrays. See `PCB_Vec_enumerate` for details.
#ifndef PCB_Arr_enumerate
#define PCB_Arr_enumerate(arr, i, it, enumPair, type)               \
typedef struct { size_t i; type *it; } PCB_MANGLE(dummytypename_a); \
for(                                                                \
    PCB_MANGLE(dummytypename_a) enumPair = { 0, &(arr)[0] };        \
    enumPair.i < PCB_ARRAY_LEN(arr); enumPair.i++, enumPair.it++    \
)
#endif //PCB_Arr_enumerate

#if PCB_ARCH_x86_64 || PCB_ARCH_x86
/**
 * @brief Query processor information and/or its features.
 * @param cpuinfo must be an array of at least 4 `int`s and corresponds to
 * EAX, EBX, ECX, EDX registers, in that order.
 * @param fn main argument for the instruction, corresponds to EAX.
 * @param subfn additional argument for the instruction, sometimes unused.
 * Whether it's used depends on `fn`, should be set to 0 if not used.
 * Corresponds to ECX.
 *
 * See one of:
 * - https://en.wikipedia.org/wiki/CPUID,
 * - https://www.felixcloutier.com/x86/cpuid,
 * - Intel® 64 and IA-32 Architectures Software Developer Manuals
 * for specifics about information returned by CPUID.
 */
#ifndef PCB_cpuid
#if PCB_COMPILER_MSVC
#define PCB_cpuid(cpuinfo, fn, subfn) __cpuidex(cpuinfo, fn, subfn)
#elif PCB_COMPILER_GCC || PCB_COMPILER_CLANG || PCB_COMPILER_TCC
#define PCB_cpuid(cpuinfo, fn, subfn) \
    __asm__(                    \
        "cpuid\n\t"             \
        : "=a" ((cpuinfo)[0]),  \
          "=b" ((cpuinfo)[1]),  \
          "=c" ((cpuinfo)[2]),  \
          "=d" ((cpuinfo)[3])   \
        : "0" (fn),             \
          "2" (subfn)           \
    )
#endif //compilers

#define PCB_cpuid_has_lzcnt(cpuinfo)    ((cpuinfo)[2] & (1 << 5))
#define PCB_cpuid_has_bmi(cpuinfo)      ((cpuinfo)[1] & (1 << 3))
#define PCB_cpuid_has_avx2(cpuinfo)     ((cpuinfo)[1] & (1 << 5))
#define PCB_cpuid_has_avx(cpuinfo)      ((cpuinfo)[2] & (1 << 28))
#define PCB_cpuid_has_sse4_2(cpuinfo)   ((cpuinfo)[2] & (1 << 20))
//Note that these require an appropriate cpuid query.

#endif //PCB_cpuid
#endif //only makes sense for x86(_64)


//Section 1.8: Import platform-specific header files
#if PCB_PLATFORM_WINDOWS
#include <windef.h>
#elif PCB_PLATFORM_POSIX
#include <sys/types.h>
#include <dirent.h>
#if PCB_PLATFORM_LINUX
#endif //Linux-specific definitions
#endif //platform-specific APIs



//Section 1.9: Import architecture-specific header files
#if PCB_ARCH_x86_64
#if PCB_COMPILER_MSVC
#include <intrin.h>
#elif PCB_COMPILER_GCC || PCB_COMPILER_CLANG
//Only needed for the implementation.
#endif //compilers
#endif //architectures



//Section 2: declarations of library structures, enums, functions, etc.
#ifdef PCB_BUILD_DYN
#ifndef PCB_DYN
#define PCB_DYN
#endif //PCB_DYN
#endif //PCB_BUILD_DYN implies PCB_DYN

#ifndef PCBAPI
#if PCB_PLATFORM_WINDOWS
//we are building a DLL
#ifdef PCB_BUILD_DYN
#define PCBAPI __declspec(dllexport)
//we are *using* a DLL
#elif defined(PCB_DYN)
#define PCBAPI __declspec(dllimport)
#endif //DLL-related options
#else
#ifdef PCB_BUILD_DYN
#define PCBAPI __attribute__((__visibility__("default")))
#endif //override visibility on non-Windows platforms
#endif //platform
#endif //PCBAPI

#ifndef PCBAPI
#define PCBAPI
#endif //PCBAPI

#ifndef PCBCALL
#if PCB_PLATFORM_WINDOWS
#define PCBCALL __cdecl
#else
#define PCBCALL
#endif //use C calling convention on Windows
#endif //PCBCALL, by default the C calling convention


#ifdef __cplusplus
extern "C" {
#endif //C++

//The user may not need declarations, for example if only macros are used.
//This macro allows for a slight preprocessor optimization by omitting declarations.
#ifndef PCB_NO_DECLARATIONS
//ssize_t is useful, but POSIX-specific for...reasons.
//We provide a portable variant.
//And before you complain that "_t iS a ReSeRvEd IdEnTiFiEr"...shut up.
#if PCB_PLATFORM_POSIX
typedef ssize_t PCB_ssize_t;
#else
#if SIZE_MAX == UINT_MAX
typedef int PCB_ssize_t;
#elif SIZE_MAX == ULONG_MAX
typedef long PCB_ssize_t;
#elif SIZE_MAX == ULLONG_MAX
typedef long long PCB_ssize_t;
#else
#error "size_t must be at least 16 bits wide. This system isn't compliant with ISO C99."
typedef int PCB_ssize_t; //stub
#endif //sizes
#endif //PCB_ssize_t



#ifdef PCB_Enum_Fixed
/**
 * @brief Mapping of different status sources.
 * See `PCB_Status` for the reasoning behind this system.
 *
 * Ranges of what is permitted for use by whom are as follows:
 *
 * [0; PCB_STATUS_DOMAIN_FIRST_NONSYSTEM): reserved.
 *
 * [PCB_STATUS_DOMAIN_FIRST_NONSYSTEM; PCB_STATUS_DOMAIN_FIRST_USER):
 * intended for use by libraries. User code should not use this range.
 *
 * This range is globally shared and therefore requires consensus for
 * who is allocated what. For now, this library is the source of truth.
 *
 * To get a domain for your own library, contact maintainers of this library.
 *
 * [PCB_STATUS_DOMAIN_FIRST_USER; 0xFFFFFFFF]: free for use by user code.
 */
PCB_Enum_Fixed(PCB_Status_Domain, uint32_t) {
    /**
     * @brief Domain indicating that the operation was successful.
     * The meaning of `code` is defined by the user.
     */
    PCB_STATUS_DOMAIN_SUCCESS = 0,
    /**
     * @brief Special domain that portably describes the most common
     * error conditions.
     * `code` corresponds to values defined in `PCB_Common_Error`.
     */
    PCB_STATUS_DOMAIN_COMMON = 1,
    /**
     * @brief Status comes from the C library.
     * `code` corresponds to `errno`.
     */
    PCB_STATUS_DOMAIN_C = 2,
    /**
     * @brief Status comes from a POSIX API.
     * `code` usually corresponds to `errno`, but some POSIX functions
     * return it directly.
     */
    PCB_STATUS_DOMAIN_POSIX = 3,
    /**
     * @brief Status comes from the Windows API.
     * `code` corresponds to the value returned by `GetLastError()`.
     */
    PCB_STATUS_DOMAIN_WINAPI = 4,
    /**
     * @brief Special domain that portably describes I/O errors.
     * `code` corresponds to values defined in `PCB_IO_Error`.
     */
    PCB_STATUS_DOMAIN_IO = 5,
    /**
     * @brief Special domain that portably describes filesystem errors.
     * `code` corresponds to values defined in `PCB_FS_Error`.
     */
    PCB_STATUS_DOMAIN_FS = 6,
    /**
     * @brief Special domain that portably describes network errors.
     * Reserved for future implementation.
     */
    PCB_STATUS_DOMAIN_NET = 7,
    /**
     * @brief Special domain that describes errors encountered by processes,
     * i.e. instances of programs running under and managed by an operating system.
     * `code` corresponds to values defined in `PCB_Proc_Error`.
     *
     * Implementations SHALL NOT use this domain when not running under
     * an operating system.
     */
    PCB_STATUS_DOMAIN_PROC = 8,
    /**
     * @brief Special domain that describes errors, which affect an
     * operating system as a whole.
     * `code` corresponds to values defined in `PCB_OS_Error`.
     *
     * Implementations SHALL NOT use this domain when not running under
     * an operating system.
     */
    PCB_STATUS_DOMAIN_OS = 9,
    /**
     * @brief Status comes from PCB.
     * `code` corresponds to values defined in `PCB_Result`.
     */
    PCB_STATUS_DOMAIN_PCB = 65536,
    /**
     * @brief Status comes from PCB's build system.
     * `code` corresponds to values defined in `PCB_Build_Result`.
     */
    PCB_STATUS_DOMAIN_PCB_BUILD = 65537,
};
#else
/*
 * Fallback to using macros.
 *
 * Enumerations are strongly preferred here because you will get warned about
 * something not being handled in a switch statement (if you use proper
 * compiler diagnostics, that is), which you want for error handling code.
 * Macros can't give such guarantees.
 *
 * One may say that such duplication is even worse, but that's a problem for
 * maintainers of this library to deal with.
 */
typedef uint32_t PCB_Status_Domain;
#define PCB_STATUS_DOMAIN_SUCCESS (PCB_Status_Domain)0
#define PCB_STATUS_DOMAIN_COMMON (PCB_Status_Domain)1
#define PCB_STATUS_DOMAIN_C (PCB_Status_Domain)2
#define PCB_STATUS_DOMAIN_POSIX (PCB_Status_Domain)3
#define PCB_STATUS_DOMAIN_WINAPI (PCB_Status_Domain)4
#define PCB_STATUS_DOMAIN_IO (PCB_Status_Domain)5
#define PCB_STATUS_DOMAIN_FS (PCB_Status_Domain)6
#define PCB_STATUS_DOMAIN_NET (PCB_Status_Domain)7
#define PCB_STATUS_DOMAIN_PROC (PCB_Status_Domain)8
#define PCB_STATUS_DOMAIN_OS (PCB_Status_Domain)9
#define PCB_STATUS_DOMAIN_PCB (PCB_Status_Domain)65536
#define PCB_STATUS_DOMAIN_PCB_BUILD (PCB_Status_Domain)65537
#endif //provide an actual enumeration if possible, fallback to macros
/**
 * @brief The first 2^16 domains are permanently reserved for mapping to
 * various standard or de-facto-standard sources, including various
 * international standards, RFCs and long-lived, established APIs.
 *
 * Applications MUST NOT define their own meaning for any domain falling
 * within the range [0; <this value>) unless they control the entire
 * runtime environment (for example embedded systems) and are prepared
 * for potential refactoring from upstream changes.
 */
#define PCB_STATUS_DOMAIN_FIRST_NONSYSTEM (PCB_Status_Domain)65536
/**
 * @brief The entire range [<this value>; 0xFFFFFFFF] is reserved for use
 * by user code. Applications are free to use this entire range
 * however they see fit.
 *
 * Importantly, libraries are not allowed to use any domain falling
 * within this range, unless the library is local to a specific project or
 * organization.
 * This is to avoid collisions. Generally speaking, a single
 * project/organization is coordinated and can resolve potential collisions
 * internally. That may not be true for different projects.
 */
#define PCB_STATUS_DOMAIN_FIRST_USER (PCB_Status_Domain)0x80000000

/**
 * @brief Convert a user domain to a more human-friendly value, which can be read
 * without inducing a headache from big integers.
 */
#define PCB_STATUS_DOMAIN_FROM_USER_RANGE(domain) \
    (PCB_Status_Domain)((domain) - PCB_STATUS_DOMAIN_FIRST_USER)
/**
 * @brief Convert a human-friendly value to a range specified by `PCB_Status_Domain`.
 */
#define PCB_STATUS_DOMAIN_TO_USER_RANGE(domain) \
    (PCB_Status_Domain)((domain) + PCB_STATUS_DOMAIN_FIRST_USER)

/**
 * @brief An attempt to standardize error handling.
 *
 * Systems often use integer values, often called "error codes", to convey
 * what happened. Whether it's a good approach or something like exceptions
 * are better is a different topic.
 *
 * An issue with this approach arises across project boundaries.
 * One source may define code 1 as "not found", another as "timed out"
 * and yet another as "permission denied".
 * If these are used in a single API, blindly returning an error code is less
 * than useless. What caused the problem? How can the code be informed of
 * exactly what happened?
 *
 * It is therefore required to somehow distinguish different sources of errors.
 * This can be done within a single project in different ways, for example
 * by masking the upper bits of the code with another integer as identifier.
 * However, this only works for executable programs that can make assumptions
 * about how they're used, something which libraries cannot do.
 * Moreover, libraries themselves may depend on other libraries, which may themselves
 * depend on other libraries, which...you get the point. How can such library
 * communicate the exact cause to application code in a machine-readable way?
 *
 * This is where the concept of "domains" comes into play.
 * Having different sets of error codes stops being a problem if the source of
 * an error can be easily identified - one can just query the error source.
 * If everyone can agree on what value corresponds to what source, we're done.
 * Problem solved?
 *
 * No, there needs to be some authority that defines rules around domain
 * registration and usage that is trusted by everyone.
 *
 * At the point of writing this, that authority is PCB - this project.
 * PCB does not, however, intend to become the critical pillar of the entire
 * software world, despite the fitting name. It'd be best to have a commitee
 * or a voting system for that purpose.
 * That being said, it'd be really nice to have a standard way of handling errors.
 *
 * Back to domains. Certain domains are permanently reserved.
 *
 * Notably, domain 0 is the "success" domain, intended for use by all as a common
 * way of signaling that nothing failed/everything is OK.
 *
 * Certain APIs are so common that it makes sense to standardize them.
 * Currently, these include libc, POSIX and WinAPI.
 *
 * Commonly used protocols that everyone can agree to also fall into the reserved
 * category, for example HTTP (domain currently unassigned).
 *
 * There is also a "common" domain intended for portably describing most
 * commonly encountered errors.
 *
 * Lastly, projects that can make assumptions get a massive dedicated range of
 * over 2 billion domains.
 *
 * Libraries are not included in these listing because, as already stated, they
 * can't assume what the developer using them will do. Because of this, libraries
 * wanting to use this system should contact maintainers of this project
 * to acquire their own dedicated domain (or possibly multiple, but within reason).
 * Maybe sometime in the future this approach will become so widespread that
 * a commitee will form around it, who knows.
 *
 * This approach isn't perfect; sometimes additional information
 * besides a code is required.
 * Currently there doesn't seem to be a good ABI-stable approach for this besides
 * returning opaque pointers.
 * As a workaround, you can store extended information in thread-local storage.
 * Assigning certain code ranges dynamically to associate specific events
 * to entries in TLS (to avoid overriding one existing value
 * and losing information) may also help, though this makes the error reporting
 * itself stateful. No good way out...
 *
 * To use this scheme effectively, here are some general tips:
 * - You should list all domains possibly returned by a particular function in
 *   its documentation.
 * - For success, you can use `PCB_OK(X)` or just `OK(X)`, where `X` is
 *   some additional status, if any.
 *   For no additional status on success, use `PCB_OK()` or `OK()`.
 *   You can also use code 0 and a domain of your choice to signal success,
 *   but the success domain is still preferred.
 * - The "common" domain contains portable constants for the most
 *   commonly encountered error conditions. If you're unsure what to return,
 *   there's a good chance that your error condition maps to one of its
 *   values. If you feel like a value should be added there, contact maintainers
 *   of this library.
 *   See `PCB_Common_Error` for details.
 * - If a library you're using doesn't have a registered domain, you can make
 *   a best guess for the enum name (for a foobar library, it might be
 *   `PCB_STATUS_DOMAIN_FOOBAR`) and intentionally create a constant
 *   with the `PCB_STATUS_DOMAIN_` prefix in your code using a domain
 *   from the user range.
 *   That way if/when the library gets a dedicated domain, you'll get
 *   a "constant redefinition" diagnostic and will know to update.
 * - If you maintain a library and decide to reserve a domain (or multiple),
 *   you should provide a constant that is most likely to cause a collision
 *   according to the point above.
 */
typedef struct PCB_Status {
    PCB_Status_Domain domain;
    /**
     * @brief Implementation-defined value, meaning of which depends on `domain`.
     * There is one special case of 0, which MAY mean success, but the choice
     * is up to the implementation.
     */
    uint32_t code;
#ifdef __cplusplus
    bool operator==(const PCB_Status& other) const noexcept { return domain == other.domain && code == other.code; }
    bool operator!=(const PCB_Status& other) const noexcept { return !(*this == other); }
    operator bool() const noexcept { return domain == PCB_STATUS_DOMAIN_SUCCESS; }
#endif //C++
} PCB_Status;

typedef struct PCB_Status64 {
    PCB_Status_Domain domain;
    uint64_t code;
#ifdef __cplusplus
    bool operator==(const PCB_Status64& other) const noexcept { return domain == other.domain && code == other.code; }
    bool operator!=(const PCB_Status64& other) const noexcept { return !(*this == other); }
    operator bool() const noexcept { return domain == PCB_STATUS_DOMAIN_SUCCESS; }
#endif //C++
} PCB_Status64;

typedef struct PCB_StatusPtr {
    PCB_Status_Domain domain;
    uintptr_t code;
#ifdef __cplusplus
    bool operator==(const PCB_StatusPtr& other) const noexcept { return domain == other.domain && code == other.code; }
    bool operator!=(const PCB_StatusPtr& other) const noexcept { return !(*this == other); }
    operator bool() const noexcept { return domain == PCB_STATUS_DOMAIN_SUCCESS; }
#endif //C++
} PCB_StatusPtr;

#ifndef PCB_OK
/**
 * @brief Creates a `PCB_Status` in the success domain with provided code.
 * If no code is provided, its value is set to 0.
 */
#define PCB_OK(...) PCB_STATUS(PCB_STATUS_DOMAIN_SUCCESS, __VA_ARGS__+0u)
#endif //PCB_OK
#ifndef PCB_OK64
#define PCB_OK64(...) PCB_STATUS64(PCB_STATUS_DOMAIN_SUCCESS, __VA_ARGS__+0u)
#endif //PCB_OK64

#ifndef PCB_OKP
#define PCB_OKP(...) PCB_STATUSPTR(PCB_STATUS_DOMAIN_SUCCESS, __VA_ARGS__+0u)
#endif //PCB_OKP

#ifndef PCB_ISOK
/**
 * @brief Checks if `status` is OK, i.e. whether it lies in the success domain.
 */
#define PCB_ISOK(status) ((status).domain == PCB_STATUS_DOMAIN_SUCCESS)
#endif //PCB_ISOK
#ifndef PCB_Q
#ifdef PCB_Typeof
#define PCB_Q(status) do {                              \
    PCB_Typeof(status) PCB_MANGLE(s) = (status);        \
    if(!PCB_ISOK(PCB_MANGLE(s))) return PCB_MANGLE(s);  \
} while(0)
#else
/**
 * @brief Not-the-greatest-but-at-least-its-something emulation of the "?" (try)
 * operator from other languages like Rust.
 * In essence, if `status` isn't OK, propagate it to the caller.
 * `status` is evaluated once - you can pass in a function that returns a `PCB_Status`.
 *
 * It may be a bit too much macro voodoo for you, but, I mean, you can just
 * choose to not use it?
 */
#define PCB_Q(status) do {                              \
    PCB_Status PCB_MANGLE(s) = (status);                \
    if(!PCB_ISOK(PCB_MANGLE(s))) return PCB_MANGLE(s);  \
} while(0)
#endif //PCB_Typeof?
#endif //PCB_Q
#ifndef PCB_QD
/**
 * @brief Similar to `PCB_Q`, but sets `result` and jumps to `label`
 * if not OK instead of returning.
 */
#define PCB_QD(result, status, label) do {  \
    result = (status);                      \
    if(!PCB_ISOK(PCB_MANGLE(s))) goto label;\
} while(0)
#endif //PCB_QD

//Slightly less voodoo aliases.
#ifndef PCB_TRY
#define PCB_TRY(status) PCB_Q(status)
#endif //PCB_TRY
#ifndef PCB_TRY_GOTO
#define PCB_TRY_GOTO(result, status, label) PCB_QD(result, status, label)
#endif //PCB_TRY_GOTO

#ifndef PCB_STATUS
/**
 * @brief Helper macro for less typing.
 */
#define PCB_STATUS(domain, code) (PCB_CLITERAL(PCB_Status){domain, code})
#endif //PCB_STATUS
#ifndef PCB_STATUS64
#define PCB_STATUS64(domain, code) (PCB_CLITERAL(PCB_Status64){domain, code})
#endif //PCB_STATUS64
#ifndef PCB_STATUSPTR
#define PCB_STATUSPTR(domain, code) (PCB_CLITERAL(PCB_StatusPtr){domain, code})
#endif //PCB_STATUSPTR

/**
 * @brief Most commonly encountered error conditions.
 * A large part of this enum is a repetition of POSIX.
 * Unfortunately, POSIX isn't portable, despite P meaning "Portable", because
 * of a certain tech company whose name starts with "M".
 */
PCB_Enum(PCB_Common_Error, uint32_t) {
    /**
     * @brief Defined for compatibility with existing code.
     * Use the success domain for signaling successful operations.
     */
    PCB_CEOK = 0,
    /**
     * @brief Insufficient memory, or memory allocation failed.
     */
    PCB_CENOMEM = 1,
    /**
     * @brief Bad memory address.
     */
    PCB_CEFAULT = 2,
    /**
     * @brief Invalid argument.
     */
    PCB_CEINVAL = 3,
    /**
     * @brief Interface is stubbed, i.e. there is no meaningful implementation.
     */
    PCB_CESTUB = 4,
    PCB_CENOSYS = PCB_CESTUB,
    /**
     * @brief Permission denied.
     */
    PCB_CEACCES = 5,
    /**
     * @brief No such resource.
     */
    PCB_CENORES = 6,
    PCB_CENOENT = PCB_CENORES,
    PCB_CE2BIG = 7,
    /**
     * @brief Requested to create a resource, but it already exists.
     */
    PCB_CEEXIST = 8,
    /**
     * @brief A write was attempted on a read-only resource.
     */
    PCB_CERDONLY = 9,
    /**
     * @brief Value is out of permitted range.
     */
    PCB_CERANGE = 10,
    /**
     * @brief Bad handle.
     */
    PCB_CEBADH = 11,
    PCB_CEBADF = PCB_CEBADH,
};

//Helper macros.
#define PCB_CERR_NOMEM (PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENOMEM))

#if PCB_PLATFORM_WINDOWS
#define PCB_STATUS_NATIVE_SYSTEM_API() PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, GetLastError())
#elif PCB_PLATFORM_POSIX
#define PCB_STATUS_NATIVE_SYSTEM_API() PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)errno)
#else
#define PCB_STATUS_NATIVE_SYSTEM_API() PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB) //stub
#endif

/**
 * @brief Error conditions regarding I/O operations.
 */
PCB_Enum(PCB_IO_Error, uint32_t) {
    /**
     * @brief Low level I/O error which the system API doesn't dare to
     * describe in detail.
     * Corresponds to POSIX's EIO.
     */
    PCB_IOERR_LOWLEVEL = 1,
    PCB_IOERR_BROKEN_PIPE,
    PCB_IOERR_NOT_SEEKABLE,
    PCB_IOERR_NOT_FLUSHABLE,
    /**
     * @brief The I/O operation cannot be performed because another entity
     * has locked a portion of data the caller is interested in.
     */
    PCB_IOERR_LOCKED,
    PCB_IOERR_INVALID_ALIGNMENT,
};

/**
 * @brief Error conditions regarding filesystem operations.
 */
PCB_Enum(PCB_FS_Error, uint32_t) {
    //Operation would exceed the user's disk block/file quota.
    PCB_FSERR_QUOTA = 1,
    //Too many indirections (symlinks, reparse points, etc.) encountered.
    PCB_FSERR_INDIR_LIMIT,
    PCB_FSERR_NO_SPACE,
    PCB_FSERR_ISDIR,  //Specified file is a directory.
    PCB_FSERR_NOTDIR, //Specified file is not a directory.
    PCB_FSERR_ROFS,
};

/**
 * @brief Error conditions regarding network operations.
 * Currently reserved.
 */
typedef uint32_t PCB_Net_Error;

/**
 * @brief Error conditions regarding the state of the process.
 */
PCB_Enum(PCB_Proc_Error, uint32_t) {
    /**
     * Too many open files.
     * Realistically speaking, this won't be returned on Windows.
     * On POSIX, the caller may need to close other files and/or raise
     * the per-process open file limit via setrlimit(2).
     */
    PCB_PROCERR_LIMIT_FILE = 1,
};

/**
 * @brief Error conditions regarding the state of the OS as a whole.
 */
PCB_Enum(PCB_OS_Error, uint32_t) {
    PCB_OSERR_NOSYS = 1,
    PCB_OSERR_LIMIT_FILE,
    /**
     * Note that this might not necessarily mean that the whole system is out of
     * process space. For example, there may be a per-user limit.
     * See Linux's fork(2).
     */
    PCB_OSERR_LIMIT_PROC,
};

/**
 * @brief Different error values returned in conjunction with the
 * `PCB_STATUS_DOMAIN_PCB` domain.
 */
PCB_Enum(PCB_Result, uint32_t) {
    PCB_RESULT_SUCCESS = 0,
    PCB_RESULT_BUFFER_TOO_SMALL = 1,
    /**
     * @brief A time-of-check-time-of-use condition was detected.
     */
    PCB_RESULT_TOCTOU = 2,
    PCB_RESULT_RESOURCE_MAY_HAVE_BEEN_LEAKED = 3,
    /**
     * @brief Number of constants in this enum. SHALL never be returned.
     */
    PCB_RESULT_COUNT,
};

PCB_Enum(PCB_Build_Result, uint32_t) {
    //Provided only for backwards compatibility. Not actually used.
    PCB_BUILD_RESULT_SUCCESS = 0,
    PCB_BUILD_RESULT_COMPILATION_ERROR,
    PCB_BUILD_RESULT_ARCHIVAL_ERROR,
    PCB_BUILD_RESULT_LINKING_ERROR,
    PCB_BUILD_RESULT_NO_SRC,
    PCB_BUILD_RESULT_NO_NAME_1SRC,
    PCB_BUILD_RESULT_NO_BUILD_PATH,
    PCB_BUILD_RESULT_NO_OBJ_TO_ARCHIVE,
    PCB_BUILD_RESULT_NO_OBJ_TO_LINK,
    PCB_BUILD_RESULT_ILLEGAL_USER_STATE,
    PCB_BUILD_RESULT_NO_NAME_NON_COMP,
};

/**
 * @brief Dynamic array of untyped bytes.
 * "RWE" stands for "Read-Write-Expand".
 */
typedef struct {
    void* data;
    size_t length;
    size_t capacity;
} PCB_RWEBuffer;
/**
 * @brief View on untyped bytes.
 * "R" stands for "Read" (in this case specifically "Read-only").
 */
typedef struct {
    const void* data;
    size_t length;
} PCB_RBuffer;
/**
 * @brief Slice on untyped bytes.
 * "RW" stands for "Read-Write".
 */
typedef struct {
    void* data;
    size_t length;
} PCB_RWBuffer;
/**
 * @brief The commonly used pair of `(void*, size_t)` merged into a struct.
 */
typedef PCB_RWBuffer PCB_Buffer;


typedef enum {
    PCB_LOGLEVEL_NONE,  PCB_LOGLEVEL_NONE_NL,  //without the prefix
    PCB_LOGLEVEL_TRACE, PCB_LOGLEVEL_TRACE_NL,
    PCB_LOGLEVEL_DEBUG, PCB_LOGLEVEL_DEBUG_NL,
    PCB_LOGLEVEL_INFO,  PCB_LOGLEVEL_INFO_NL,
    PCB_LOGLEVEL_WARN,  PCB_LOGLEVEL_WARN_NL,
    PCB_LOGLEVEL_ERROR, PCB_LOGLEVEL_ERROR_NL,
    PCB_LOGLEVEL_FATAL, PCB_LOGLEVEL_FATAL_NL
    //With '\n'         Without '\n'
} PCB_LogLevel;

/**
 * @brief "ANSI Escape seQuences Available" (don't Question).
 */
PCB_Enum(PCB_Aeqa, uint8_t) {
    PCB_AEQA_DUNNO = 0,  //yet to be checked
    PCB_AEQA_YES,        //available
    PCB_AEQA_NO,         //unavailable
    PCB_AEQA_MAYBE,      //maybe available, it's up to the user of this enum to decide
    PCB_AEQA_BAD_HANDLE, //the underlying file handle is invalid, most likely closed
    PCB_AEQA_OTHER_ERR   //an error has occured while checking for availability
};

//https://stackoverflow.com/questions/4842424/list-of-ansi-color-escape-sequences
#ifndef PCB_AEQ_RESET
//Remove all current effects.
#define PCB_AEQ_RESET "\033[0m"
#endif //PCB_AEQ_RESET

#ifndef PCB_AEQ_BOLD
//Make text bold.
#define PCB_AEQ_BOLD "\033[1m"
#endif //PCB_AEQ_BOLD

#ifndef PCB_AEQ_FG_RGB
//Set foreground (text) color to an RGB triplet.
#define PCB_AEQ_FG_RGB(r, g, b) "\033[38;2;" PCB__STRINGIFY(r) ";" PCB__STRINGIFY(g) ";" PCB__STRINGIFY(b) "m"
#endif //PCB_AEQ_FG_RGB

#ifndef PCB_AEQ_BG_RGB
//Set background color to an RGB triplet.
#define PCB_AEQ_BG_RGB(r, g, b) "\033[48;2;" PCB__STRINGIFY(r) ";" PCB__STRINGIFY(g) ";" PCB__STRINGIFY(b) "m"
#endif //PCB_AEQ_BG_RGB

#ifndef PCB_AEQ_UNDERLINE
//Make text underlined.
#define PCB_AEQ_UNDERLINE "\033[4m"
#endif //PCB_AEQ_UNDERLINE



typedef struct PCB_Arena PCB_Arena;
typedef struct PCB_Arena_Mark PCB_Arena_Mark;

typedef uint32_t PCB_Arena_Flags;
/**
 * @brief Store additional metadata before each allocation.
 *
 * Normally, when freeing, only the last allocation within a node can be
 * actually deallocated.
 *
 * Suppose A() allocates on the arena and calls B().
 * B() then allocates on the arena and calls C().
 * C() also allocates on the arena, frees what it allocated and returns.
 * B() then frees its allocation and returns.
 * A() then frees its allocation.
 *
 * When this flag is not set, memory allocated in A and B will not be deallocated.
 * This is because the arena only tracks the last allocation.
 *
 * With this flag enabled, memory allocated in A and B will become deallocatable
 * with such allocation pattern, thanks to additional metadata for
 * each allocation.
 *
 * This only works with individual allocations in strict LIFO order.
 * If you can't ensure this, it is recommended to use `mark`/`restore`
 * functionality of `PCB_Arena_Mark` instead.
 *
 * In conjuction with the above, the additional metadata enables
 * realloc, which fail without it.
 *
 * This flag can only be changed when the arena is empty. Otherwise,
 * if cleared, subsequent frees/mark restores will leak memory;
 * if set, frees/mark restores will go OOB and trigger UB.
 */
#define PCB_ARENA_FLAG_ALLOC_META (1 << 0)
/**
 * @brief Log a warning when arena is being destroyed while not being empty.
 *
 * When combined with `PCB_ARENA_FLAG_ALLOC_META`, additional logs are made
 * for each allocation. If the library was compiled and is used with
 * `PCB_ARENA_TRACE_LOC`, these logs include the location in source code
 * for where each allocation was made.
 *
 * You can set a breakpoint on `PCB__Arena_diagnose_ned` to see the callstack
 * for non-empty destruction of arenas configured with this flag.
 */
#define PCB_ARENA_FLAG_WARN_NONEMPTY_ON_DESTROY (1 << 1)

typedef struct {
    size_t size; //of the allocation
    //Additional padding of the last allocation, not including this structure.
    //A MSB of 1 marks allocations that have explicit alignment.
    size_t pad;
#ifdef PCB_ARENA_TRACE_LOC
    const char *file, *func;
    intptr_t line;
#endif //PCB_ARENA_TRACE_LOC
} PCB_Arena_Alloc_Meta;

/**
 * @brief A prefix of `PCB_Arena` for allocator metadata.
 *
 * You MAY cast `PCB_Arena*` to `PCB_Arena_Prefix*` and access the internal
 * structure directly. However:
 *
 * The library reserves the ability to make breaking changes
 * to this structure without them treated as a breaking change.
 */
typedef struct {
    size_t length;
    size_t capacity;
    PCB_Arena* next;
    PCB_Arena_Flags flags;
    uint32_t refcount;
    PCB_Arena_Alloc_Meta last;
} PCB_Arena_Prefix;



typedef enum {
    //Unknown/unsupported file type.
    PCB_FILETYPE_UNKNOWN = 0x1,
    //Regular file.
    PCB_FILETYPE_REG = 0x2,
    //Directory.
    PCB_FILETYPE_DIR = 0x3,
    //Pipe, socket, etc. Further checks are platform-specific unfortunately.
    PCB_FILETYPE_STREAM = 0x4,
    //Character device, for example a console or some USB device.
    PCB_FILETYPE_CHAR = 0x5,
    //Block device, for example a hard drive.
    PCB_FILETYPE_BLK = 0x6,
    //Non-existent filesystem entry.
    PCB_FILETYPE_NONE = 0x10,
    //Symbolic link, may be returned alongside another filetype.
    PCB_FILETYPE_SYMLINK = 0x20,

    //Unknown/unsupported file type that is pointed to via a symlink.
    PCB_FILETYPE_UNKNOWN_SYM = PCB_FILETYPE_UNKNOWN | PCB_FILETYPE_SYMLINK,
    //Regular file that is pointed to via a symlink.
    PCB_FILETYPE_REG_SYM = PCB_FILETYPE_REG | PCB_FILETYPE_SYMLINK,
    //Directory that is pointed to via a symlink.
    PCB_FILETYPE_DIR_SYM = PCB_FILETYPE_DIR | PCB_FILETYPE_SYMLINK,
    //Pipe, socket, etc. that is pointed to via a symlink.
    PCB_FILETYPE_STREAM_SYM = PCB_FILETYPE_STREAM | PCB_FILETYPE_SYMLINK,
    //Character device that is pointed to via a symlink.
    PCB_FILETYPE_CHAR_SYM = PCB_FILETYPE_CHAR | PCB_FILETYPE_SYMLINK,
    //Block device that is pointed to via a symlink.
    PCB_FILETYPE_BLK_SYM = PCB_FILETYPE_BLK | PCB_FILETYPE_SYMLINK,
    //Symlink that points to a non-existent filesystem entry.
    PCB_FILETYPE_NONE_SYM = PCB_FILETYPE_NONE | PCB_FILETYPE_SYMLINK,

    //An error occured while checking the type; to get the error code
    //call `PCB_GetError()`.
    PCB_FILETYPE_ERROR = 0,
    //A convenience value to strip away the symlink bit if one doesn't care.
    PCB_FILETYPE_SYMLINK_IGN = ~PCB_FILETYPE_SYMLINK
} PCB_FileType;

#ifndef PCB_FS_DIR_DELIM
#if PCB_PLATFORM_WINDOWS
#define PCB_FS_DIR_DELIM '\\'
#elif PCB_PLATFORM_POSIX
#define PCB_FS_DIR_DELIM '/'
#else
#define PCB_FS_DIR_DELIM 0x15 //stub
#endif //platforms
#endif //PCB_FS_DIR_DELIM

//NOTE: Zero-initialization of this structure is non-portable.
//ALWAYS use `PCB_File_init`.
typedef struct {
#if PCB_PLATFORM_WINDOWS
    HANDLE handle;
#elif PCB_PLATFORM_POSIX
    int handle;
#else
    int handle; //stub
#endif //platform
} PCB_File;

typedef uint32_t PCB_File_Options;
/**
 * @brief If the file exists, it is opened. Otherwise the call fails.
 *
 * This is the default behavior - there's no need to specify it explicitly,
 * unless for documentation purposes.
 */
#define PCB_FILE_OPTION_OPEN ((PCB_File_Options)0x0)
/**
 * @brief If the file doesn't exist, it is created. Otherwise the call fails.
 */
#define PCB_FILE_OPTION_CREATE ((PCB_File_Options)0x1)
/**
 * @brief If the file doesn't exist, it is created. It is then opened.
 */
#define PCB_FILE_OPTION_CREATE_OPEN ((PCB_File_Options)0x2)
/**
 * @brief If the file exists, it should be truncated. Otherwise the call fails.
 * Invalid for directories.
 */
#define PCB_FILE_OPTION_TRUNCATE ((PCB_File_Options)0x3)
/**
 * @brief If the file exists, it should be truncated. Otherwise it is created.
 * Invalid for directories.
 */
#define PCB_FILE_OPTION_TRUNCATE_OR_CREATE ((PCB_File_Options)0x4)
#define PCB_FILE_OPTION_DISPOSITION_MASK ((PCB_File_Options)0x7)
/**
 * @brief The file should be opened with read access.
 *
 * If used in conjunction with `PCB_FILE_OPTION_DIRECTORY`, the directory
 * can be traversed.
 * Otherwise, only the following operations are permitted:
 * - file metadata can be read;
 * - the file can be used as a reference point in the filesystem;
 * - (POSIX) operations listed in the O_PATH flag documentation in open(2)
 *   can be performed.
 */
#define PCB_FILE_OPTION_READ ((PCB_File_Options)1 << 3)
/**
 * @brief The file should be opened with write access.
 * Invalid for directories.
 */
#define PCB_FILE_OPTION_WRITE ((PCB_File_Options)1 << 4)
/**
 * @brief The file should be opened with execute access.
 * Required to create executable file mappings on Windows.
 * Invalid for directories.
 */
#define PCB_FILE_OPTION_EXECUTE ((PCB_File_Options)1 << 5)
/**
 * @brief Writes to the file should only occur at the end.
 * Invalid for directories.
 *
 * This option is incompatible with `PCB_FILE_OPTION_DIRECT` on Windows.
 */
#define PCB_FILE_OPTION_APPEND ((PCB_File_Options)1 << 6)
/**
 * @brief The file being opened is a directory.
 */
#define PCB_FILE_OPTION_DIRECTORY ((PCB_File_Options)1 << 7)
/**
 * @brief The file handle can be inherited by a child process.
 *
 * On POSIX systems, "child process" in this context means a process created
 * via a combination of fork(2) and exec(2), NOT a lone fork(2).
 * If you fork(2) without exec(2), the file descriptor will persist in
 * the child process and you'll need to close it manually.
 */
#define PCB_FILE_OPTION_INHERIT ((PCB_File_Options)1 << 8)
/**
 * @brief Writes to the file via the handle shall not return until data
 * and a platform-specific set of metadata (see below) has been transferred to
 * the underlying storage device.
 *
 * There is a lot of platform-specific nuance involved with written metadata.
 * Brace yourself.
 * POSIX defines 2 (3 if we include file reads, not relevant here)
 * "synchronized I/O integrity" semantics for data & the entire file separately.
 * The former (O_DSYNC) guarantees that data and metadata required for
 * a subsequent read operation is transferred, while the latter (O_SYNC) forces
 * the transfer of data and all metadata associated with the file.
 *
 * WinAPI, on the other hand, defines a "write through" semantic: writes via
 * the handle are immediately flushed to disk, including any metadata changed
 * that result from the write operation.
 * This doesn't, however, mean that the changed metadata will be immediately visible
 * to the rest of the system; see <2>.
 *
 * As a consequence, the Windows semantic is somewhat stronger than O_DSYNC, but
 * weaker than O_SYNC.
 * Portable applications should treat this flag as if it had the weaker semantic
 * of O_DSYNC on Windows and explicitly flush the file to ensure that all metadata
 * is transferred; see `PCB_File_flush`.
 *
 * @sa
 * <1> POSIX's descriptions of O_DSYNC & O_SYNC flags for the open syscall
 * <2> https://stackoverflow.com/questions/317801/win32-write-to-file-without-buffering
 * <3> https://learn.microsoft.com/en-us/windows/win32/fileio/file-caching
 * <4> https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-createfilea
 */
#define PCB_FILE_OPTION_PERSISTENT ((PCB_File_Options)1 << 9)
/**
 * @brief I/O via the handle SHOULD skip kernel caching layers and be done
 * directly from user-provided buffers.
 *
 * Note that this option is advisory on some platforms and doesn't affect
 * correctness, while on others it requires changing how the API is used.
 *
 * The filesystem may or may not impose alignment restrictions on values of
 * `offset` and `bufsize` for reads & writes, as well as values of `offset` for seeks.
 * Portable applications SHOULD assume alignment is always required when using this option.
 * The required integral of alignment can be queried using `PCB_File_query_alignment`.
 *
 * This option implies `PCB_FILE_OPTION_PERSISTENT` on Windows.
 *
 * This option is not available on all systems and may apply additional
 * restrictions. Moreover, some functions require that this option is set.
 *
 * The rest of this description assumes systems where this option is non-advisory.
 *
 * Mixing direct and buffered I/O on the same file SHOULD be avoided for data
 * consistency. In the presence of arbitrary uncooperating processes having
 * access to the file, direct I/O on the file MUST be avoided in security-minded
 * applications. This is impossible to enforce without restricting access to
 * the file. Where feasible, applications using direct I/O SHOULD run as
 * separate users and only allow 1 instance of themselves running at any time.
 *
 * Changing the file size can race with direct writes and SHOULD be synchronized
 * within the application.
 *
 * On Linux, direct I/O MUST never be run concurrently with fork(2) (this
 * includes `PCB_ShellCommand_run*` functions) if the memory buffer is a private
 * mapping; see O_DIRECT NOTES section in the Linux's open(2) manpage.
 * That being said, it's better to avoid using mmap(2) with direct I/O altogether.
 *
 * Direct I/O in older Linux kernels was particularly bad.
 * See the entire "O_DIRECT question" thread in the LKML.
 */
#define PCB_FILE_OPTION_DIRECT ((PCB_File_Options)1 << 10)
/**
 * @brief The file will be accessed in some application-defined manner.
 * No hints are given to the kernel.
 * This option is primarily provided for documentation purposes and has
 * otherwise no effect.
 */
#define PCB_FILE_OPTION_ACCESS_HINT_DEFAULT ((PCB_File_Options)0x0000)
/**
 * @brief The file will be accessed sequentially (i.e. towards higher offsets).
 */
#define PCB_FILE_OPTION_ACCESS_HINT_SEQUENTIAL ((PCB_File_Options)0x0800)
/**
 * @brief The file will be accessed randomly (i.e. not in an easily predictable way).
 */
#define PCB_FILE_OPTION_ACCESS_HINT_RANDOM ((PCB_File_Options)0x1000)
#define PCB_FILE_OPTION_ACCESS_HINT_MASK ((PCB_File_Options)0x1800)

typedef enum {
    /**
     * @brief Absolute offset: current_offset = specified_offset.
     */
    PCB_FILE_SEEK_MODE_ABS,
    /**
     * @brief Relative offset: current_offset = current_offset + specified_offset.
     */
    PCB_FILE_SEEK_MODE_REL,
    /**
     * @brief End-relative offset: current_offset = EOF_position + specified_offset.
     */
    PCB_FILE_SEEK_MODE_REL_END,
} PCB_File_Seek_Mode;

typedef enum {
    /**
     * @brief Flush data and all metadata (default).
     */
    PCB_FILE_FLUSH_MODE_ALL,
    /**
     * @brief Flush data and minimal amount of metadata required for subsequent
     * data retrieval.
     */
    PCB_FILE_FLUSH_MODE_DATA_ONLY,
    /**
     * @brief Flush data and all metadata without flushing the underlying
     * storage device's cache.
     * Not available under POSIX: `PCB_FILE_FLUSH_MODE_ALL` is used instead.
     */
    PCB_FILE_FLUSH_MODE_ALL_NOSYNC,
    /**
     * @brief Flush data without flushing the underlying storage device's cache.
     * Not available under POSIX: `PCB_FILE_FLUSH_MODE_DATA_ONLY` is used instead.
     * Due to unexplained quirkiness of the NT API, no metadata is flushed.
     */
    PCB_FILE_FLUSH_MODE_DATA_ONLY_NOSYNC,
} PCB_File_Flush_Mode;

typedef struct { PCB_File in, out, err; } PCB_Stdio_Handles;
/**
 * @brief Initializer for `PCB_Stdio_Handles`.
 * MUST be used instead of standard zero-initialization, otherwise
 * the behavior is incorrect.
 */
#define PCB_Stdio_Handles_init() \
    PCB_CLITERAL(PCB_Stdio_Handles){PCB_File_init(), PCB_File_init(), PCB_File_init()}

typedef struct {
    PCB_File read_end, write_end;
} PCB_Pipe;
/**
 * @brief Initializer for `PCB_Pipe`.
 * MUST be used instead of standard zero-initialization, otherwise
 * the behavior is incorrect.
 */
#define PCB_Pipe_init() PCB_CLITERAL(PCB_Pipe){PCB_File_init(), PCB_File_init()}

typedef struct {
    PCB_FileType type;
    uint64_t size;
    struct {
        //When file contents were last accessed.
        uint64_t access;
        //When file contents were last modified.
        uint64_t modification;
#if PCB_PLATFORM_WINDOWS
        //When file was created.
        uint64_t creation;
#elif PCB_PLATFORM_POSIX
        //When file's inode was modified (see inode(7)).
        uint64_t status_change;
#endif //unavoidable; Windows has different semantics
    } timestamps;
#if PCB_PLATFORM_WINDOWS
    DWORD attributes; //See "File Attribute Constants" in WinAPI docs.
    DWORD links;
#elif PCB_PLATFORM_POSIX
    //These fields are copied from stat(3type).
    dev_t dev;
    ino_t ino;
    nlink_t hardlinks;
    uid_t uid;
    gid_t gid;
    dev_t rdev;
    blksize_t blksize;
    blkcnt_t blocks;
#endif //platform-specific fields
} PCB_File_Info;

/**
 * @brief Initializer for `PCB_File`.
 * MUST be used instead of standard zero-initialization, otherwise
 * the behavior is incorrect.
 */
#ifndef PCB_File_init
#if PCB_PLATFORM_WINDOWS
#define PCB_File_init() PCB_CLITERAL(PCB_File){ INVALID_HANDLE_VALUE }
#elif PCB_PLATFORM_POSIX
#define PCB_File_init() PCB_CLITERAL(PCB_File){ -1 }
#else
#define PCB_File_init() PCB_ZEROED_T(PCB_File)
#endif //platforms
#endif //PCB_File_init

#ifndef PCB_File_isValid
#if PCB_PLATFORM_WINDOWS
#define PCB_File_isValid(f) ((f).handle != INVALID_HANDLE_VALUE)
#elif PCB_PLATFORM_POSIX
#define PCB_File_isValid(f) ((f).handle >= 0)
#else
#define PCB_File_isValid(f) false //stub
#endif //platforms
#endif //PCB_File_isValid



/**
 * @brief A dynamic array of characters - a string.
 * Has a concrete implementation unlike other dynamic arrays.
 * `PCB_String_*` functions ensure it ends with trailing null byte for
 * compatibility with null-terminated strings.
 * The trailing null byte is not included in its length.
 * Inserting null bytes in the middle is currently disallowed.
 * This behavior may change in future releases.
 */
typedef struct {
    char* data;
    size_t length; //in bytes, ignores variable length encoding of UTF-8
    size_t capacity;
} PCB_String;

/**
 * @brief A non-owning view at a portion of some string.
 * May or may not end with a null byte, keep that in mind when passing
 * `data` to a function expecting a null-terminated string.
 */
typedef struct {
    const char* data;
    size_t length;
} PCB_StringView;

typedef struct {
    char* data;
    size_t length;
} PCB_StringSlice;

typedef struct {
    PCB_String* data;
    size_t length;
    size_t capacity;
} PCB_Strings;

typedef struct {
    PCB_StringView* data;
    size_t length;
    size_t capacity;
} PCB_StringViews;

typedef struct {
    const char** data;
    size_t length;
    size_t capacity;
} PCB_CStrings;

typedef struct {
    const char* const* data;
    size_t length;
} PCB_CStringsView;

typedef struct {
    const char* key;
    const char* value;
} PCB_CStringPair;

typedef struct {
    PCB_CStringPair* data;
    size_t length;
    size_t capacity;
} PCB_CStringPairs;

typedef struct {
    const PCB_CStringPair* data;
    size_t length;
} PCB_CStringPairsView;

#ifndef PCB_SV_Fmt
#define PCB_SV_Fmt "%.*s"
#endif //PCB_SV_Fmt
#ifndef PCB_SV_Arg
#define PCB_SV_Arg(sv) (int)(sv).length, (sv).data
#endif //PCB_SV_Arg

//Create a `S`tructure out of the string `lit`eral.
#ifndef PCB_SV_LITS
#define PCB_SV_LITS(lit) {lit, (sizeof(lit)/sizeof(lit[0])) - 1}
#endif //PCB_SV_LITS

#ifndef PCB_SV_LIT
//The name is a bit misleading because you can pass an array as `lit`, not necessarily
//a literal.
#define PCB_SV_LIT(lit) PCB_CLITERAL(PCB_StringView)PCB_SV_LITS(lit)
#endif //PCB_SV_LIT

/**
 * Definitions of character types that work in C99+ and C++11+.
 * As you can see, it is rather convoluted.
 *
 * This is because C++11+ defines `char(16|32)_t` as distinct types to their
 * integer counterparts, but not `char8_t`...not until C++20...if it even
 * defines them, which we need to check with a FTM.
 *
 * In C, however, all 3 are `typedef`'d to integer types...if uchar.h is
 * available (which it's not for some platforms).
 *
 * These provide a uniform interface in all versions of both C and C++ and
 * allow passing appropiate string literals (for example u"foo") without casts.
 */
#if defined(__cplusplus)
#if defined(__cpp_char8_t) && __cpp_char8_t+0 >= 201811L
typedef char8_t PCB_char8;
#else
typedef char PCB_char8;
#endif //__cpp_char8_t FTM
#elif defined(__STDC_VERSION__)
//TODO: MinGW doesn't provide char8_t in C23. Is this a bug?
#if __STDC_VERSION__+0 >= 202311L && defined(PCB_HAS_UCHAR_H)
typedef char8_t PCB_char8;
#else
typedef char PCB_char8;
#endif //C23 && <uchar.h>
#else
typedef char PCB_char8;
#endif //language

#if defined(__cplusplus)
#if defined(__cpp_unicode_characters) && __cpp_unicode_characters+0 >= 200704L
typedef char16_t PCB_char16;
#else
typedef uint_least16_t PCB_char16;
#endif //__cpp_unicode_characters FTM
#elif defined(__STDC_VERSION__)
#if __STDC_VERSION__+0 >= 201112L && defined(PCB_HAS_UCHAR_H)
typedef char16_t PCB_char16;
#else
typedef uint_least16_t PCB_char16;
#endif //C11?
#else
typedef unsigned short PCB_char16;
#endif //language

#if defined(__cplusplus)
#if defined(__cpp_unicode_characters) && __cpp_unicode_characters+0 >= 200704L
typedef char32_t PCB_char32;
#else
typedef uint_least32_t PCB_char32;
#endif //__cpp_unicode_characters FTM
#elif defined(__STDC_VERSION__)
#if __STDC_VERSION__+0 >= 201112L && defined(PCB_HAS_UCHAR_H)
typedef char32_t PCB_char32;
#else
typedef uint_least32_t PCB_char32;
#endif //C11?
#else
typedef unsigned int PCB_char32;
#endif //language

typedef struct { wchar_t*    data; size_t length; size_t capacity; } PCB_WString;
typedef struct { PCB_char8*  data; size_t length; size_t capacity; } PCB_U8String;
typedef struct { PCB_char16* data; size_t length; size_t capacity; } PCB_U16String;
typedef struct { PCB_char32* data; size_t length; size_t capacity; } PCB_U32String;

typedef struct { const wchar_t*    data; size_t length; } PCB_WStringView;
typedef struct { const PCB_char8*  data; size_t length; } PCB_U8StringView;
typedef struct { const PCB_char16* data; size_t length; } PCB_U16StringView;
typedef struct { const PCB_char32* data; size_t length; } PCB_U32StringView;

typedef struct { wchar_t*    data; size_t length; } PCB_WStringSlice;
typedef struct { PCB_char8*  data; size_t length; } PCB_U8StringSlice;
typedef struct { PCB_char16* data; size_t length; } PCB_U16StringSlice;
typedef struct { PCB_char32* data; size_t length; } PCB_U32StringSlice;

typedef struct { PCB_WString*   data; size_t length; size_t capacity; } PCB_WStrings;
typedef struct { PCB_U8String*  data; size_t length; size_t capacity; } PCB_U8Strings;
typedef struct { PCB_U16String* data; size_t length; size_t capacity; } PCB_U16Strings;
typedef struct { PCB_U32String* data; size_t length; size_t capacity; } PCB_U32Strings;

typedef struct { PCB_WStringView*   data; size_t length; size_t capacity; } PCB_WStringViews;
typedef struct { PCB_U8StringView*  data; size_t length; size_t capacity; } PCB_U8StringViews;
typedef struct { PCB_U16StringView* data; size_t length; size_t capacity; } PCB_U16StringViews;
typedef struct { PCB_U32StringView* data; size_t length; size_t capacity; } PCB_U32StringViews;

typedef struct { const wchar_t**    data; size_t length; size_t capacity; } PCB_WCStrings;
typedef struct { const PCB_char8**  data; size_t length; size_t capacity; } PCB_U8CStrings;
typedef struct { const PCB_char16** data; size_t length; size_t capacity; } PCB_U16CStrings;
typedef struct { const PCB_char32** data; size_t length; size_t capacity; } PCB_U32CStrings;

typedef struct { const wchar_t*    const* data; size_t length; } PCB_WCStringsView;
typedef struct { const PCB_char8*  const* data; size_t length; } PCB_U8CStringsView;
typedef struct { const PCB_char16* const* data; size_t length; } PCB_U16CStringsView;
typedef struct { const PCB_char32* const* data; size_t length; } PCB_U32CStringsView;

#ifndef PCB_WSV_LIT
#define PCB_WSV_LIT(lit) PCB_CLITERAL(PCB_WStringView)PCB_SV_LITS(lit)
#endif //PCB_WSV_LIT
#ifndef PCB_U8SV_LIT
#define PCB_U8SV_LIT(lit) PCB_CLITERAL(PCB_U8StringView)PCB_SV_LITS(lit)
#endif //PCB_U8SV_LIT
#ifndef PCB_U16SV_LIT
#define PCB_U16SV_LIT(lit) PCB_CLITERAL(PCB_U16StringView)PCB_SV_LITS(lit)
#endif //PCB_U16SV_LIT
#ifndef PCB_U32SV_LIT
#define PCB_U32SV_LIT(lit) PCB_CLITERAL(PCB_U32StringView)PCB_SV_LITS(lit)
#endif //PCB_U32SV_LIT


/**
 * Unicode codepoint.
 * `code` stores the actual scalar value, while `length` is the number of code
 * units to skip to get the next scalar value (using terminology from
 * Unicode ch03§3.9 Unicode Encoding Forms), depending on the encoding used.
 * For example, when decoding the UTF-8 string "ඞ" at byte 0, the structure
 * contains `code = 0xD9E, length = 3`.
 * Functions that return this structure define meaning of its fields on error.
 */
typedef struct {
    int32_t code;
    uint32_t length;
} PCB_Codepoint;


#if PCB_PLATFORM_WINDOWS
typedef wchar_t PCB_FS_char;
typedef PCB_WString PCB_FS_String;
typedef PCB_WStringView PCB_FS_StringView;
typedef PCB_WStringSlice PCB_FS_StringSlice;
typedef PCB_WStrings PCB_FS_Strings;
typedef PCB_WCStrings PCB_FS_CStrings;
typedef PCB_WCStringsView PCB_FS_CStringsView;

#define PCB__FS_LIT(lit) L"" L##lit L""
#define PCB_FS_LIT(lit) PCB__FS_LIT(lit)
#define PCB_FS_SV_LIT(lit) PCB_WSV_LIT(lit)
#define PCB_PRIFS "ls"
#define PCB_PRISVFS ".*ls"
#define PCB_FS_Fmt "%ls"
#define PCB_FS_SV_Fmt "%.*ls"
#define PCB_FS_strlen PCB_wcslen
#define PCB_FS_strcmp PCB_wcscmp
#define PCB_FS_String_destroy PCB_WString_destroy
#define PCB_FS_String_reserve PCB_WString_reserve
#define PCB_FS_String_reserve_to PCB_WString_reserve_to
#define PCB_FS_String_resize PCB_WString_resize
#define PCB_FS_String_append PCB_WString_append
#define PCB_FS_String_append_sv PCB_WString_append_sv
#define PCB_FS_String_append_cstr PCB_WString_append_cstr
#define PCB_FS_String_append_chars PCB_WString_append_chars
#define PCB_FS_String_append_codepoint PCB_WString_append_codepoint
#define PCB_FS_String_insert PCB_WString_insert
#define PCB_FS_String_insert_sv PCB_WString_insert_sv
#define PCB_FS_String_insert_cstr PCB_WString_insert_cstr
#define PCB_FS_String_insert_chars PCB_WString_insert_chars
#define PCB_FS_String_insert_codepoint PCB_WString_insert_codepoint
#define PCB_FS_String_replace_range PCB_WString_replace_range
#define PCB_FS_String_replace_range_chars PCB_WString_replace_range_chars
#define PCB_FS_String_remove_range PCB_WString_remove_range
#define PCB_FS_String_setSuffix_char PCB_WString_setSuffix_char
#define PCB_FS_String_truncate_until_char PCB_WString_truncate_until_char
#define PCB_FS_String_clone PCB_WString_clone
#define PCB_FS_String_startsWith PCB_WString_startsWith
#define PCB_FS_String_startsWith_cstr PCB_WString_startsWith_cstr
#define PCB_FS_String_startsWith_sv PCB_WString_startsWith_sv
#define PCB_FS_String_endsWith PCB_WString_endsWith
#define PCB_FS_String_endsWith_cstr PCB_WString_endsWith_cstr
#define PCB_FS_String_endsWith_sv PCB_WString_endsWith_sv
#define PCB_FS_String_pop PCB_WString_pop
#define PCB_FS_String_pop_many PCB_WString_pop_many

#define PCB_FS_StringView_from_cstr PCB_WStringView_from_cstr
#define PCB_FS_StringView_from_parts PCB_WStringView_from_parts
#define PCB_FS_StringView_findCharFrom_n PCB_WStringView_findCharFrom_n
#define PCB_FS_StringView_startsWith PCB_WStringView_startsWith
#define PCB_FS_StringView_startsWith_cstr PCB_WStringView_startsWith_cstr
#define PCB_FS_StringView_endsWith PCB_WStringView_endsWith
#define PCB_FS_StringView_endsWith_cstr PCB_WStringView_endsWith_cstr
#else
typedef char PCB_FS_char;
typedef PCB_String PCB_FS_String;
typedef PCB_StringView PCB_FS_StringView;
typedef PCB_StringSlice PCB_FS_StringSlice;
typedef PCB_Strings PCB_FS_Strings;
typedef PCB_CStrings PCB_FS_CStrings;
typedef PCB_CStringsView PCB_FS_CStringsView;

#define PCB__FS_LIT(lit) "" lit ""
#define PCB_FS_LIT(lit) PCB__FS_LIT(lit)
#define PCB_FS_SV_LIT(lit) PCB_SV_LIT(lit)
#define PCB_PRIFS "s"
#define PCB_PRISVFS ".*s"
#define PCB_FS_Fmt "%s"
#define PCB_FS_SV_Fmt "%.*s"
#define PCB_FS_strlen PCB_strlen
#define PCB_FS_strcmp PCB_strcmp
#define PCB_FS_String_destroy PCB_String_destroy
#define PCB_FS_String_reserve PCB_String_reserve
#define PCB_FS_String_reserve_to PCB_String_reserve_to
#define PCB_FS_String_resize PCB_String_resize
#define PCB_FS_String_append PCB_String_append
#define PCB_FS_String_append_sv PCB_String_append_sv
#define PCB_FS_String_append_cstr PCB_String_append_cstr
#define PCB_FS_String_append_chars PCB_String_append_chars
#define PCB_FS_String_append_codepoint PCB_String_append_codepoint
#define PCB_FS_String_insert PCB_String_insert
#define PCB_FS_String_insert_sv PCB_String_insert_sv
#define PCB_FS_String_insert_cstr PCB_String_insert_cstr
#define PCB_FS_String_insert_chars PCB_String_insert_chars
#define PCB_FS_String_insert_codepoint PCB_String_insert_codepoint
#define PCB_FS_String_replace_range PCB_String_replace_range
#define PCB_FS_String_replace_range_chars PCB_String_replace_range_chars
#define PCB_FS_String_remove_range PCB_String_remove_range
#define PCB_FS_String_setSuffix_char PCB_String_setSuffix_char
#define PCB_FS_String_truncate_until_char PCB_String_truncate_until_char
#define PCB_FS_String_clone PCB_String_clone
#define PCB_FS_String_startsWith PCB_String_startsWith
#define PCB_FS_String_startsWith_cstr PCB_String_startsWith_cstr
#define PCB_FS_String_startsWith_sv PCB_String_startsWith_sv
#define PCB_FS_String_endsWith PCB_String_endsWith
#define PCB_FS_String_endsWith_cstr PCB_String_endsWith_cstr
#define PCB_FS_String_endsWith_sv PCB_String_endsWith_sv
#define PCB_FS_String_pop PCB_String_pop
#define PCB_FS_String_pop_many PCB_String_pop_many

#define PCB_FS_StringView_from_cstr PCB_StringView_from_cstr
#define PCB_FS_StringView_from_parts PCB_StringView_from_parts
#define PCB_FS_StringView_findCharFrom_n PCB_StringView_findCharFrom_n
#define PCB_FS_StringView_startsWith PCB_StringView_startsWith
#define PCB_FS_StringView_startsWith_cstr PCB_StringView_startsWith_cstr
#define PCB_FS_StringView_endsWith PCB_StringView_endsWith
#define PCB_FS_StringView_endsWith_cstr PCB_StringView_endsWith_cstr
#endif //Microsoft made a brilliant decision to bet everything on UCS-2.
       //Then came codepoints outside of BMP...
       //@sa https://www.moria.us/articles/wchar-is-a-historical-accident/

typedef struct {
    PCB_FS_CStrings argv;
    /**
     * Environment for the child process.
     *
     * If the list is empty, the parent's environment is used.
     *
     * If the last entry is NULL, the environment of the child process is
     * fully replaced with variables from this array.
     * This is the only thread and async-signal safe method of spawning a child
     * process under a POSIX system.
     *
     * If the last entry is not NULL, the environment of the child
     * process is a delta between the parent's environment and these variables.
     *
     * Each variable is processed in order, according to the following rules:
     * - If in the form "name=value", the value of the environment variable
     *   `name` is replaced with `value`. If `name` doesn't exist, it is added
     *   to the child's environment.
     * - If in the form "name" (without '='), the environment variable
     *   "name" is removed from the child's environment. If `name` doesn't
     *   exist, it is ignored.
     * - If NULL, processing stops. Note that if there is any non-NULL
     *   variable after this one, it will be skipped.
     */
    PCB_FS_CStringsView env;
    /**
     * Initial working directory for the child process.
     */
    const PCB_FS_char *cwd;
    /**
     * Handles that will replace stdin, stdout and stderr in the child process.
     * If a given handle is invalid, the parent's value is used.
     */
    const PCB_Stdio_Handles *redirects;
    /**
     * Path to the executable program.
     * If NULL, `argv.data[0]` is used as the path instead.
     */
    const PCB_FS_char *program_path;
    void* _reserved[6];
    /**
     * Arena in which arguments converted from char into PCB_FS_char types
     * are stored, if that's necessary (it is not outside of Windows).
     * On first use, if NULL, a new arena is created with default size;
     *               otherwise its reference count is incremented.
     */
    PCB_Arena* arena;
    //Snapshot of `arena`'s state on first use. Will be restored on destroy.
    //Do not set it yourself.
    PCB_Arena_Mark* _mark;
} PCB_ShellCommand;

//NOTE: Zero-initialization of this structure is non-portable.
//ALWAYS use `PCB_Process_init`.
typedef struct {
#if PCB_PLATFORM_WINDOWS
    HANDLE handle;
#elif PCB_PLATFORM_POSIX
    pid_t handle;
    int status; //required due to wait(2) semantics
#if PCB_PLATFORM_LINUX
    int pidfd;
#endif //Linux >=5.3 allows opening a file descriptor for processes
       //we can use this to efficiently wait for many processes with poll(2)
#else
    int handle; //stub
#endif //platform-dependent handles to processes
} PCB_Process;

#ifndef PCB_PROCESS_INVALID_HANDLE
#if PCB_PLATFORM_WINDOWS
#define PCB_PROCESS_INVALID_HANDLE INVALID_HANDLE_VALUE
#elif PCB_PLATFORM_POSIX
/*
 * 0 is the kernel (or part of it), i.e. no userspace process can be 0.
 * Any negative PID is also invalid as defined by POSIX.
 * See https://pubs.opengroup.org/onlinepubs/9699919799/.
 */
#define PCB_PROCESS_INVALID_HANDLE -1
#else
#define PCB_PROCESS_INVALID_HANDLE 0 //stub
#endif //platform
#endif //PCB_PROCESS_INVALID_HANDLE

typedef struct {
    PCB_Process* data;
    size_t length;
    size_t capacity;
    /**
     * If the implementation has to fallback to polling (
     *   Windows: `length > MAXIMUM_WAIT_OBJECTS`;
     *   Linux: <5.3 (no pidfd support);
     *   or because a better method isn't yet implemented
     * ), wait functions will sleep for this many microseconds
     * between consecutive polls, or a default amount if 0.
     */
    size_t poll_us;
} PCB_Processes;



#if PCB_PLATFORM_WINDOWS
typedef HANDLE PCB_FS_Iterator_NativeHandle;
#elif PCB_PLATFORM_POSIX
//Using file descriptors explicitly is preferred because new directory
//streams can be opened using openat(2)+fdopendir(3) instead of opendir(3).
//The former eliminates unnecessary path parsing and avoid races.
//You can use `fd` with other `*at(2)` syscalls if you want to.
typedef struct {
    int fd;
    DIR* stream;
} PCB_FS_Iterator_NativeHandle;
#else
typedef int PCB_FS_Iterator_NativeHandle; //stub
#endif //platforms

//NOTE: This structure is variable length.
//Use `offsetof(T, name)` instead of `sizeof(T)` for size calculations.
typedef struct {
    PCB_File_Info info;
    uint32_t namelength;
    PCB_FS_char name[1];
} PCB_FS_Iterator_Entry;

typedef struct PCB_FS_Iterator_Entry_List PCB_FS_Iterator_Entry_List;
struct PCB_FS_Iterator_Entry_List {
    PCB_FS_Iterator_Entry_List* next;
    PCB_FS_Iterator_Entry ent;
};

typedef struct {
    //NOTE: `**` because `PCB_FS_Iterator_Entry` is variable length and is
    //already organized as a linked list.
    PCB_FS_Iterator_Entry** data;
    size_t length, capacity;
} PCB_FS_Iterator_Entry_Array;

typedef struct {
    PCB_FS_Iterator_NativeHandle handle;
    //State prior to pushing this frame.
    //Not for use by user code.
    struct {
        size_t filepath_length;
        PCB_Arena_Mark* arena_state;
    } previous;
    //The following fields are unused if the iterator is in "stream" mode.
    //This does waste ~40 bytes, but is that significant enough to worry about?
    //Probably not. It could be optimized, but it'd make the structure even more
    //complex than it already is.

    //If the iterator is configured for preloading directory data, each loaded
    //entry is allocated in the iterator's arena. Because we also need to
    //store the filename, it makes the underlying structure variable length.
    //We could use the size of each entry + arena's padding as a linked list,
    //but it relies on arenas' implementation detail, so instead it's organized
    //into an explicit linked list.
    //Not for use by user code.
    //NOTE: When buffer is not allocated, the `length` field is used as list's
    //length cache to avoid traversing it unnecessarily.
    //Treat as implementation detail.
    PCB_FS_Iterator_Entry_List* entry_list;
    //Used only with sorting of preloaded directory data.
    //Not for use by user code.
    PCB_FS_Iterator_Entry_Array entry_array;
    //Currently visited entry.
    //If `entry_array.length > 0`, `array_idx` is used.
    //Otherwise `list_head` is used.
    //Not for use by user code.
    union {
        PCB_FS_Iterator_Entry_List* list_head;
        size_t array_idx;
    } current;
} PCB_FS_Iterator_Frame;

typedef struct {
    PCB_FS_Iterator_Frame* data;
    size_t length, capacity;
} PCB_FS_Iterator_Frame_Stack;

typedef uint32_t PCB_FS_Iterator_Flags;
/**
 * @brief Load the entire directory data on entering.
 * This then allows traversal in user-desired order instead of
 * the unspecified system one.
 *
 * If this flag is not set, the iterator is in "stream" mode, i.e.
 * there is only 1 entry available at a time.
 */
#define PCB_FS_ITERATOR_FLAG_PRELOAD (1 << 0)
/**
 * @brief Use post-order traversal.
 *
 * Consider the following directory structure:
 * a/
 * │ b/
 * ├─┤ c.txt
 * │ d.md
 * e.f90
 * Assuming entries in each directory are processed in the above order,
 * a pre-order traversal would return [a, a/b, a/b/c.txt, a/d.md, e.f90].
 * A post-order traversal would return [a/b/c.txt, a/b, a/d.md, a, e.f90]
 * instead.
 *
 * Currently not implemented.
 */
#define PCB_FS_ITERATOR_FLAG_POSTORDER (1 << 1)
/**
 * @brief Don't ignore "." and ".." entries.
 * Even with this flag set, these directories are never entered.
 */
#define PCB_FS_ITERATOR_FLAG_DONT_IGNORE_CUR_PAR (1 << 2)
/**
 * @brief By default, the `PCB_File_Info` structure is only partially filled
 * since filling it whole may require additional syscalls.
 * Usually, only the file type and name are needed, so pulling additional
 * file information when not needed is just wasted CPU time.
 * This flag enables those additional syscalls.
 *
 * On POSIX systems, file timestamps and fields copied from stat(2) are only
 * available with this flag.
 */
#define PCB_FS_ITERATOR_FLAG_FULL_FILE_INFO (1 << 3)
/**
 * @brief Don't keep track of the current filepath.
 * The `current_filepath` field's buffer is not allocated.
 *
 * This flag is only available on systems where directory streams can be
 * opened relative to an existing file handle.
 * If the system doesn't support it (or the implementation doesn't use
 * such mechanism), initializing the iterator with this flag fails.
 */
#define PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH (1 << 4)
/**
 * @brief Follow symbolic links.
 *
 * NOTE: The iterator itself doesn't check for loops.
 * Make sure to make the traversal depth bounded or keep track of symlinks
 * manually to avoid infinite recursion.
 */
#define PCB_FS_ITERATOR_FLAG_FOLLOW_SYMLINKS (1 << 5)

/**
 * @brief Comparator function used when sorting preloaded entries.
 * Internally passed to qsort.
 *
 * Accepts `const PCB_FS_Iterator_Entry *const *` as `a` and `b` argument.
 * Note the double pointer!
 * `a` and `b` are never NULL.
 */
typedef int (*PCB_FS_Iterator_Entry_Comparator_pfn)(const void* a, const void* b);
typedef struct PCB_FS_Iterator_Internal PCB_FS_Iterator_Internal;

typedef struct {
    //This field should be treated as read-only by user code.
    PCB_FS_String current_filepath;
    //Stores the relevant directory entry data after each call to
    //`PCB_FS_Iterator_next()`.
    PCB_FS_Iterator_Entry *ent;
    //The recursive traversal state metadata is stored here.
    //This field should be treated as read-only by user code.
    PCB_FS_Iterator_Frame_Stack stack;
    //Flags set during initialization.
    //This field should be treated as read-only by user code.
    PCB_FS_Iterator_Flags flags;
    //Configured maximum traversal depth.
    //This field should be treated as read-only by user code.
    size_t maxdepth;
    //Arena, which holds `stack` frames (if `maxdepth != 0`) and any
    //preallocated internal structures.
    //You can set it to your own arena prior to calling `PCB_FS_Iterator_init`,
    //otherwise a new one will be allocated.
    PCB_Arena* arena;
    //Holds the initial state of `arena`.
    //Do not set it yourself - it will get overridden.
    PCB_Arena_Mark* mark;
    //Comparator function used when sorting entries of a particular directory.
    //Only applicable when not in stream mode.
    //In stream mode, entries are returned in whatever the OS decides to.
    //You *technically can* change it during traversal, but it's not recommended.
    //May be NULL if no sorting is needed.
    PCB_FS_Iterator_Entry_Comparator_pfn comp;
    PCB_FS_Iterator_Internal* _priv;
} PCB_FS_Iterator;



PCB_Enum(PCB_ArgvSyntax, uint8_t) {
    /*
     * Unknown argv syntax, causes `PCB_BuildContext`'s options
     * to be passed without processing.
     */
    PCB_ARGVSYNTAX_UNKNOWN,
    //POSIX argv syntax ("-...(=...)", for example "-DLEVEL=2").
    PCB_ARGVSYNTAX_POSIX,
    //Microsoft argv syntax ("/...(:...)", for example "/DLEVEL:2").
    PCB_ARGVSYNTAX_MS,
    PCB_ARGVSYNTAX_COUNT
};

/*
 * Enum for architecture identification at *runtime* (hence the _RT suffix)
 * rather than compile time (without the _RT suffix).
 */
PCB_Enum(PCB_Arch_RT, uint16_t) {
    PCB_ARCH_RT_UNKNOWN,
    PCB_ARCH_RT_x86_64,
    PCB_ARCH_RT_x64 = PCB_ARCH_RT_x86_64,
    PCB_ARCH_RT_i386,
    PCB_ARCH_RT_x86 = PCB_ARCH_RT_i386,
    PCB_ARCH_RT_i686 = PCB_ARCH_RT_i386,
    PCB_ARCH_RT_ARM64,
    PCB_ARCH_RT_AArch64 = PCB_ARCH_RT_ARM64,
    //NOTE: This is generic 32-bit ARM. You should use the "v" variants if available.
    PCB_ARCH_RT_ARM,
    PCB_ARCH_RT_ARMv2,
    PCB_ARCH_RT_ARMv3,
    PCB_ARCH_RT_ARMv4T,
    PCB_ARCH_RT_ARMv5,
    PCB_ARCH_RT_ARMv5T,
    PCB_ARCH_RT_ARMv6T2,
    PCB_ARCH_RT_ARMv6,
    PCB_ARCH_RT_ARMv7A,
    PCB_ARCH_RT_ARMv7R,
    PCB_ARCH_RT_ARMv7M,
    PCB_ARCH_RT_ARMv7S,
    PCB_ARCH_RT_Alpha,
    PCB_ARCH_RT_M68k,
    PCB_ARCH_RT_MIPS,
    PCB_ARCH_RT_PowerPC,
    PCB_ARCH_RT_SPARC,

    PCB_ARCH_RT_CURRENT =
#if   PCB_ARCH_x86_64 || PCB_ARCH_x64
        PCB_ARCH_RT_x86_64
#elif PCB_ARCH_i386 || PCB_ARCH_x86
        PCB_ARCH_RT_i386
#elif PCB_ARCH_ARM64 || PCB_ARCH_AArch64
        PCB_ARCH_RT_ARM64
#elif PCB_ARCH_ARMv2
        PCB_ARCH_RT_ARMv2
#elif PCB_ARCH_ARMv3
        PCB_ARCH_RT_ARMv3
#elif PCB_ARCH_ARMv4T
        PCB_ARCH_RT_ARMv4T
#elif PCB_ARCH_ARMv5
        PCB_ARCH_RT_ARMv5
#elif PCB_ARCH_ARMv5T
        PCB_ARCH_RT_ARMv5T
#elif PCB_ARCH_ARMv6T2
        PCB_ARCH_RT_ARMv6T2
#elif PCB_ARCH_ARMv6
        PCB_ARCH_RT_ARMv6
#elif PCB_ARCH_ARMv7A
        PCB_ARCH_RT_ARMv7A
#elif PCB_ARCH_ARMv7R
        PCB_ARCH_RT_ARMv7R
#elif PCB_ARCH_ARMv7M
        PCB_ARCH_RT_ARMv7M
#elif PCB_ARCH_ARMv7S
        PCB_ARCH_RT_ARMv7S
#elif PCB_ARCH_ARM
        PCB_ARCH_RT_ARM
#elif PCB_ARCH_Alpha
        PCB_ARCH_RT_Alpha
#elif PCB_ARCH_M68k
        PCB_ARCH_RT_M68k
#elif PCB_ARCH_MIPS
        PCB_ARCH_RT_MIPS
#elif PCB_ARCH_PowerPC
        PCB_ARCH_RT_PowerPC
#elif PCB_ARCH_SPARC
        PCB_ARCH_RT_SPARC
#else
        PCB_ARCH_RT_UNKNOWN
#endif //architectures
};

/*
 * Enum for platform identification at *runtime* (hence the _RT suffix)
 * rather than compile time (without the _RT suffix).
 */
PCB_Enum(PCB_Platform_RT, uint16_t) {
    PCB_PLATFORM_RT_UNKNOWN,
    PCB_PLATFORM_RT_WINDOWS,
    PCB_PLATFORM_RT_LINUX,
    PCB_PLATFORM_RT_ANDROID,
    PCB_PLATFORM_RT_FREEBSD,
    PCB_PLATFORM_RT_NETBSD,
    PCB_PLATFORM_RT_OPENBSD,
    PCB_PLATFORM_RT_DRAGONFLY,
    PCB_PLATFORM_RT_IOS,
    PCB_PLATFORM_RT_MACOS,
    PCB_PLATFORM_RT_SOLARIS,
    PCB_PLATFORM_RT_SUNOS,
    PCB_PLATFORM_RT_VMS,
    PCB_PLATFORM_RT_HPUX,
    PCB_PLATFORM_RT_AIX,
    PCB_PLATFORM_RT_DOS,
    PCB_PLATFORM_RT_WASM,
    PCB_PLATFORM_RT_BARE,
    PCB_PLATFORM_RT_COUNT,
    /*
     * Platform identified when #including the library.
     * Somewhat confusingly, it is done at compile time, but labeled as runtime.
     * This is because the value is *used* at runtime,
     * rather than, unlike a macro, at compile time.
     */
    PCB_PLATFORM_RT_CURRENT =
#if   PCB_PLATFORM_WINDOWS
        PCB_PLATFORM_RT_WINDOWS
#elif PCB_PLATFORM_LINUX
        PCB_PLATFORM_RT_LINUX
#elif PCB_PLATFORM_ANDROID
        PCB_PLATFORM_RT_ANDROID
#elif PCB_PLATFORM_FREEBSD
        PCB_PLATFORM_RT_FREEBSD
#elif PCB_PLATFORM_NETBSD
        PCB_PLATFORM_RT_NETBSD
#elif PCB_PLATFORM_OPENBSD
        PCB_PLATFORM_RT_OPENBSD
#elif PCB_PLATFORM_DRAGONFLY
        PCB_PLATFORM_RT_DRAGONFLY
#elif PCB_PLATFORM_IOS
        PCB_PLATFORM_RT_IOS
#elif PCB_PLATFORM_MACOS
        PCB_PLATFORM_RT_MACOS
#elif PCB_PLATFORM_SOLARIS
        PCB_PLATFORM_RT_SOLARIS
#elif PCB_PLATFORM_SUNOS
        PCB_PLATFORM_RT_SUNOS
#elif PCB_PLATFORM_VMS
        PCB_PLATFORM_RT_VMS
#elif PCB_PLATFORM_HPUX
        PCB_PLATFORM_RT_HPUX
#elif PCB_PLATFORM_AIX
        PCB_PLATFORM_RT_AIX
#elif PCB_PLATFORM_DOS
        PCB_PLATFORM_RT_DOS
#elif PCB_PLATFORM_WASM
        PCB_PLATFORM_RT_WASM
#elif PCB_PLATFORM_BARE
        PCB_PLATFORM_RT_BARE
#else
        PCB_PLATFORM_RT_UNKNOWN
#endif //platforms
};

/*
 * Enum for compiler identification at *runtime* (hence the _RT suffix)
 * rather than compile time (without the _RT suffix).
 */
PCB_Enum(PCB_Compiler_RT, uint16_t) {
    PCB_COMPILER_RT_UNKNOWN,
    PCB_COMPILER_RT_GCC,
    PCB_COMPILER_RT_CLANG,
    PCB_COMPILER_RT_MSVC,
    PCB_COMPILER_RT_TCC,
    PCB_COMPILER_RT_COUNT,
    /*
     * Compiler identified when #including the library.
     * Somewhat confusingly, it is done at compile time, but labeled as runtime.
     * This is because the value is *used* at runtime,
     * rather than, unlike a macro, at compile time.
     */
    PCB_COMPILER_RT_CURRENT =
#if   PCB_COMPILER_GCC
        PCB_COMPILER_RT_GCC
#elif PCB_COMPILER_CLANG
        PCB_COMPILER_RT_CLANG
#elif PCB_COMPILER_MSVC
        PCB_COMPILER_RT_MSVC
#elif PCB_COMPILER_TCC
        PCB_COMPILER_RT_TCC
#else
        PCB_COMPILER_RT_UNKNOWN
#endif //compilers
};

PCB_Enum(PCB_BuildType, uint8_t) {
    PCB_BUILDTYPE_EXEC,
    PCB_BUILDTYPE_STATICLIB,
    PCB_BUILDTYPE_DYNAMICLIB,
    /**
     * @brief "plugin" in this context means "library loaded at runtime".
     * Compiler toolchains don't have a notion of building "plugins", so
     * the specific meaning of this enum value is up to the user.
     * Otherwise equivalent to `PCB_BUILDTYPE_DYNAMICLIB`.
     * PCB distinguishes "plugin" and "dynamic library" via the `PCB_RTLOAD` macro.
     */
    PCB_BUILDTYPE_PLUGIN = PCB_BUILDTYPE_DYNAMICLIB
};

typedef struct {
    PCB_Compiler_RT kind;
    /**
     * @brief Version of the compiler in the format of `PCB_COMPILER_*` macros.
     */
    unsigned int version;
    const char *path;
} PCB_Compiler;

PCB_Enum(PCB_Language, uint32_t) {
    PCB_LANG_NONE,
    PCB_LANG_C,
    PCB_LANG_CPP,
    PCB_LANG_ASM,
    PCB_LANG_COUNT,
    PCB_LANG_CURRENT =
#if defined(__cplusplus)
    PCB_LANG_CPP
#elif defined(__STDC__)
    PCB_LANG_C
#else
    PCB_LANG_NONE
#endif //languages
};

typedef struct PCB_BuildContext PCB_BuildContext;
/**
 * @brief Function type that, given a build context and a path to a source file,
 * determines what language is it. See `PCB_Language`.
 * @return `PCB_OK(<lang>)` on success.
 * On error, the returned status is implementation-defined.
 * @notes If an error is encountered, implementations are encouraged to log it.
 */
typedef PCB_Status (*PCB_BuildContext_Source_Language_Probe)(
    const PCB_BuildContext* context,
    PCB_FS_StringView path2srcfile
);

struct PCB_BuildContext {
    PCB_Compiler compiler;
    //Path to the build directory for caching object files.
    const char* buildPath;
    //Name of the final build artifact.
    const char* outputPath;
    /*
     * Vector of paths to source directories/individual files.
     * Currently only 1 source directory is supported,
     * while individual files are not implemented yet.
     */
    PCB_CStrings sources;
    /**
     * This function is called on each discovered source file to determine
     * its language. If not set, a default classification scheme, which can
     * never fail, is used.
     * To skip the given source file, return `PCB_OK(PCB_LANG_NONE)`.
     *
     * You may be interested in this if you're building a multi-language
     * project and want to compile source files in each language with their own
     * configuration.
     *
     * It is extremely unlikely that you'd want to do anything more
     * complex than looking at the file extension, build configuration & user data,
     * that could fail, like parsing some config files. If you need to do something
     * like this, prefer to do so outside of this callback. Nevertheless,
     * for the miniscule minority of use cases, it is allowed.
     */
    PCB_BuildContext_Source_Language_Probe sourceProbe;
    //Vector of paths to include directories.
    PCB_CStrings includes;
    //Vector of names of libraries to link dynamically.
    PCB_CStrings libs;
    //Vector of names of libraries to link *statically*.
    PCB_CStrings staticLibs;
    /*
     * Vector of additional paths to pass to the linker
     * to search for specified libraries.
     */
    PCB_CStrings librarySearchPaths;
    /*
     * Vector of compiler optimization flags.
     * Not a singular `const char*` since, for example in GCC,
     * you can pass "-f*" optimization flags on top of "-O*" flags.
     */
    PCB_CStrings optimizationFlags;
    //Vector of debug flags. Put your own sanitizer flags here.
    PCB_CStrings debugFlags;
    /*
     * Vector of diagnostic flags, i.e. warnings, warning-as-error flags and
     * any other flags for static analysis.
     * Interpreted directly, a.k.a. if you add "1234",
     * the compiler will receive "1234" as a flag.
     */
    PCB_CStrings diagnosticFlags;
    //Vector of flags for the preprocessor (defs and undefs).
    struct {
        PCB_CStringPairs defines;
        PCB_CStrings undefines;
    } preprocessorFlags;
    //Vector of other compiler flags not covered by the rest of this struct.
    PCB_CStrings otherCompilerFlags;
    //Vector of other linker flags not covered by the rest of this struct.
    PCB_CStrings otherLinkerFlags;
    //Internal buffer used for enumerating source paths.
    PCB_String currentSourcePath;
    //Internal buffer used for enumerating build paths w.r.t. the source path.
    PCB_String currentBuildPath;
    //Internal buffer used for commands when building.
    PCB_ShellCommand commandBuffer;
    //Internal vector of child process handles.
    PCB_Processes processes;
    //Arena allocator for transient build state. You can provide your own.
    PCB_Arena* arena;
    //Initial state of `arena` is saved here. Do not set it yourself.
    PCB_Arena_Mark* mark;
    //Internal buffer used for accumulating source file paths for compilation.
    PCB_FS_CStrings sourceFiles;
    struct {
        /*
         * Mapping of `sourceFiles` to corresponding build paths.
         * You can add your own object files here, as long as you do so
         * before calling `PCB_build_fromContext`.
         * If you manage the build process manually, you must ensure that the mapping
         * remains correct during the entire compilation step.
         * This means that if you add a source path to `sourceFiles`, you MUST either
         * add a corresponding build path here.
         */
        PCB_FS_CStrings list;
        //Arena allocator for object filepaths. You can provide your own.
        PCB_Arena* arena;
        //Initial state of `arena` is saved here. Do not set it yourself.
        PCB_Arena_Mark* mark;
    } objectFiles;
    /*
     * The language standard used to compile source files.
     * Defaults to the standard used to build this file.
     */
    long standard;
    //You are kindly advised to not use target triplets, pretty please?
    //It's a nightmare to deal with.
    //See https://mcyoung.xyz/2025/04/14/target-triples/ for a breakdown.
    struct {
        PCB_Arch_RT arch;
        PCB_Platform_RT platform;
    } target;

    //Flags for the build context.
    //TODO: add useful stuff here
    union {
        unsigned int all;
//temporary macro for choosing between an unnamed struct if in C11+ or a named one
#ifndef PCB_TEMP
#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__+0 < 201112L) || !defined(__STDC_VERSION__)
#define PCB_TEMP fields
#else
#define PCB_TEMP
#endif //C++ || <C11
#endif //PCB_TEMP
        struct {
            /*
             * Specifies how many commands should be run in parallel.
             *
             * A value of 0, 1, >1 means
             * no parallelism (*),
             * running "number of cores in the system" commands in parallel (*),
             * running this exact amount of commands in parallel respectively.
             *
             * (*) - this logic is flipped if the library is built with
             * `PCB_BUILD_0_AS_PARALLEL` macro; see
             * "list of macros with special meaning" for details.
             */
            uint8_t parallel;
            //Whether to force recompilation of all detected source files.
            uint8_t alwaysBuild : 1;
            /*
             * Whether to use GNU extensions.
             * Only relevant with compilers that support it.
             * Otherwise it should be set to false.
             */
            uint8_t gnu : 1;
            /*
             * Whether to use a C compiler for C files in a C++ build.
             * Setting this flag in C will cause C++ files to be compiled
             * with a C++ compiler instead of being skipped.
             */
            uint8_t ccInCpp : 1;
            //Whether anything was rebuilt. Only use when the entire build succeeded.
            uint8_t rebuiltAnything : 1;
            /**
             * @brief Determines the build artifact kind.
             */
            PCB_BuildType buildType : 2;
            //Suppresses the "up-to-date" log if set to `true`.
            uint8_t noutd : 1;
            /**
             * @brief Defer checks for source file modifications until all source
             * files are collected.
             * If set, `sourceFiles` contains all paths to source files
             * discovered, regardless if they need to be rebuilt or not.
             * Otherwise, modification checks are performed as soon as the file
             * is discovered, while the content of `sourceFiles` depends on
             * the `buildImmediately` flag.
             */
            uint8_t deferModChecks : 1;
            /**
             * @brief Build source files as soon as they are discovered.
             * If set, `sourceFiles` will be empty.
             * Otherwise, defer rebuilding until all source files that need
             * to be rebuilt are discovered.
             * `sourceFiles` will contain all paths to source files
             * discovered that need to be rebuilt.
             */
            uint8_t buildImmediately : 1;
            /**
             * @brief Whether to default to statically linking libraries outside
             * of those in `libs` and `staticLibs`.
             * If false, the default for the target platform is used, unless
             * `staticLibs` is non-empty, in which case libraries
             * not specified in `libs` or `staticLibs` are linked dynamically.
             *
             * This is required because, for example, if you provide a static
             * library to link against, the linker may receive a flag that
             * forces all subsequent libraries to also be linked statically.
             * That is the case for `ld`, which cannot reset back to
             * whatever is the platform's default value. Also, for whatever
             * reason, GCC passes user-provided flags first (at least v16.1.1).
             */
            uint8_t linkStaticallyByDefault : 1;
            /**
             * @brief Whether to compile, but not link/archive (compile without linking).
             */
            uint8_t cwl : 1;
            /**
             * @brief Whether to archive/link, but not compile (link without compiling).
             * Ignored when building only 1 file.
             */
            uint8_t lwc : 1;
            uint16_t _unused : 12;
        } PCB_TEMP;
#undef PCB_TEMP
    } flags;
    //Put whatever custom state you need in callbacks here.
    void* user;
};

#ifndef PCB_BuildContext_flags
#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__+0 < 201112L) || !defined(__STDC_VERSION__)
#define PCB_BuildContext_flags(ctx) (ctx)->flags.fields
#else
#define PCB_BuildContext_flags(ctx) (ctx)->flags
#endif //C++ || <C11
#endif //PCB_BuildContext_flags

typedef uint64_t PCB_BuildOptions;
#define PCB_BUILDOPTION_NONE ((PCB_BuildOptions)0)
//Sets build path to "build/", adds "src/" to sources and "include/" to includes.
#define PCB_BUILDOPTION_DEFAULT_PATHS ((PCB_BuildOptions)1 << 1)
//Sets compiler path, compiler version, language standard and extensions
//to values used when compiling this library.
#define PCB_BUILDOPTION_DEFAULT_COMPILER ((PCB_BuildOptions)1 << 2)
//Adds a list of warnings from `PCB__BuildContext_addDefaultWarnings()`.
#define PCB_BUILDOPTION_DEFAULT_WARNINGS ((PCB_BuildOptions)1 << 3)
//Sets some fields to commonly used defaults.
#define PCB_BUILDOPTION_DEFAULTS (PCB_BUILDOPTION_DEFAULT_PATHS | PCB_BUILDOPTION_DEFAULT_COMPILER | PCB_BUILDOPTION_DEFAULT_WARNINGS)
//Disables debug information.
#define PCB_BUILDOPTION_NODEBUG ((PCB_BuildOptions)1 << 4)
//Equivalent to -O2 or /O2.
#define PCB_BUILDOPTION_OPTIMIZE ((PCB_BuildOptions)1 << 5)
//Turns the thread sanitizer (TSan) on if available. Incompatible with ASan and LSan.
#define PCB_BUILDOPTION_TSAN ((PCB_BuildOptions)1 << 6)
//Turns the address sanitizer (ASan) on if available. Incompatible with TSan.
#define PCB_BUILDOPTION_ASAN ((PCB_BuildOptions)1 << 7)
//Turns the leak sanitizer (LSan) on if available. Incompatible with TSan.
#define PCB_BUILDOPTION_LSAN ((PCB_BuildOptions)1 << 8)
//Turns the undefined behavior sanitizer (UBSan) on if available.
#define PCB_BUILDOPTION_UBSAN ((PCB_BuildOptions)1 << 9)
/*
 * There are more sanitizers available, but they are compiler-exclusive:
 * Memory sanitizer (clang only):
 * https://clang.llvm.org/docs/MemorySanitizer.html
 * Fuzzing (MSVC only):
 * https://learn.microsoft.com/en-us/cpp/build/reference/fsanitize?view=msvc-170
 */
//Hint that the target will only be used on the system of whoever's building it.
//Adds "-march=native" in GCC/Clang, "/arch:<depends on local system>" in MSVC
//when used with `PCB_BUILDOPTION_OPTIMIZE`.
#define PCB_BUILDOPTION_LOCAL_SYSTEM ((PCB_BuildOptions)1 << 10)
//TODO: more options

typedef uint64_t PCB_BuildContext_ResetFlags;
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_OBJECT_FILES    ((PCB_BuildContext_ResetFlags)1 << 0)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_SOURCES         ((PCB_BuildContext_ResetFlags)1 << 1)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_INCLUDES        ((PCB_BuildContext_ResetFlags)1 << 2)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_LIBS            ((PCB_BuildContext_ResetFlags)1 << 3)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_STATIC_LIBS     ((PCB_BuildContext_ResetFlags)1 << 4)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_LIB_SRCH_PATHS  ((PCB_BuildContext_ResetFlags)1 << 5)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_DIAGNOSTICS     ((PCB_BuildContext_ResetFlags)1 << 6)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_DEBUG_FLAGS     ((PCB_BuildContext_ResetFlags)1 << 7)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_OPTIMIZATION_FLAGS ((PCB_BuildContext_ResetFlags)1 << 8)
//Dang it!!                                               ^
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_DEFINES         ((PCB_BuildContext_ResetFlags)1 << 9)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_UNDEFINES       ((PCB_BuildContext_ResetFlags)1 << 10)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_COMPILER        ((PCB_BuildContext_ResetFlags)1 << 11)
//NOTE: Refers to `otherCompilerFlags`.
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_COMPILER_FLAGS  ((PCB_BuildContext_ResetFlags)1 << 12)
//NOTE: Refers to `otherLinkerFlags`.
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_LINKER_FLAGS    ((PCB_BuildContext_ResetFlags)1 << 13)
//NOTE: Refers to `target`, not `outputPath`.
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_TARGET          ((PCB_BuildContext_ResetFlags)1 << 14)
//NOTE: Refers to `PCB_BuildContext_flags`.
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_FLAGS           ((PCB_BuildContext_ResetFlags)1 << 15)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_STANDARD        ((PCB_BuildContext_ResetFlags)1 << 16)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_BUILD_PATH      ((PCB_BuildContext_ResetFlags)1 << 17)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_OUTPUT_PATH     ((PCB_BuildContext_ResetFlags)1 << 18)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_SOURCE_PROBE    ((PCB_BuildContext_ResetFlags)1 << 19)
#define PCB_BUILDCONTEXT_RESETFLAG_KEEP_EVERYTHING      ((PCB_BuildContext_ResetFlags)0xFFFFFULL)

typedef struct {
    PCB_BuildContext_ResetFlags flags;
} PCB_BuildContext_ResetOptions;



/**
 * @brief Check whether `f` supports ANSI escape sequences.
 *
 * On Windows >=10, if `f` refers to a console, this function enables
 * virtual terminal processing, turning on support for ANSI escape sequences.
 * There is currently no way to work around this, though this behavior is most
 * likely desired anyway.
 */
PCBAPI PCB_Aeqa PCBCALL PCB_check_aeqa(PCB_File f);
/**
 * @brief Check whether stdout and stderr support ANSI escape sequences.
 * Internally calls `PCB_check_aeqa`.
 *
 * This function is called the first time `PCB_log` is called.
 */
PCBAPI void PCBCALL PCB_check_aeqa_std(PCB_Aeqa aeqa[2]);

/**
 * @brief Logs a `printf`-like string to either stdout or stderr
 * based on `level`.
 *
 * @param level log level
 *
 * if `PCB_LOGLEVEL_ERROR(_NL)` or `PCB_LOGLEVEL_FATAL(_NL)`,  logs to stderr,
 * otherwise logs to stdout
 */
PCBAPI void PCBCALL PCB_log(
    PCB_LogLevel level,
    const char* fmt,
    ...
) PCB_Printf_Format(2, 3) PCB_Nonnull_Arg(2);

#ifndef PCB_logTrace
#ifdef PCB_DEBUG
#if PCB_DEBUG+0 > 2
#define PCB_logTrace(...) do { \
    PCB_log(PCB_LOGLEVEL_TRACE_NL, "[" PCB_LOC_FMT ":%s] ", PCB_LOC_ARG, __func__); \
    PCB_log(PCB_LOGLEVEL_NONE, __VA_ARGS__); \
} while(0)
#elif PCB_DEBUG+0 == 2
#define PCB_logTrace(...) PCB_log(PCB_LOGLEVEL_TRACE, __VA_ARGS__)
#else
#define PCB_logTrace(...)
#endif //PCB_DEBUG > 1
#else
#define PCB_logTrace(...)
#endif //PCB_DEBUG
#endif //PCB_logTrace

#ifndef PCB_logDebug
#ifdef PCB_DEBUG
#define PCB_logDebug(...) PCB_log(PCB_LOGLEVEL_DEBUG, __VA_ARGS__)
#else
#define PCB_logDebug(...)
#endif //PCB_DEBUG
#endif //PCB_logDebug



/**
 * @brief Get the error code of the last error that has occured.
 *
 * WARNING: for the sake of attempting to be cross-platform, the return value
 * is *only* relevant in the context of this library. Do NOT use for error
 * handling outside. This is because Windows has its own error storage entirely
 * separate to libc, which conflict, making it very difficult to write a centralized
 * error handler.
 *
 * Note to future maintainers: this *is* possible in the context of this library,
 * BUT every function that errors out on libc MUST call `SetLastError(0)`; likewise,
 * every function that errors out on WinAPI MUST set `errno` to 0. This puts a whole
 * lot of strain on the implementation though, so TODO: I guess it'll be a
 * pain in the ass to do this.
 *
 * @return 0 if no error has occured,
 *
 * On Windows: a negative value if the error comes from libc (`errno`),
 * a positive value otherwise (WinAPI).
 *
 * On POSIX systems: `-errno`.
 *
 * Generally, if the return value is negative, the error comes from libc.
 * Otherwise it's platform-dependent.
 */
PCBAPI int PCBCALL PCB_GetError(void);
/**
 * @brief Clear the error obtainable with `PCB_GetError`.
 */
PCBAPI void PCBCALL PCB_ClearError(void);
/**
 * @brief Get a textual representation of `status.code`, depending on
 * `status.domain`.
 * @return whether `bufsize` was sufficient to fit the entire string.
 * @notes `buf` is guaranteed to contain a message that can be reported to
 * the user. In particular, it is guaranteed to NOT contain garbage.
 */
PCBAPI bool PCBCALL PCB_Status_toString(PCB_Status status, char *buf, size_t bufsize);
/**
 * @brief Log `status` in the form
 * "<logger error prefix> <printf-like user message>: <status>" to stderr.
 */
PCBAPI void PCBCALL PCB_Status_log(
    PCB_Status status,
    const char* fmt,
    ...
) PCB_Printf_Format(2, 3) PCB_Nonnull_Arg(2);

/*
 * These return a textual representation of the enum value passed.
 * The returned view points to a static read-only null-terminated string.
 */

PCBAPI PCB_StringView PCBCALL PCB_Status_domain(PCB_Status status) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_Common_strerror(PCB_Common_Error errnum) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_IO_strerror(PCB_IO_Error errnum) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_FS_strerror(PCB_FS_Error errnum) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_Net_strerror(PCB_Net_Error errnum) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_Proc_strerror(PCB_Proc_Error errnum) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_OS_strerror(PCB_OS_Error errnum) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_Result_strerror(PCB_Result errnum) PCB_ConstFn;
PCBAPI PCB_StringView PCBCALL PCB_Build_Result_strerror(PCB_Build_Result errnum) PCB_ConstFn;



#ifndef PCB_FS_PATH_DELIM
#if PCB_PLATFORM_WINDOWS
#define PCB_FS_PATH_DELIM ';'
#elif PCB_PLATFORM_POSIX
#define PCB_FS_PATH_DELIM ':'
#else
#define PCB_FS_PATH_DELIM 0x15 //stub
#endif //platforms
#endif //PCB_FS_PATH_DELIM

#ifndef PCB_FS_PATH_SEP
#if PCB_PLATFORM_WINDOWS
#define PCB_FS_PATH_SEP '\\'
#else
#define PCB_FS_PATH_SEP '/'
#endif //Windows being "special"
#endif //PCB_FS_PATH_SEP

/**
 * @brief Convert `path`, which is a sequence of bytes, to its native encoding.
 *
 * On Windows, `path` is transcoded into UTF-16 and stored in the temporary allocator.
 * As an extension, '/' is treated identically to '\'.
 *
 * Other systems don't care about encoding; this function is a no-op there.
 * @return
 * - on Windows: pointer to a buffer in the temporary allocator storing
 *   the converted `path` or NULL if (re)allocation failed;
 * - everywhere else: `path` is passed back and no memory is allocated.
 */
PCBAPI const PCB_FS_char* PCBCALL PCB_toNativePath(const char* path);
/**
 * @brief Convert `path`, which is a string compatible with the native
 * filesystem API, to a sequence of bytes.
 *
 * On Windows, `path` is transcoded into UTF-8 and stored in the temporary allocator.
 *
 * Other systems don't care about encoding; this function is a no-op there.
 * @return
 * - on Windows: pointer to a buffer in the temporary allocator storing
 *   the converted `path` or NULL if (re)allocation failed;
 * - everywhere else: `path` is passed back and no memory is allocated.
 */
PCBAPI const char* PCBCALL PCB_fromNativePath(const PCB_FS_char* path);
/**
 * @brief Free `path`, which must have been previously obtained by calling
 * `PCB_toNativePath`. If it wasn't, the behavior may be undefined.
 *
 * Paths obtained from `PCB_toNativePath` and `PCB_fromNativePath` MUST be
 * freed in reverse (LIFO) order; otherwise you will get a memory leak.
 *
 * This function is a no-op outside of Windows.
 */
PCBAPI void PCBCALL PCB_freeNativePath(const PCB_FS_char* path);
/**
 * @brief Free `path`, which must have been previously obtained by calling
 * `PCB_fromNativePath`. If it wasn't, the behavior may be undefined.
 *
 * Paths obtained from `PCB_toNativePath` and `PCB_fromNativePath` MUST be
 * freed in reverse (LIFO) order; otherwise you will get a memory leak.
 *
 * This function is a no-op outside of Windows.
 */
PCBAPI void PCBCALL PCB_freePath(const char* path);
PCBAPI bool PCBCALL PCB_isAbsolutePath(const PCB_FS_char* path) PCB_Nonnull_Arg(1);

/**
 * @brief Open a file located at `path`, given `options`,
 * and store the handle in `file`.
 * Equivalent to `PCB_FS_openat_ne` with `base.handle` equal to:
 * - NULL (Windows);
 * - AT_FDCWD (POSIX).
 * @return see `PCB_FS_openat_ne`.
 * @thread-safety See `PCB_FS_openat_ne`.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_open_ne(
    PCB_File *file,
    const PCB_FS_char *path,
    PCB_File_Options options
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Open a file relative to `base` located at `path`,
 * given `options`, and store the handle in `file`.
 *
 * (Windows)
 * If `base.handle == NULL`, `path` MUST be an absolute path starting
 * with "\??\" (i.e. an NT kernel path).
 * This is temporary: future releases will implement conversion to a kernel
 * path automatically. However, the requirement of `path` being absolute will
 * stay as getting the current working directory is not thread safe.
 *
 * If `base.handle != NULL`, `path` MUST be a relative path which doesn't contain
 * any "." or ".." components and doesn't end with dots.
 * This is also temporary: future releases will normalize the path internally.
 * However, in particular, `path` must not start with "..", as the NT kernel
 * doesn't treat it as "parent directory".
 *
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEINVAL:
 *      `options` specified write/append access to a directory, or an invalid
 *      disposition (lowest 3 bits), or an invalid access hint, or `base` is not
 *      a valid file, or (Windows, temporary behavior, will be updated in future releases):
 *      - if `path[0] != '\\'`-> `base.handle != NULL`;
 *      - otherwise -> `path` doesn't start with "\??\".
 *   - PCB_CENOMEM: Insufficient memory.
 *   - PCB_CENORES:
 *      A component of `path` doesn't exist or is not a directory,
 *      or `options & PCB_FILE_OPTION_DISPOSITION_MASK` specified
 *      `PCB_FILE_OPTION_(OPEN/TRUNCATE)` and the basename component of `path`
 *      doesn't exist.
 *   - PCB_CEACCES: Permission denied to one or more components of `path`.
 *   - PCB_CEEXIST:
 *      `options & PCB_FILE_OPTION_DISPOSITION_MASK` specified
 *      `PCB_FILE_OPTION_CREATE` and the file already exists.
 *   - PCB_CERDONLY:
 *      `options` specified write access and the file is read-only.
 *   - PCB_CEBADH: `base` is not a valid file.
 *   - PCB_CEFAULT: `path` is not a valid memory address.
 *   - PCB_CE2BIG: `path` is too long.
 * - FS domain:
 *   - PCB_FSERR_QUOTA:
 *      File was to be created, but the user's disk quota would
 *      be exceeded.
 *   - PCB_FSERR_INDIR: Too many indirections encountered.
 *   - PCB_FSERR_NO_SPACE:
 *      File was to be created, but the storage device has no space for it.
 *   - PCB_FSERR_ISDIR:
 *      `path` refers to a directory and `options` specified writing.
 *   - PCB_FSERR_ROFS:
 *      Write access was requested to a file on a read-only filesystem.
 * - Process domain:
 *   - PCB_PROCERR_LIMIT_FILE: See definition.
 * - OS domain:
 *   - PCB_OSERR_LIMIT_FILE:
 *      Too many open files in the system.
 *      Not returned on Windows: NT kernel's handle limit is dictated by memory.
 * - PCB domain:
 *   - PCB_RESULT_TOCTOU:
 *      `options` specified `PCB_FILE_OPTION_CREATE(_OPEN)`
 *      and `PCB_FILE_OPTION_DIRECTORY` and the created directory was
 *      concurrently deleted.
 *      This error can only be returned under POSIX. The implementation
 *      emulates Windows' behavior by issuing 2 separate syscalls for creating
 *      and opening the directory, which is not atomic.
 *      On Windows, these steps are done in the kernel and are therefore
 *      not subject to such races.
 * - POSIX domain (POSIX): see mkdirat(2) and openat(2).
 * - WinAPI domain (Windows): see CreateFile.
 * @thread-safety MT-Safe <=> PFN+Arg(file)
 *
 * @notes The recommended way of using this & `PCB_FS_open_ne` functions is to
 * first use the latter to open CWD and then open other files relative to CWD
 * using the returned handle. This is both more efficient because there's
 * less unnecessary path parsing involved, and free from races involving
 * changes to the filesystem that'd affect a path-based way of opening files.
 * To avoid potential in-process data races, CWD MUST be opened prior to starting
 * any threads that may read/write CWD's path.
 * CWD may be obtained from `PCB_FS_getcwd*` family of functions.
 * On Windows, it is currently required to prepend "\??\" to the obtained path.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_openat_ne(
    PCB_File *file,
    PCB_File base,
    const PCB_FS_char *path,
    PCB_File_Options options
) PCB_Nonnull_Arg(1, 3);
/**
 * @brief Read data from a `f`ile into `buf`, reading at most `bufsize` bytes.
 *
 * The optional `offset` parameter specifies the position relative to the start
 * of the file from which data should be read.
 *
 * NOTE: Semantics of using `offset` differ from Windows and POSIX.
 * On Windows, the file offset is updated to `offset + <bytes read>` after a successful read.
 * On POSIX, however, the file offset is not updated.
 * Portable applications SHOULD use either only the system-maintained offset
 * (in which case `offset` should always be NULL) or only their own offset
 * (in which case `offset` should always be non-NULL).
 *
 * @return `PCB_OK64(`N == <bytes read>`)` on success; check with `PCB_ISOK()`.
 * If `N == 0`, there is no more data available to read from the `f`ile.
 *
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEBADH: `f.handle` is not a valid file handle.
 *   - PCB_CEACCES:
 *      `f` is write-only, or (POSIX) `f.handle` is a dangling file descriptor.
 *   - PCB_CEINVAL:
 *      When using direct I/O, one of {`buf`, `bufsize`, `*offset`} is misaligned.
 *   - PCB_CEFAULT: `buf[0..bufsize]` is not a valid address range.
 * - I/O domain:
 *   - PCB_IOERR_LOWLEVEL: No more useful info.
 * - FS domain:
 *   - PCB_FSERR_ISDIR: `f` refers to a directory.
 * - POSIX domain (POSIX): see read(2) (+ lseek(2) if `offset != NULL`).
 * - WinAPI domain (Windows): see ReadFile.
 * In addition to errors above, other errors may be returned.
 * The caller SHOULD NOT assume this is the full error set.
 *
 * Note that on a successful read `N` may be less than `bufsize`.
 * Applications should be prepared for this if `f` does not refer to a regular file.
 *
 * @thread-safety MT-Safe <=> PFN+Arg(buf)
 */
PCBAPI PCB_Status64 PCBCALL PCB_File_read(
    PCB_File f,
    void* buf,
    size_t bufsize,
    const uint64_t *offset
) PCB_Nonnull_Arg(2);
/**
 * @brief Write data to a `f`ile from `buf`, writing at most `bufsize` bytes.
 *
 * The optional `offset` parameter specifies the position relative to the start
 * of the file to which data should be written.
 * However, see the NOTE in `PCB_File_read` before use.
 *
 * @return `PCB_OK64(`N == <bytes written>`)` on success; check with `PCB_ISOK()`.
 *
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEBADH: `f.handle` is not a valid file handle.
 *   - PCB_CEACCES:
 *      `f` is read-only, or (POSIX) `f.handle` is a dangling file descriptor.
 *   - PCB_CEINVAL:
 *      When using direct I/O, one of {`buf`, `bufsize`, `*offset`} is misaligned.
 *   - PCB_CE2BIG:
 *      (POSIX) see EFBIG in write(2).
 * - I/O domain:
 *   - PCB_IOERR_LOWLEVEL: No more useful info.
 *   - PCB_IOERR_BROKEN_PIPE:
 *      `f` refers to a pipe/socket with no readers left.
 *      This error is returned on POSIX only if the SIGPIPE signal has an
 *      installed handler that doesn't terminate the process, or the signal is ignored.
 * - FS domain:
 *   - PCB_FSERR_QUOTA: Storage quota exceeded.
 *   - PCB_FSERR_NO_SPACE: No space left on the storage device.
 * - POSIX domain (POSIX): see write(2) (+ lseek(2) if `offset != NULL`).
 * - WinAPI domain (Windows): see WriteFile.
 * In addition to errors above, other errors may be returned.
 * The caller SHOULD NOT assume this is the full error set.
 *
 * Note that on a successful write `N` may be less than `bufsize`.
 * Applications MUST be prepared for this; otherwise data may be lost.
 *
 * A write error when using direct I/O MAY write partial data.
 * Applications SHOULD consider the file range covered by the attempted write
 * as inconsistent.
 *
 * Some filesystems, such as NFS, may fail to write data while not reporting an
 * error immediately, instead deferring it to a subsequent write, flush or even close.
 *
 * @thread-safety MT-Safe <=> PFN.
 * Note that concurrent writes to overlapping ranges is a file-level race condition.
 */
PCBAPI PCB_Status64 PCBCALL PCB_File_write(
    PCB_File f,
    const void* buf,
    size_t bufsize,
    const uint64_t *offset
) PCB_Nonnull_Arg(2);
/**
 * @brief Modify the `f`ile's system-maintained file position by `offset`
 * according to `mode`.
 * @return On success, `PCB_OK64(<current offset>)`; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEBADH: Bad file handle.
 *   - PCB_CERANGE:
 *      `offset` would result in a file position which is out of the allowed
 *      range (likely negative).
 * - I/O domain:
 *   - PCB_IOERR_NOT_SEEKABLE: `f` is not seekable.
 * - POSIX domain (POSIX): see lseek(2).
 * - WinAPI domain (Windows):
 *     Microsoft doesn't dare to document what exactly can be returned, so
 *     we can't either.
 * @thread-safety MT-Safe <=> PFN, but:
 * Changing the file position in relative modes on Windows is subject to
 * TOCTOU as there's no dedicated syscall to do this atomically. Use
 * explicit offsets instead.
 */
PCBAPI PCB_Status64 PCBCALL PCB_File_seek(
    PCB_File f,
    int64_t offset,
    PCB_File_Seek_Mode mode
);
/**
 * @brief Flush any existing kernel in-memory cache not yet transferred to
 * the underlying storage device of a specified `f`ile according to `mode`.
 *
 * If a particular `mode` isn't available, the function will try to use
 * another variant that flushes at least the same amount of (meta)data as
 * the requested variant. If none are available, the call fails.
 *
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEBADH: `f.handle` is not a valid file handle.
 * - I/O domain:
 *   - PCB_IOERR_LOWLEVEL: No more useful info.
 *   - PCB_IOERR_NOT_FLUSHABLE:
 *      `f` is not a file that can be flushed, such as a pipe or socket.
 * - FS domain:
 *   - PCB_FSERR_QUOTA: The flush would exceed the quota.
 *   - PCB_FSERR_NO_SPACE: No space left on the storage device.
 *    The former may be returned on some filesystems, such as NFS, that don't
 *    allocate storage space at the point of a file write.
 *    The latter may be returned on any filesystem that may require additional
 *    auxiliary space to store the data, such as COW-based filesystems.
 * - OS domain:
 *   - PCB_OSERR_NOSYS:
 *      (Windows <Vista) Explicit flushing is not available.
 *      Applications should instead use `PCB_FILE_OPTION_PERSISTENT`
 *      when opening the file.
 * - POSIX domain (POSIX): see fsync(2) & fdatasync(2).
 * - WinAPI domain (Windows): see NtFlushBuffersFile(Ex).
 * @thread-safety MT-Safe <=> PFN [+ Init (Windows)]
 * @notes Some systems require that the `f`ile is opened with write access.
 * This is the case for certain UNIX SVR4-based systems like HP-UX and IBM AIX
 * (not conforming to POSIX), as well as Windows.
 */
PCBAPI PCB_Status PCBCALL PCB_File_flush(PCB_File f, PCB_File_Flush_Mode mode);
/**
 * Close the `f`ile.
 * `f.handle` is dangling on a success; make sure to not use it or invalidate
 * it (also see `PCB_File_close_invalidate`).
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEBADH: `f.handle` is not a valid file handle.
 * - POSIX domain (POSIX): See close(2).
 * - WinAPI domain (Windows): See CloseHandle.
 * - PCB domain:
 *   - PCB_RESULT_RESOURCE_MAY_HAVE_BEEN_LEAKED:
 *      (POSIX) When closing `f`, the thread was interrupted by a signal
 *      and `f.handle` is in an unspecified state, possibly closed, but possibly
 *      still open. See @bugs.
 * I/O errors may be returned when trying to close the file, see `PCB_File_write`
 * and others.
 *
 * @thread-safety MT-Safe, but see @bugs.
 *
 * @bugs (POSIX) When a signal is caught in close(2) syscall, some systems <1>
 * close the descriptor always, some <2> never. Worst of all, some systems <3>
 * don't specify this behavior, which stems from POSIX itself leaving this edge
 * case as "unspecified". It was only standardized in the 2024 revision (SUSv5),
 * largely unadopted as of 05.09.2026.
 *
 * On systems labeled as <3>, when close(2) fails with EINTR, it is unspecified
 * whether `f.handle` is still open, so we must not retry to avoid
 * an arguably worse outcome of a possible race condition.
 * This potentially leaves `f.handle` still open, which, in a long-running
 * application, will eventually exhaust space in the file descriptor table.
 *
 * It is possible, although difficult, to structure your application to halt
 * all descriptor creation and attempt to safely retry closing potentially
 * dangling files. We can't do this without making unsafe assumptions, but
 * the application has a better understanding and might possibly handle it.
 *
 * This function tries to transparently deals with this problem wherever it can,
 * which includes Linux, HP-UX & MacOS (unconfirmed):
 * on these systems, no further action is required.
 *
 * On other systems, you should look whether an interrupted close(2) leaves
 * the descriptor open or not, and report it as a bugfix for this function.
 *
 * Thank you very much for this mess, POSIX. If you'd use "implementation-defined"
 * instead of "unspecified", there'd be no issue...
 */
PCBAPI PCB_Status PCBCALL PCB_File_close(PCB_File f);
/**
 * @brief Close the `f`ile and invalidate `f.handle`.
 * NOTE: If closing fails, `f.handle` is NOT invalidated.
 *
 * Prefer this function over `PCB_File_close` unless you know what you're doing
 * or are on a system labeled as <3> in `PCB_File_close`.
 *
 * @return See `PCB_File_close`.
 * @thread-safety MT-Safe <=> Arg(f) + (see `PCB_File_close`)
 */
PCBAPI PCB_Status PCBCALL PCB_File_close_invalidate(PCB_File *f) PCB_Nonnull_Arg(1);
/**
 * @brief Duplicate a file handle from `src` into `dst`.
 * @param options file options to set for `*dst`.
 * Currently only `PCB_FILE_OPTION_INHERIT` is used; other options are ignored.
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEBADH: `f.handle` is not a valid file handle.
 * - Process domain:
 *   - PCB_PROCERR_LIMIT_FILE: See definition.
 * There may be other errors returned, courtesy of Microsoft.
 * @thread-safety MT-Safe <=> PFN
 */
PCBAPI PCB_Status PCBCALL PCB_File_dup(
    PCB_File *dst,
    PCB_File src,
    PCB_File_Options options
) PCB_Nonnull_Arg(1);
/**
 * @brief Get the integral multiple of alignment required for I/O by the `f`ile.
 * @return `PCB_OK(<value>)`; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEBADH: `f.handle` is not a valid file handle.
 *   - PCB_CENOMEM: Insufficient kernel memory.
 * Other, unspecified errors may also be returned.
 * @thread-safety MT-Safe <=> PFN
 *
 * @notes The I/O operation following a call to this function may still fail
 * due to misalignment. This might be the case if the system doesn't expose
 * a dedicated way to query alignment, in which case the function falls back
 * to a more common interface, which may report an incorrect value.
 * Applications SHOULD be prepared for this.
 */
PCBAPI PCB_Status PCBCALL PCB_File_query_alignment(PCB_File f);

/**
 * @brief Creates a directory in the given `path`.
 * Returns whether the operation succeeded.
 *
 * Failure by "it already exists" is treated as success.
 *
 * On Linux, permission field of the created directory is `rwxrwxr-x`.
 * @param path path/to/directory/to/create, not transitive
 */
PCB_Deprecated PCBAPI bool PCBCALL PCB_mkdir(const char* path) PCB_Nonnull_Arg(1);

/**
 * @brief Identical to `PCB_File_Info_get_ne`, except `path` is converted to
 * native encoding.
 * @return `PCB_CERR_NOMEM` if conversion fails, otherwise see the `_ne` variant.
 */
PCBAPI PCB_Status PCBCALL PCB_File_Info_get(
    PCB_File_Info* info, const char* path, bool follow_symlinks
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Get info about file at `path`, optionally following symlinks.
 * @return On success, `PCB_OK()` is returned; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CENORES:
 *       There is no filesystem entry at `path`.
 *       `info->type` is set to `PCB_FILETYPE_NONE_SYM` if `follow_symlinks`
 *       and `path` is dangling symlink, `PCB_FILETYPE_NONE` otherwise.
 *   - PCB_CEACCES: Permission to access the file was denied.
 * - POSIX domain (POSIX): See stat(2) and lstat(2).
 * - WinAPI domain (Windows): See CreateFileW and GetFileInformationByHandle.
 * Unless stated otherwise:
 * - `info->type` is set to `PCB_FILETYPE_SYMLINK` if `follow_symlinks`,
 *   `path` is a symlink and getting info about the symlink target fails;
 * - otherwise set to `PCB_FILETYPE_ERROR`.
 */
PCBAPI PCB_Status PCBCALL PCB_File_Info_get_ne(
    PCB_File_Info* info, const PCB_FS_char* path, bool follow_symlinks
) PCB_Nonnull_Arg(1, 2);

//These functions are too short to be worth documenting.
//Just read the implementation.
//The "_ne" suffix means "native encoding".

PCBAPI PCB_Status PCBCALL PCB_FS_mkdir(const char* path) PCB_Nonnull_Arg(1);
PCBAPI PCB_Status PCBCALL PCB_FS_mkdir_ne(const PCB_FS_char* path) PCB_Nonnull_Arg(1);
PCBAPI PCB_Status PCBCALL PCB_FS_mkdir_if_not_exists(const char* path) PCB_Nonnull_Arg(1);
PCBAPI PCB_Status PCBCALL PCB_FS_mkdir_if_not_exists_ne(const PCB_FS_char* path) PCB_Nonnull_Arg(1);
PCBAPI PCB_Status PCBCALL PCB_FS_rm(const char* path) PCB_Nonnull_Arg(1);
PCBAPI PCB_Status PCBCALL PCB_FS_rm_ne(const PCB_FS_char* path) PCB_Nonnull_Arg(1);
/**
 * @brief Get the current process' working directory.
 * Currently stubbed on Windows; use the `_ne` variant.
 * @return See `PCB_FS_getcwd_ne`.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_getcwd(PCB_StringSlice buf);
/**
 * @brief Get the current process' working directory in native encoding.
 * `buf` must include space for the null terminator.
 * IMPORTANT: This function is not thread-safe on Windows because
 * `GetCurrentDirectoryW` isn't.
 * @return On success, `PCB_OK(len)` where `len` is the length of the stored
 * string; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - PCB domain:
 *   - PCB_RESULT_BUFFER_TOO_SMALL: retry with more space in `buf`;
 * - Common domain:
 *   - PCB_CEFAULT: `buf.data == NULL`;
 * - POSIX domain (POSIX only): see getcwd(2).
 * - WinAPI domain (Windows only): see GetCurrentDirectoryW.
 * Contents of `buf.data` are undefined on error.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_getcwd_ne(PCB_FS_StringSlice buf);
/**
 * @brief Same as `PCB_FS_getcwd_ne`, but the buffer is allocated on the
 * temporary allocator; free with `PCB_temp_free` (keeping in mind the LIFO
 * requirement).
 * @return Same as `PCB_FS_getcwd_ne`, except it can't fail with "buffer too small",
 * but can with OOM.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_getcwd_tmp_ne(PCB_FS_String *buf) PCB_Nonnull_Arg(1);
/**
 * @brief Checks if a filesystem entry exists.
 *
 * @param path path/to/thing/in/filesystem
 * @return `PCB_OK(true)` if exists, `PCB_OK(false)` if doesn't; check with `PCB_ISOK()`.
 * See `PCB_File_Info_get` for errors.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_Exists(const char *path) PCB_Nonnull_Arg(1);
/**
 * @brief Checks if `target` exists in PATH (environment variable).
 * `PATH` (argument) is used to allow the caller to decide what to do on error
 * as well as checking for alternative entries.
 *
 * `PATH` shall be initialized by the caller with the PATH environment variable
 * prior to calling this function.
 * The function will then check each component delimited by `PCB_FS_PATH_DELIM`
 * until it either finds an existing entry, consumes all components or
 * an error occurs. To continue searching after the erroneous component, skip
 * bytes in `PATH` until `PCB_FS_PATH_DELIM` (this can be done via
 * `PCB_StringView_findCharFrom` + shifting 1 byte) and call this function again.
 *
 * @return On success, `PCB_OK(0)` if `target` was not found in any component
 * of `PATH` or `PCB_OK(N)`, where `N` contains the number of characters to copy
 * from `PATH` to get `target`'s location in the filesystem
 * (for example "gcc" found in "/usr/bin" -> 8).
 *
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CENOMEM: Failed to allocate memory in the temporary allocator.
 * This function can also fail for reasons described in `PCB_FS_Exists`.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_Exists_PATH(
    const char      *target,
    PCB_StringView  *PATH
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Get the file type of `path`.
 * Note that if `path` refers to a symbolic link, the value returned
 * contains a bitwise OR of the underlying file type and `PCB_FILETYPE_SYMLINK`.
 * Therefore you shouldn't use `==` directly with the return value.
 * To ignore the symlink bit, apply bitwise AND with `PCB_FILETYPE_SYMLINK_IGN`
 * to remove it.
 * @param path path/to/thing/in/filesystem
 *
 * This API loses detailed error information. You `PCB_File_get` if you need that.
 */
PCBAPI PCB_FileType PCBCALL PCB_FS_GetType(const char* path) PCB_Nonnull_Arg(1);
/**
 * @brief Same as `PCB_FS_GetType`, but using native path encoding.
 */
PCBAPI PCB_FileType PCBCALL PCB_FS_GetType_ne(const PCB_FS_char* path) PCB_Nonnull_Arg(1);
/**
 * @brief Get the modification time of a filesystem entry.
 *
 * @return 0 on error, 1 if the entry doesn't exist, some other integer otherwise.
 *
 * This API loses detailed error information. Use `PCB_File_Info_get` if you need that.
 */
PCBAPI uint64_t PCBCALL PCB_FS_GetModificationTime(const char* path) PCB_Nonnull_Arg(1);
/**
 * @brief Same as `PCB_FS_GetModificationTime`, but using native path encoding.
 */
PCBAPI uint64_t PCBCALL PCB_FS_GetModificationTime_ne(const PCB_FS_char* path) PCB_Nonnull_Arg(1);
/**
 * @brief Loads entire file from `path` into a dynamically allocated buffer.
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, either `PCB_CERR_NOMEM` is returned or a status in the C domain.
 * See fopen, fseek, ftell (_ftelli64 on Windows) and fread for errors.
 * This mess will be cleaned up in the future.
*/
PCBAPI PCB_Status PCBCALL PCB_FS_ReadEntireFile(
    const char* path,
    PCB_String* buf
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Writes entire `buf` to `path`. The file is truncated.
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status is either PCB_CERR_NOMEM or one in the C domain.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_WriteEntireFile(
    const char* path,
    PCB_RBuffer buf
) PCB_Nonnull_Arg(1);

/**
 * @brief Get the basename (filename) of `path`.
 *
 * If `path` is an empty `PCB_StringView`,
 * the returned `PCB_StringView` points to statically allocated ".".
 * This behavior is equivalent to basename(3), except the buffer is not modified.
 */
PCBAPI PCB_StringView PCBCALL PCB_FS_Basename(PCB_StringView path);
/**
 * @brief Get the dirname (everything except filename and directory separator) of `path`.
 *
 * If `path` is an empty `PCB_StringView` or there is no separator,
 * the returned `PCB_StringView` points to statically allocated ".".
 * This behavior is equivalent to dirname(3), except the buffer is not modified.
 */
PCBAPI PCB_StringView PCBCALL PCB_FS_Dirname(PCB_StringView path);
/**
 * @brief Get the extension of `path`, without ".".
 * If there is none or it's empty ("./foo."), an empty `PCB_StringView` is returned.
 *
 * This function operates purely on strings. For example, if `path` refers to
 * a directory and there is a ".", for example "/etc/grub.d", this function
 * will pick up "d" as the extension. It is the caller's responsibility to
 * first check that `path` refers to a regular file!
 */
PCBAPI PCB_StringView PCBCALL PCB_FS_Extension(PCB_StringView path);
/**
 * @brief Get the extension of `path`, without "."
 * This function differs from `PCB_FS_Extension` in that it assumes `path` is
 * already a basename and is therefore faster. If it's not, the returned
 * `PCB_StringView` may be incorrect. Otherwise the behavior is identical.
 *
 * If you called `PCB_FS_Basename` already, it is better to use this function
 * for performance. If in doubt, use `PCB_FS_Extension`.
 */
PCBAPI PCB_StringView PCBCALL PCB_FS_Extension_base(PCB_StringView path);
/**
 * @brief Initialize the filesystem `it`erator.
 *
 * @param it the iterator to initialize
 * @param topdir traversal starts from this directory
 * @param flags see `PCB_FS_Iterator_Flags`
 * @param maxdepth maximum recursion depth; 0 disables the limit
 * @return On success, `PCB_OK()` is returned; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEINVAL:
 *      (1) `flags` contained PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH, but the
 *       implementation doesn't support it;
 *      (2) `topdir` was an empty string;
 *      (3) `topdir` is not a directory.
 *   - PCB_CESTUB: `flags` specified an option which is not implemented.
 *   - PCB_CENOMEM: Insufficient memory.
 *   - PCB_CENORES: `topdir` is not a thing on this filesystem.
 *   - PCB_CEACCES:
 *       Opening `topdir` failed with "permission denied", or (Windows) getting
 *       the file type of the very first entry, which under current implementation
 *       should be the "." directory, somehow failed.
 *   - PCB_CE2BIG (Windows):
 *       The very first loaded entry's filename was somehow larger than the internal
 *       component limit. This should be impossible because Windows limits
 *       component sizes to MAX_PATH and the internal limit is above this value.
 * - WinAPI domain (Windows): See FindFirstFileW.
 * - POSIX domain (POSIX): See openat(2) and fdopendir(3).
 *
 * If `maxdepth != 0`, `it->stack` is preallocated in `it->arena`.
 * Otherwise it grows dynamically on the heap.
 * If `flags` dont't specify preloading, `it->ent` is preallocated in `it->arena`
 * with a fixed filename limit, which should be sufficient for almost all
 * practical cases.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_Iterator_init(
    PCB_FS_Iterator *it,
    const PCB_FS_char *topdir,
    PCB_FS_Iterator_Flags flags,
    size_t maxdepth
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Advance the `it`erator.
 * The file name and info are kept in `it->ent`.
 * If `it` is in stream mode, `it->ent` is modified after each call.
 * Make sure to copy anything you need prior to calling this function again.
 * Otherwise (preloaded), `it->ent` lives until traversal leaves its parent
 * directory.
 * @param it iterator
 * @param skip if the previous entry was a directory, don't go inside of it
 * @return On success, `PCB_OK(X)` is returned; check with `PCB_ISOK()`.
 * If there are no more entries, `X == 0`. Otherwise `X != 0`.
 *
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CENOMEM:
 *      Insufficient memory.
 *      This error is in certain cases recoverable. However, there are so many
 *      possible places where it can occur that it's not worth documenting.
 *      Read the implementation.
 *   - PCB_CEACCES:
 *       Previous entry was a directory and opening it failed with "permission denied",
 *       or (Windows) getting the file type of the newly loaded entry failed.
 *       In the former case, you can call this function again with `skip`
 *       set to true to skip the inaccessible directory.
 *       In the latter case, calling this function again will yield the next entry.
 *   - PCB_CE2BIG:
 *       The loaded entry's filename was larger than the internal component limit.
 *       This error is returned only if `it` is in stream mode.
 *       If `it->current_filepath` is maintained, it contains that entry's name.
 * - PCB domain:
 *   - PCB_RESULT_TOCTOU:
 *       (1) Previous entry was a directory and opening it failed because it's
 *       either no longer a directory or was deleted;
 *       (2, POSIX) `it->flags` specify getting full file info, and either there was a
 *       mismatch with the type reported by `readdir(3)` and `stat(2)`, or
 *       the file stat(2)ed was deleted.
 *
 *       If (1), the entry's file type is updated to either
 *       symlink, unknown or none and no new entry is loaded.
 *       If (2, POSIX), and the file was deleted, the reported file type is "none"
 *       and full file info is not available;
 *       otherwise the reported file type is the most recent one
 *       and full file info is available if `it->flags` specify it.
 *
 * - WinAPI domain (Windows): see FindFirstFileW, FindNextFileW.
 * - POSIX domain (POSIX): see openat(2), fstatat(2), fdopendir(3).
 *
 * Unless mentioned otherwise, a particular error is recoverable: you can call
 * this function again for new entries.
 *
 * If an error occurs when entering a new directory and `it->current_filepath`
 * is maintained, the errored path is kept until the next call. This is so
 * you can log it, save or whatever.
 *
 * All applications must be prepared for the file type to be reported as "unknown".
 *
 * @thread-safety
 * (POSIX) On ancient libc implementations concurrent calls to `readdir(3)`
 * with different streams are not safe.
 * Unless you're targeting a very old system, this is not a problem.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_Iterator_next(
    PCB_FS_Iterator *it,
    bool skip
) PCB_Nonnull_Arg(1);
/**
 * @brief Returns current traversal depth, i.e. `it->stack.length`.
 * Use only if not in the mood to access internal structures.
 */
PCBAPI size_t PCBCALL PCB_FS_Iterator_depth(const PCB_FS_Iterator *it) PCB_Nonnull_Arg(1);
/**
 * @brief Reset `it` so it can be `reinit`ialized again.
 * No memory is deallocated, except for transient traversal state.
 */
PCBAPI void PCBCALL PCB_FS_Iterator_reset(PCB_FS_Iterator *it) PCB_Nonnull_Arg(1);
/**
 * @brief Reinitialize the `it`erator for traversal of a new `topdir`.
 * @return Same as `PCB_FS_Iterator_init`, but this function doesn't fail
 * with `PCB_CEINVAL (1)` or `PCB_CESTUB`.
 */
PCBAPI PCB_Status PCBCALL PCB_FS_Iterator_reinit(
    PCB_FS_Iterator *it,
    const PCB_FS_char *topdir
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Free any resources allocated in `it` during initialization and/or
 * traversal.
 *
 * After this call, `it` can be initialized again using `PCB_FS_Iterator_init`.
 */
PCBAPI void PCBCALL PCB_FS_Iterator_destroy(PCB_FS_Iterator *it);



/**
 * @brief Get the native handle to the process' standard input.
 */
PCBAPI PCB_File PCBCALL PCB_IO_get_stdin(void);
/**
 * @brief Get the native handle to the process' standard output.
 */
PCBAPI PCB_File PCBCALL PCB_IO_get_stdout(void);
/**
 * @brief Get the native handle to the process' standard error.
 */
PCBAPI PCB_File PCBCALL PCB_IO_get_stderr(void);
/**
 * @brief Create an anonymous pipe.
 * @param noninheritable opposite of `PCB_FILE_OPTION_INHERIT`.
 * Since pipes are usually created for IPC, it makes sense for them to be
 * inherited by default.
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, `PCB_STATUS_NATIVE_SYSTEM_API()` is returned.
 * Refer to pipe(2)+fcntl(2)/pipe2(2) & CreatePipe documentation for details.
 */
PCBAPI PCB_Status PCBCALL PCB_IO_pipe_new(PCB_Pipe *p, bool noninheritable) PCB_Nonnull_Arg(1);



//Why exactly is there no standard strlen for these...?
PCBAPI size_t PCBCALL PCB_strlen_char8 (const PCB_char8  *str) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI size_t PCBCALL PCB_strlen_char16(const PCB_char16 *str) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI size_t PCBCALL PCB_strlen_char32(const PCB_char32 *str) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI size_t PCBCALL PCB_strnlen_char8 (const PCB_char8  *str, size_t maxlen) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI size_t PCBCALL PCB_strnlen_char16(const PCB_char16 *str, size_t maxlen) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI size_t PCBCALL PCB_strnlen_char32(const PCB_char32 *str, size_t maxlen) PCB_Nonnull_Arg(1) PCB_PureFn;

PCBAPI int PCBCALL PCB_strcmp_char8 (const PCB_char8  *s1, const PCB_char8  *s2) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
PCBAPI int PCBCALL PCB_strcmp_char16(const PCB_char16 *s1, const PCB_char16 *s2) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
PCBAPI int PCBCALL PCB_strcmp_char32(const PCB_char32 *s1, const PCB_char32 *s2) PCB_Nonnull_Arg(1, 2) PCB_PureFn;

PCBAPI int PCBCALL PCB_strncmp_char8 (const PCB_char8  *s1, const PCB_char8  *s2, size_t n) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
PCBAPI int PCBCALL PCB_strncmp_char16(const PCB_char16 *s1, const PCB_char16 *s2, size_t n) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
PCBAPI int PCBCALL PCB_strncmp_char32(const PCB_char32 *s1, const PCB_char32 *s2, size_t n) PCB_Nonnull_Arg(1, 2) PCB_PureFn;


/**
 * @brief Frees `str`'s buffer and resets fields to 0.
 */
PCBAPI void PCBCALL PCB_String_destroy(PCB_String* PCB_restrict str) PCB_Nonnull_Arg(1);
#ifndef PCB_String_reset
/**
 * @brief Resets `str` to hold no string. Does nothing if `str->data == NULL`.
 */
#define PCB_String_reset(str) while((str)->data != NULL) { \
    (str)->data[(str)->length = 0] = '\0'; break; \
}
#endif //PCB_String_reset
/**
 * @brief Reserves `howMany` *additional* bytes in `str`.
 * @return whether the operation succeeded: fails on realloc failure.
 */
PCBAPI bool PCBCALL PCB_String_reserve(
    PCB_String* PCB_restrict str,
    const size_t howMany
) PCB_Nonnull_Arg(1);
/**
 * @brief Reserves bytes in `str` so that its capacity is at least `cap`.
 * @return whether the operation succeeded: fails on realloc failure.
 */
PCBAPI bool PCBCALL PCB_String_reserve_to(
    PCB_String* PCB_restrict str,
    const size_t cap
) PCB_Nonnull_Arg(1);
/**
 * @brief Resizes `str` to fit a string of `targetLength` length.
 * Truncates the string to `targetLength` if `targetLength < str->length`.
 * Does nothing if `targetLength == str->length`.
 * Behaves identically to `PCB_String_reserve_to` otherwise.
 * @return whether the operation succeeded: fails on realloc failure.
 */
PCBAPI bool PCBCALL PCB_String_resize(
    PCB_String* PCB_restrict str,
    const size_t targetLength
) PCB_Nonnull_Arg(1);
/**
 * @brief Appends `other` to `str`.
 *
 * Note: it is permitted that `other == str`.
 * @return whether the operation succeeded:
 * fails on realloc failure or if `other == NULL`.
 */
PCBAPI bool PCBCALL PCB_String_append(
    PCB_String* str,
    const PCB_String* other
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Appends `sv` to `str`. `sv` may be empty.
 *
 * Note: it is NOT permitted that `sv` is a view of `str` as it may be
 * invalidated by a realloc.
 * @return whether the operation succeeded: fails on realloc failure.
 */
PCBAPI bool PCBCALL PCB_String_append_sv(
    PCB_String* PCB_restrict str,
    PCB_StringView sv
) PCB_Nonnull_Arg(1);
/**
 * @brief Appends `cstr` to `str`.
 *
 * Note: it is NOT permitted that `cstr` overlaps with `str->data`, i.e. points to
 * a range [`str->data`, `str->data + str->length`) as it may be
 * invalidated by a realloc.
 * @return whether the operation succeeded:
 * fails on realloc failure or if `cstr == NULL` or the note above.
 */
PCBAPI bool PCBCALL PCB_String_append_cstr(
    PCB_String* PCB_restrict str,
    const char* PCB_maybe_restrict cstr
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Appends C-strings from `cstrs` to `str`.
 *
 * If all entries in `cstrs` are empty C-strings or if `cstrs` is empty,
 * nothing is appended.
 * NULL entries and entries that overlap with `str` (see above)
 * in `cstrs` are skipped.
 * @return number of entries in `cstrs` appended, -1 on error.
 */
PCBAPI PCB_ssize_t PCBCALL PCB_String_append_cstrs(
    PCB_String* PCB_restrict str,
    PCB_CStringsView cstrs
) PCB_Nonnull_Arg(1);
/**
 * @brief Appends variable number of C-strings to `str`.
 *
 * C-strings overlapping with `str->data` are skipped.
 *
 * The last argument MUST be `NULL`. Otherwise the behavior is undefined.
 * @return number of C-strings appended, 0 on error.
 */
PCBAPI PCB_ssize_t PCBCALL PCB_String_append_cstr_v(
    PCB_String* PCB_restrict str,
    ...
) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
/**
 * @brief Appends `c` to `str` `howManyTimes` times.
 * `c == '\0'` is treated as a no-op.
 * `howManyTimes == 0` is allowed: `str` will be null-terminated after the call.
 * @return whether the operation succeeded: can fail on realloc failure.
 */
PCBAPI bool PCBCALL PCB_String_append_chars(
    PCB_String* PCB_restrict str,
    const char c,
    const size_t howManyTimes
) PCB_Nonnull_Arg(1);
/**
 * @brief Appends a `printf`-like formatted string to `str`.
 *
 * Note: it is NOT permitted to append a formatted string to `str` based on
 * `str` itself, i.e.`fmt` cannot overlap with `[str->data, str->data + str->length`).
 *
 * This function is only available if PCB was compiled with stdio.h present.
 * Otherwise it does nothing and always returns `false`.
 *
 * @return whether the operation succeeded: can fail on realloc failure.
 */
PCBAPI bool PCBCALL PCB_String_appendf(
    PCB_String* PCB_restrict str,
    const char* PCB_maybe_restrict fmt,
    ...
) PCB_Printf_Format(2, 3) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Appends a `printf`-like formatted string to `str`, argument version.
 * @sa PCB_String_appendf
 */
PCBAPI bool PCBCALL PCB_String_appendfv(
    PCB_String* PCB_restrict str,
    const char* PCB_maybe_restrict fmt,
    va_list ap
) PCB_Printf_Format(2, 0) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Appends a Unicode `codepoint` to `str`.
 * @return whether the operation succeeded: fails on realloc failure or
 * if `codepoint` is invalid.
 */
PCBAPI bool PCBCALL PCB_String_append_codepoint(
    PCB_String* PCB_restrict str,
    uint32_t codepoint
) PCB_Nonnull_Arg(1);
/**
 * @brief Appends a UTF-32 sequence of `codepoints` to `str`.
 * @return number of codepoints appended, -1 on error
 */
PCBAPI PCB_ssize_t PCBCALL PCB_String_append_codepoints(
    PCB_String* PCB_restrict str,
    PCB_U32StringView codepoints
) PCB_Nonnull_Arg(1);
/**
 * @brief Inserts `other` into `str` at position `position`.
 * Inserting `str` into itself (`str == other`) is not allowed.
 * @return whether the operation succeeded:
 * fails on invalid arguments passed or if realloc failed.
 */
PCBAPI bool PCBCALL PCB_String_insert(
    PCB_String* PCB_maybe_restrict str,
    const PCB_String* PCB_maybe_restrict other,
    size_t position
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Inserts `sv` into `str` at position `position`
 *
 * Note: It is NOT permitted that `sv` overlaps with `str`, i.e. views a range
 * [`str->data`, `str->data + str->length`) as it may be invalidated by a realloc.
 * @return whether the operation succeeded.
 */
PCBAPI bool PCBCALL PCB_String_insert_sv(
    PCB_String* PCB_restrict str,
    PCB_StringView sv,
    size_t position
) PCB_Nonnull_Arg(1);
/**
 * @brief Inserts `cstr` into `str` at `position`.
 *
 * Note: it is NOT permitted that `cstr` overlaps with `str->data`, i.e. points to
 * a range [`str->data`, `str->data + str->length`) as it may be
 * invalidated by a realloc.
 * @return whether the operation succeeded: fails on
 * invalid arguments passed or if realloc failed.
 */
PCBAPI bool PCBCALL PCB_String_insert_cstr(
    PCB_String* PCB_restrict str,
    const char* PCB_maybe_restrict cstr,
    size_t position
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Inserts C-string from `cstrs` into `str` at position `position`.
 *
 * If all entries in `cstrs` are empty C-strings or if `cstrs` is empty,
 * nothing is appended.
 * NULL entries and entries that overlap with `str->data` (see above)
 * in `cstrs` are skipped.
 * @return number of entries in `cstrs` inserted, -1 on error.
 */
PCBAPI PCB_ssize_t PCBCALL PCB_String_insert_cstrs(
    PCB_String* PCB_restrict str,
    PCB_CStringsView cstrs,
    size_t position
) PCB_Nonnull_Arg(1);
/**
 * @brief Inserts variable number of C-strings into `str` at position `position`.
 * The last argument MUST be `NULL`.
 *
 * C-strings overlapping with `str->data` are skipped.
 *
 * @return number of entries in `cstrs` inserted, -1 on error.
 */
PCBAPI PCB_ssize_t PCBCALL PCB_String_insert_cstr_v(
    PCB_String* PCB_restrict str,
    size_t position,
    ...
) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
/**
 * @brief Inserts `c` into `str` at position `position` `howManyTimes` times.
 * Inserting '\0' is not allowed.
 * @return whether the operation succeeded:
 * fails on invalid arguments passed or if realloc failed.
 */
PCBAPI bool PCBCALL PCB_String_insert_chars(
    PCB_String* PCB_restrict str,
    const char c,
    size_t howManyTimes,
    size_t position
) PCB_Nonnull_Arg(1);
/**
 * @brief Inserts a `printf`-like formatted string into `str` at position `position`.
 *
 * Note: it is NOT permitted to insert a formatted string to `str` based on
 * `str` itself, i.e.`fmt` cannot overlap with `str->data`.
 *
 * This function is only available if the library was compiled with stdio.h present.
 * Otherwise it does nothing and always returns `false`.
 *
 * @return whether the operation succeeded:
 * fails on invalid arguments passed or if realloc failed.
 */
PCBAPI bool PCBCALL PCB_String_insertf(
    PCB_String* PCB_restrict str,
    const char* PCB_maybe_restrict fmt,
    size_t position,
    ...
) PCB_Printf_Format(2, 4) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Inserts a `printf`-like formatted string into `str` at position `position`,
 * argument version.
 * @sa PCB_String_insertf
 */
PCBAPI bool PCBCALL PCB_String_insertfv(
    PCB_String* PCB_restrict str,
    const char* PCB_maybe_restrict fmt,
    size_t position,
    va_list ap
) PCB_Printf_Format(2, 0) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Inserts a Unicode `codepoint` at position `position` into `str`.
 * Inserting 0 is not allowed.
 * @return whether the operation succeeded: fails on realloc failure or
 * if `codepoint` is invalid.
 */
PCBAPI bool PCBCALL PCB_String_insert_codepoint(
    PCB_String* PCB_restrict str,
    uint32_t codepoint,
    size_t position
) PCB_Nonnull_Arg(1);
/**
 * @brief Inserts a UTF-32 sequence of `codepoints` to `str` at position `position`.
 * @return number of codepoints inserted, -1 on error
 */
PCBAPI PCB_ssize_t PCBCALL PCB_String_insert_codepoints(
    PCB_String* PCB_restrict str,
    PCB_U32StringView codepoints,
    size_t position
) PCB_Nonnull_Arg(1);
/**
 * @brief Replaces characters in the range `[start, start + length)`
 * in `str` with `other`.
 *
 * If `other` is empty, the behavior is equivalent to `PCB_String_remove_range`.
 *
 * Note: It is NOT permitted that `other` overlaps with `str`, i.e. views a range
 * [`str->data`, `str->data + str->length`) as it may be invalidated by a realloc.
 * @return whether the operation succeded: fails on
 * invalid arguments passed or realloc failure
 */
PCBAPI bool PCBCALL PCB_String_replace_range(
    PCB_String* PCB_restrict str,
    size_t start,
    size_t length,
    PCB_StringView other
) PCB_Nonnull_Arg(1);
/**
 * @brief Replaces characters in the range `[start, start + length)`
 * in `str` with the character `c`.
 * Replacing with '\0' is not allowed.
 * @return whether the operation succeded: 
 */
PCBAPI bool PCBCALL PCB_String_replace_range_chars(
    PCB_String* PCB_restrict str,
    size_t start,
    size_t length,
    char c
) PCB_Nonnull_Arg(1);
/**
 * @brief Removes characters in the range `[start, start + length)`.
 * @return whether the operation succeded: can only fail on invalid range passed
 */
PCBAPI bool PCBCALL PCB_String_remove_range(
    PCB_String* PCB_restrict str,
    size_t start,
    size_t length
) PCB_Nonnull_Arg(1);
/**
 * @brief Makes `c` the last character in `str`.
 * If `c` is not the last character, it appends it.
 * Otherwise does nothing.
 * @return `false` if reallocation failed, `true` otherwise
 */
PCBAPI bool PCBCALL PCB_String_setSuffix_char(
    PCB_String* PCB_restrict str,
    const char c
) PCB_Nonnull_Arg(1);
/**
 * @brief Truncate `str` until `c` is found. If `c` is not found, `str` is *not*
 * truncated.
 * @return `true` if successfully truncated, `false` if `c` was not found
 */
PCBAPI bool PCBCALL PCB_String_truncate_until_char(
    PCB_String* PCB_restrict str,
    const char c
) PCB_Nonnull_Arg(1);
/**
 * @brief Clones `str`.
 * @return an initialized `PCB_String` structure or a zeroed out one on failure
 */
PCBAPI PCB_String PCBCALL PCB_String_clone(
    const PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Compares `a` and `b` lexicographically.
 * @return
 * 0 on equality or if `a` and `b` are invalid,
 *
 * a negative value if `a` < `b` or `b` is invalid,
 *
 * a positive value if `a` > `b` or `a` is invalid.
 */
PCBAPI int PCBCALL PCB_String_compare(
    const PCB_String* a,
    const PCB_String* b
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Compares `a` and `b`, case insensitive version*.
 * @return same as `PCB_String_compare`.
 *
 * * - the comparison is done as if `a` and `b` are ASCII strings and ignores
 * Unicode
 */
PCBAPI int PCBCALL PCB_String_compare_ci(
    const PCB_String* a,
    const PCB_String* b
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Compares `a` and `b` lexicographically, version with a C string.
 * @return same as `PCB_String_compare`.
 */
PCBAPI int PCBCALL PCB_String_compare_cstr(
    const PCB_String* PCB_restrict a,
    const char* PCB_restrict b
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Compares `a` and `b`, case insensitive version* with a C string.
 * @return same as `PCB_String_compare`.
 *
 * * - the comparison is done as if `a` and `b` are ASCII strings and ignores
 * Unicode
 */
PCBAPI int PCBCALL PCB_String_compare_cstr_ci(
    const PCB_String* PCB_restrict a,
    const char* PCB_restrict b
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Checks whether `a` and `b` are equal.
 * Faster than `PCB_String_compare` since it can shortcut on differing lengths.
 */
PCBAPI bool PCBCALL PCB_String_eq(
    const PCB_String* a,
    const PCB_String* b
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Checks if `str` starts with `other`.
 * If any of them are empty, returns false.
 * @return whether `str` starts with `other`
 */
PCBAPI bool PCBCALL PCB_String_startsWith(
    const PCB_String* str,
    const PCB_String* other
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Checks if `str` starts with `other`.
 * If `str` is empty, returns false.
 * @return whether `str` starts with `other`
 */
PCBAPI bool PCBCALL PCB_String_startsWith_cstr(
    const PCB_String* PCB_restrict str,
    const char* PCB_restrict other
) PCB_Nonnull_Arg(1, 2);
PCBAPI bool PCBCALL PCB_String_startsWith_sv(
    const PCB_String* PCB_restrict str,
    PCB_StringView other
) PCB_Nonnull_Arg(1);
/**
 * @brief Checks if `str` ends with `other`.
 * If any of them are empty, returns false.
 * @return whether `str` ends with `other`
 */
PCBAPI bool PCBCALL PCB_String_endsWith(
    const PCB_String* str,
    const PCB_String* other
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Checks if `str` ends with `other`.
 * If `str` is empty, returns false.
 * @return whether `str` ends with `other`
 */
PCBAPI bool PCBCALL PCB_String_endsWith_cstr(
    const PCB_String* PCB_restrict str,
    const char* PCB_restrict other
) PCB_Nonnull_Arg(1, 2);
PCBAPI bool PCBCALL PCB_String_endsWith_sv(
    const PCB_String* PCB_restrict str,
    PCB_StringView other
) PCB_Nonnull_Arg(1);
#ifndef PCB_String_isEmpty
#define PCB_String_isEmpty(str) ((str)->data == NULL || (str)->length == 0)
#endif //PCB_String_isEmpty
/**
 * @brief Converts `str` to uppercase.
 *
 * Note: ignores Unicode and locale.
 */
PCBAPI void PCBCALL PCB_String_toUpperCase(
    PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Converts `str` to lowercase.
 *
 * Note: ignores Unicode and locale.
 */
PCBAPI void PCBCALL PCB_String_toLowerCase(
    PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Converts a clone of `str` to uppercase.
 *
 * Note: ignores Unicode.
 * @return an initialized `PCB_String` structure or a zeroed out one on failure
 */
PCBAPI PCB_String PCBCALL PCB_String_toUpperCase_copy(
    const PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Converts a clone of `str` to lowercase.
 *
 * Note: ignores Unicode.
 * @return an initialized `PCB_String` structure or a zeroed out one on failure
 */
PCBAPI PCB_String PCBCALL PCB_String_toLowerCase_copy(
    const PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Pops the last character in `str`.
 * If `str` is empty, returns `\0` without modification.
 */
PCBAPI char PCBCALL PCB_String_pop(
    PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Pops `howMany` characters from `str` into `out`.
 * If `howMany > str->length`, `howMany` is clamped to `str->length`.
 * If `out` is NULL, characters are discarded.
 *
 * The caller must ensure that `out` can hold at least `howMany` `char`s.
 * `out` will not be null-terminated - it is the caller's responsibility to do so.
 *
 * Note: it is NOT permitted that `out` overlaps with `str->data`, i.e. points to
 * a range [`str->data`, `str->data + str->length`) as it may trigger undefined
 * behavior.
 * @return number of characters popped
 */
PCBAPI size_t PCBCALL PCB_String_pop_many(
    PCB_String* PCB_restrict str,
    size_t howMany,
    char* PCB_restrict out
) PCB_Nonnull_Arg(1);
/**
 * @brief Removes `other->length` characters from `str` if they match.
 * @return new length, 0 on error
 */
PCBAPI size_t PCBCALL PCB_String_removeSuffix(
    PCB_String* str,
    const PCB_String* other
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Removes leading whitespace characters from `str`.
 */
PCBAPI void PCBCALL PCB_String_trim_left(
    PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Removes trailing whitespace characters from `str`.
 */
PCBAPI void PCBCALL PCB_String_trim_right(
    PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);
/**
 * @brief Creates a new `PCB_String` from `sv`.
 * @return an initialized `PCB_String` structure or a zeroed out one on failure.
 */
PCBAPI PCB_String PCBCALL PCB_String_from_StringView(PCB_StringView sv);
/**
 * @brief Creates a new `PCB_String` from `cstrs` joined with `delimiter.
 * @return an initialized `PCB_String` structure or a zeroed out one on failure
 */
PCBAPI PCB_String PCBCALL PCB_String_from_CStrings(
    const PCB_CStrings* PCB_restrict cstrs,
    const char* PCB_restrict delimiter
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Removes leading and trailing whitespace characters from `str`.
 */
PCB_maybe_inline void PCBCALL PCB_String_trim(
    PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1);

/**
 * @brief Find `n`th occurence of a substring `sub` in `sv`.
 * `n` cannot be 0.
 * @return a sub`PCB_StringView` starting from the `n`th occurence of `sub`
 * up until the end of `sv`
 * or an empty one on invalid arguments or if `sub` was not found.
 *
 * To get everything past the `n`th occurence of `sub` (`s`), see
 * the implementation of `PCB_StringView_skipPast_sub_n`.
 *
 * NOTE: On x86(_64), `sv` and `sub` must not contain a '\0' in the middle.
 * The vectorized implementation uses `pcmpistrX` instruction, which is much
 * faster than the alternative `pcmpestrX`, but stops processing after
 * finding a null byte, so the result with a stray null byte in the middle
 * may or may not be correct.
 * We assume that the overwhelming majority of strings do not contain '\0' in
 * the middle for optimization.
 * If there is (or may be), for some reason, a null byte in the middle,
 * you should use `PCB_StringView_substr_n_basic` instead.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_substr_n(
    PCB_StringView sv,
    PCB_StringView sub,
    size_t n
);
/**
 * @brief Find `n`th occurence of a substring `sub` in `sv`, searched from the end.
 * `n` cannot be 0.
 * @return a sub`PCB_StringView` starting from the `n`th occurence of `sub`
 * up until the end of `sv`
 * or an empty one on invalid arguments or if `sub` was not found.
 *
 * To get everything up until the `n`th occurence of `sub` (`s`), construct
 * a `PCB_StringView` via `{sv.data, (size_t)(s.data - sv.data)}`.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_rsubstr_n(
    PCB_StringView sv,
    const PCB_StringView sub,
    size_t n
);
/**
 * @brief Splits `sv` by `delim` into string views pointing to it.
 * @return non-empty `PCB_StringViews` on success or an empty one on error.
 */
PCBAPI PCB_StringViews PCBCALL PCB_StringView_split(
    PCB_StringView sv,
    PCB_StringView delim
);
/**
 * @brief Splits `sv` by `delim` into substring copies.
 * @return non-empty `PCB_Strings` on success or an empty one on error.
 */
PCBAPI PCB_Strings PCBCALL PCB_StringView_split_copy(
    PCB_StringView sv,
    PCB_StringView delim
);
/**
 * @brief Splits `sv` by whitespace characters into string views pointing to it.
 * @return non-empty `PCB_StringViews` on success or an empty one on error.
 */
PCBAPI PCB_StringViews PCBCALL PCB_StringView_split_whitespace(
    PCB_StringView sv
);
/**
 * @brief Splits `sv` by whitespace characters into substring copies.
 * @return non-empty `PCB_Strings` on success or an empty one on error.
 */
PCBAPI PCB_Strings PCBCALL PCB_StringView_split_whitespace_copy(
    PCB_StringView sv
);
/**
 * @brief Find the `n`th occurence of any byte in `accept` inside `sv`.
 * @return a sub`PCB_StringView` with:
 *
 * - `data` pointing to the `n`th occurence of a byte in `sv`
 *   matching one of the bytes in `accept`,
 *
 * - `length` equal to `sv.length` - the amount of bytes skipped
 *
 * or an empty `PCB_StringView` if `sv` is empty or `accept` is empty or `n == 0`
 * or if no byte from `accept` was found in `sv`.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_findCharFrom_n(
    PCB_StringView sv,
    PCB_StringView accept,
    size_t n
);
/**
 * @brief Find the `n`th occurence of any byte NOT in `reject` inside `sv`.
 * @return a sub`PCB_StringView` with:
 *
 * - `data` pointing to the `n`th occurence of a byte in `sv`
 *   matching none of the bytes in `reject`,
 *
 * - `length` equal to `sv.length` - the amount of bytes skipped
 *
 * or an empty `PCB_StringView` if `sv` is empty or `accept` is empty or `n == 0`
 * or if no byte outside of `reject` was found in `sv`.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_findCharNotFrom_n(
    PCB_StringView sv,
    PCB_StringView reject,
    size_t n
);
/**
 * @brief Skip past bytes from `s` at the start of `sv`.
 * @return `sv` moved past `s` or an empty `PCB_StringView` if `sv` didn't
 * start with `s`.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_skipPast(
    PCB_StringView sv,
    PCB_StringView s
) PCB_PureFn;
/**
 * @brief Skips past leading whitespace characters from `sv`.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_trim_left(PCB_StringView sv);
/**
 * @brief Drops trailing whitespace characters from `sv`.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_trim_right(PCB_StringView sv);

PCBAPI bool PCBCALL PCB_StringView_startsWith(PCB_StringView sv, PCB_StringView other);
PCBAPI bool PCBCALL PCB_StringView_startsWith_cstr(PCB_StringView sv, const char* PCB_restrict other) PCB_Nonnull_Arg(2);
PCBAPI bool PCBCALL PCB_StringView_endsWith(PCB_StringView sv, PCB_StringView other);
PCBAPI bool PCBCALL PCB_StringView_endsWith_cstr(PCB_StringView sv, const char* PCB_restrict other) PCB_Nonnull_Arg(2);

/**
 * @brief Get the length of the Unicode codepoint in `sv` from byte (!)
 * at index `index`.
 *
 * ⚠️WARNING⚠️: THIS FUNCTION ONLY CHECKS THE FIRST BYTE; DO NOT USE IT TO
 * VERIFY THAT THE UNDERLYING SEQUENCE IS VALID,
 * USE `PCB_StringView_GetCodepoint` INSTEAD.
 *
 * @return value in range [1, 4*] or 0 if `sv.data[index]` is not a valid
 * first byte in UTF-8 encoding.
 * 0 is also returned if `sv` is empty or `index` goes out of bounds.
 * This is not the case with `PCB_StringView_GetCodepointLength_unchecked`.
 *
 * See RFC 2279/3629 for info about UTF-8 encoding.
 *
 * * - the full theoretical range of [1, 6] is available by #defining
 * `PCB_UTF8_FULL_RANGE`. It is disabled by default in compliance with RFC 3629
 * and is only available if `PCB_UNICODE_CONFORMANT` is not #defined.
 */
PCBAPI uint8_t PCBCALL PCB_StringView_GetCodepointLength(
    PCB_StringView sv,
    size_t index
) PCB_PureFn;
/**
 * @brief Get the length of the Unicode codepoint in `sv` from byte (!)
 * at index `index`.
 *
 * This function is unsafe; only use it when certain that `sv` and `index`
 * are correct. Otherwise the behavior is undefined. You've been warned.
 *
 * ⚠️WARNING⚠️: THIS FUNCTION ONLY CHECKS THE FIRST BYTE; DO NOT USE IT TO
 * VERIFY THAT THE UNDERLYING SEQUENCE IS VALID,
 * USE `PCB_StringView_GetCodepoint_unchecked` INSTEAD.
 *
 * @return same as `PCB_StringView_GetCodepointLength`.
 */
PCBAPI uint8_t PCBCALL PCB_StringView_GetCodepointLength_unchecked(
    PCB_StringView sv,
    size_t index
) PCB_PureFn;
/**
 * @brief Get the Unicode codepoint in `sv` from byte (!) at index `index`.
 * @return `PCB_Codepoint` structure with:
 * - `code` field in range [0, 0x10FFFF*] on success,
 *   -1  if `sv.data[index]` is a continuation byte,
 *   -2  if the sequence is unfinished,
 *   -3  if octets in the sequence would produce a codepoint out of range,
 *   -4  if a non-continuation byte was encountered while decoding a multi-octet codepoint,
 *   -5  if a surrogate was decoded (never returned under `PCB_UNICODE_CONFORMANT`),
 *   -6  if `sv.data[index]` is either `0xC0` or `0xC1`,
 *   -16 if `sv` is empty,
 *   -17 if `index` goes out of bounds,
 *   -18 if `sv.data + sv.length` or `sv.data + index + <decoded UTF-8 length>`
 *   would cause a pointer arithmetic overflow;
 * - `length` field describing how many bytes to skip until the next codepoint
 *   or 0 if `code <= -16` (on an error unrelated to UTF-8 decoding).
 *
 * See RFC 2279/3629 for info about UTF-8 encoding.
 *
 * * - the full theoretical range of [0, 0x7FFF FFFF] is available by #defining
 * `PCB_UTF8_FULL_RANGE`. It is disabled by default in compliance with RFC 3629
 * and is only available if `PCB_UNICODE_CONFORMANT` is not #defined.
 */
PCBAPI PCB_Codepoint PCBCALL PCB_StringView_GetCodepoint(
    PCB_StringView sv,
    size_t index
) PCB_PureFn;
/**
 * @brief Get the Unicode codepoint in `sv` from byte (!) at index `index`.
 *
 * This function is unsafe; only use it when absolutely certain that `sv` and `index`
 * are correct. Otherwise the behavior is undefined. You've been warned.
 * @return same as `PCB_StringView_GetCodepoint`, except the `length` field
 * is only 0 if `sv.data + index + <decoded UTF-8 length>` would cause an overflow.
 */
PCBAPI PCB_Codepoint PCBCALL PCB_StringView_GetCodepoint_unchecked(
    PCB_StringView sv,
    size_t index
) PCB_PureFn;

/**
 * Vectorized versions of certain `PCB_StringView_*` functions.
 * It is up to you to make sure that they're only called if the CPU supports the target ISA.
 * Appropiate checks are done internally by generic variants, so you
 * don't need to do so.
 * @sa PCB_cpuid
 */
#if PCB_ARCH_x86_64 || PCB_ARCH_x86
PCBAPI PCB_StringView PCBCALL PCB_StringView_substr_n_sse(PCB_StringView sv, PCB_StringView sub, size_t n) PCB_Target_ISA("sse4.2") PCB_PureFn;
PCBAPI PCB_StringView PCBCALL PCB_StringView_findCharFrom_n_sse(PCB_StringView sv, PCB_StringView accept, size_t n) PCB_Target_ISA("sse4.2") PCB_PureFn;
PCBAPI PCB_StringView PCBCALL PCB_StringView_findCharNotFrom_n_sse(PCB_StringView sv, PCB_StringView accept, size_t n) PCB_Target_ISA("sse4.2") PCB_PureFn;
#endif //x86(_64)
/**
 * Non-vectorized versions of the above functions.
 */
PCBAPI PCB_StringView PCBCALL PCB_StringView_substr_n_basic(PCB_StringView sv, PCB_StringView sub, size_t n) PCB_PureFn;
PCBAPI PCB_StringView PCBCALL PCB_StringView_findCharFrom_n_basic(PCB_StringView sv, PCB_StringView accept, size_t n) PCB_PureFn;
PCBAPI PCB_StringView PCBCALL PCB_StringView_findCharNotFrom_n_basic(PCB_StringView sv, PCB_StringView reject, size_t n) PCB_PureFn;

PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_from_String(
    const PCB_String* PCB_restrict str
) PCB_Nonnull_Arg(1) PCB_PureFn;
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_from_cstr(
    const char* PCB_restrict str
) PCB_Nonnull_Arg(1) PCB_PureFn;
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_from_parts(
    const char* PCB_restrict ptr,
    size_t length
) PCB_Nonnull_Arg(1) PCB_ConstFn;
/**
 * @brief Skip 1 byte in `sv`, unless empty.
 */
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_shift(PCB_StringView sv) PCB_PureFn;

PCB_maybe_inline bool PCBCALL PCB_String_replace_range_cstr(
    PCB_String* PCB_restrict str,
    size_t start,
    size_t length,
    const char* PCB_restrict cstr
) PCB_Nonnull_Arg(1, 4);

/**
 * The block below declares every combination of
 * "get either the 1st or `n`th substring from either a StringView
 * or a String, where the substring is either a String(View) or a C-string,
 * getting a view to it". They all eventually call `PCB_StringView_substr_n`.
 *
 * For example, "PCB_StringView_subcstr_n" ->
 * "find the `n`th substring, which is a C-string, inside a StringView and return a view to it",
 * while "PCB_String_substr" ->
 * "find the 1st substring, which is a String, inside a String and return a view to it".
 *
 * If you want an expandable copy of the string, use `PCB_String_from_StringView`.
 *
 * There are no functions that accept arguments 1) and 2) respectively for
 * `const PCB_String*`  & `PCB_StringView` or
 * `PCB_StringView`     & `const PCB_String*` or
 * `const char*`        & `PCB_StringView` or
 * `const char*`        & `const PCB_String*` or
 * return a `const char*`
 * since that'd require 32x more functions for a total
 * of a whopping 256 combinations, which is bogus. Deal with it yourself.
 */
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_substr   (PCB_StringView    sv,  PCB_StringView    sub);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_subcstr  (PCB_StringView    sv,  const char*       sub)           PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_subcstr_n(PCB_StringView    sv,  const char*       sub, size_t n) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_substr       (const PCB_String* str, const PCB_String* sub)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_subcstr      (const PCB_String* str, const char*       sub)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_substr_n     (const PCB_String* str, const PCB_String* sub, size_t n) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_subcstr_n    (const PCB_String* str, const char*       sub, size_t n) PCB_Nonnull_Arg(1, 2);
/* Similarly for PCB_StringView_rsubstr. */
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_rsubstr   (PCB_StringView    sv,  PCB_StringView    sub);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_rsubcstr  (PCB_StringView    sv,  const char*       sub)           PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_rsubcstr_n(PCB_StringView    sv,  const char*       sub, size_t n) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_rsubstr       (const PCB_String* str, const PCB_String* sub)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_rsubcstr      (const PCB_String* str, const char*       sub)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_rsubstr_n     (const PCB_String* str, const PCB_String* sub, size_t n) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_rsubcstr_n    (const PCB_String* str, const char*       sub, size_t n) PCB_Nonnull_Arg(1, 2);
/**
 * The same as above is done here for `PCB_StringView_split(_copy)`.
 * "PCB_String_split_copy" ->
 * "split String into Strings separated by a String",
 * "PCB_StringView_split_cstr" ->
 * "split StringView into StringViews separated by a C-string".
 * "PCB_StringView_split_char" ->
 * "split StringView into StringViews separated by a byte".
 */
PCB_maybe_inline PCB_StringViews PCBCALL PCB_StringView_split_cstr       (PCB_StringView    sv,  const char*       delim) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringViews PCBCALL PCB_StringView_split_char       (PCB_StringView    sv,  const char        delim);
PCB_maybe_inline PCB_StringViews PCBCALL PCB_String_split                (const PCB_String* str, const PCB_String* delim) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringViews PCBCALL PCB_String_split_cstr           (const PCB_String* str, const char*       delim) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringViews PCBCALL PCB_String_split_char           (const PCB_String* str, const char        delim);
PCB_maybe_inline PCB_StringViews PCBCALL PCB_String_split_whitespace     (const PCB_String* str)                          PCB_Nonnull_Arg(1);
PCB_maybe_inline PCB_Strings     PCBCALL PCB_StringView_split_cstr_copy  (PCB_StringView    sv,  const char*       delim) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_Strings     PCBCALL PCB_StringView_split_char_copy  (PCB_StringView    sv,  const char        delim);
PCB_maybe_inline PCB_Strings     PCBCALL PCB_String_split_copy           (const PCB_String* str, const PCB_String* delim) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_Strings     PCBCALL PCB_String_split_cstr_copy      (const PCB_String* str, const char*       delim) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_Strings     PCBCALL PCB_String_split_char_copy      (const PCB_String* str, const char        delim) PCB_Nonnull_Arg(1);
PCB_maybe_inline PCB_Strings     PCBCALL PCB_String_split_whitespace_copy(const PCB_String* str)                          PCB_Nonnull_Arg(1);
/* Similarly for `PCB_StringView_findCharFrom_n`. */
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_findCharFrom          (PCB_StringView    sv,  PCB_StringView    accept);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_findCharFrom_cstr     (PCB_StringView    sv,  const char*       accept)           PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_findCharFrom_cstr_n   (PCB_StringView    sv,  const char*       accept, size_t n) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharFrom              (const PCB_String* str, const PCB_String* accept)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharFrom_n            (const PCB_String* str, const PCB_String* accept, size_t n) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharFrom_cstr         (const PCB_String* str, const char*       accept)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharFrom_cstr_n       (const PCB_String* str, const char*       accept, size_t n) PCB_Nonnull_Arg(1, 2);
/* Similarly for `PCB_StringView PCBCALL_findCharNotFrom_n`. */
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_findCharNotFrom       (PCB_StringView    sv,  PCB_StringView    accept);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_findCharNotFrom_cstr  (PCB_StringView    sv,  const char*       accept)           PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_findCharNotFrom_cstr_n(PCB_StringView    sv,  const char*       accept, size_t n) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharNotFrom           (const PCB_String* str, const PCB_String* accept)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharNotFrom_n         (const PCB_String* str, const PCB_String* accept, size_t n) PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharNotFrom_cstr      (const PCB_String* str, const char*       accept)           PCB_Nonnull_Arg(1, 2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_String_findCharNotFrom_cstr_n    (const PCB_String* str, const char*       accept, size_t n) PCB_Nonnull_Arg(1, 2);

//@sa `PCB_StringView_skipPast`.
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_cstr(PCB_StringView sv, const char* s) PCB_Nonnull_Arg(2);
/**
 * @brief Skip past the `n`th occurence of a `sub`string in `sv`.
 * @return whether stuff was skipped.
 *
 * This is a convenience wrapper for `PCB_StringView_substr_n` + pointer arithmetic.
 * You can infer what other functions here do.
 */
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_sub_n    (PCB_StringView sv, PCB_StringView sub, size_t n);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_sub      (PCB_StringView sv, PCB_StringView sub);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_subcstr  (PCB_StringView sv, const char*    sub) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_subcstr_n(PCB_StringView sv, const char*    sub, size_t n) PCB_Nonnull_Arg(2);

//Convenience aliases for consistency.
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharFrom       (PCB_StringView sv, PCB_StringView accept);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharFrom_n     (PCB_StringView sv, PCB_StringView accept, size_t n);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharFrom_cstr  (PCB_StringView sv, const char*    accept) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharFrom_cstr_n(PCB_StringView sv, const char*    accept, size_t n) PCB_Nonnull_Arg(2);

PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharNotFrom       (PCB_StringView sv, PCB_StringView accept);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharNotFrom_n     (PCB_StringView sv, PCB_StringView accept, size_t n);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharNotFrom_cstr  (PCB_StringView sv, const char*    accept) PCB_Nonnull_Arg(2);
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_anyCharNotFrom_cstr_n(PCB_StringView sv, const char*    accept, size_t n) PCB_Nonnull_Arg(2);

PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_skipPast_whitespace(PCB_StringView sv);

/**
 * @brief Shrinks `sv` to not include leading and trailing whitespace characters.
 */
PCB_maybe_inline PCB_StringView PCBCALL PCB_StringView_trim(PCB_StringView sv);


/**
 * `PCB_String` is only 1 of 5 string types exported. The interface for
 * the remaining 4 is almost identical.
 * Refer to `PCB_String_*` variants for behavior.
 */
PCBAPI void    PCBCALL PCB_WString_destroy(PCB_WString* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_WString_reserve(PCB_WString* PCB_restrict str, const size_t howMany) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_WString_reserve_to(PCB_WString* PCB_restrict str, const size_t cap) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_WString_resize(PCB_WString* PCB_restrict str, const size_t targetLength) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_WString_append(PCB_WString* str, const PCB_WString* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_WString_append_sv(PCB_WString* PCB_restrict str, PCB_WStringView sv) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_WString_append_cstr(PCB_WString* PCB_restrict str, const wchar_t* PCB_maybe_restrict cstr) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_WString_append_cstrs(PCB_WString* PCB_restrict str, PCB_WCStringsView cstrs) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_WString_append_cstr_v(PCB_WString* PCB_restrict str, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool    PCBCALL PCB_WString_append_chars(PCB_WString* PCB_restrict str, const wchar_t c, const size_t howManyTimes) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_append_codepoint(PCB_WString* PCB_restrict str, uint32_t codepoint) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_insert(PCB_WString* PCB_maybe_restrict str, const PCB_WString* PCB_maybe_restrict other, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI bool PCBCALL PCB_WString_insert_sv(PCB_WString* PCB_restrict str, PCB_WStringView sv, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_insert_cstr(PCB_WString* PCB_restrict str, const wchar_t* PCB_maybe_restrict cstr, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_WString_insert_cstrs(PCB_WString* PCB_restrict str, PCB_WCStringsView cstrs, size_t position) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_WString_insert_cstr_v(PCB_WString* PCB_restrict str, size_t position, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool PCBCALL PCB_WString_insert_chars(PCB_WString* PCB_restrict str, const wchar_t c, size_t howManyTimes, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_insert_codepoint(PCB_WString* PCB_restrict str, uint32_t codepoint, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_replace_range(PCB_WString* PCB_restrict str, size_t start, size_t length, PCB_WStringView other) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_replace_range_chars(PCB_WString* PCB_restrict str, size_t start, size_t length, const wchar_t c) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_remove_range(PCB_WString* PCB_restrict str, size_t start, size_t length) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_setSuffix_char(PCB_WString* PCB_restrict str, const wchar_t c) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_truncate_until_char(PCB_WString* PCB_restrict str, const wchar_t c) PCB_Nonnull_Arg(1);
PCBAPI PCB_WString PCBCALL PCB_WString_clone(const PCB_WString* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_eq(const PCB_WString* a, const PCB_WString* b) PCB_Nonnull_Arg(1, 2);
PCBAPI bool PCBCALL PCB_WString_startsWith(const PCB_WString* str, const PCB_WString* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool PCBCALL PCB_WString_startsWith_cstr(const PCB_WString* PCB_restrict str, const wchar_t* PCB_restrict other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool PCBCALL PCB_WString_startsWith_sv(const PCB_WString* PCB_restrict str, const PCB_WStringView other) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_endsWith(const PCB_WString* str, const PCB_WString* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool PCBCALL PCB_WString_endsWith_cstr(const PCB_WString* PCB_restrict str, const wchar_t* PCB_restrict other) PCB_Nonnull_Arg(1);
PCBAPI bool PCBCALL PCB_WString_endsWith_sv(const PCB_WString* str, PCB_WStringView other) PCB_Nonnull_Arg(1);
PCBAPI wchar_t PCBCALL PCB_WString_pop(PCB_WString* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI size_t PCBCALL PCB_WString_pop_many(PCB_WString* PCB_restrict str, size_t howMany, wchar_t* PCB_restrict out) PCB_Nonnull_Arg(1);

PCBAPI bool PCBCALL PCB_WStringView_startsWith(PCB_WStringView sv, PCB_WStringView other);
PCBAPI bool PCBCALL PCB_WStringView_startsWith_cstr(PCB_WStringView sv, const wchar_t* PCB_restrict other) PCB_Nonnull_Arg(2);
PCBAPI bool PCBCALL PCB_WStringView_endsWith(PCB_WStringView sv, PCB_WStringView other);
PCBAPI bool PCBCALL PCB_WStringView_endsWith_cstr(PCB_WStringView sv, const wchar_t* PCB_restrict other) PCB_Nonnull_Arg(2);
//See `PCB_U(16|32)String_GetCodepoint`.
PCBAPI PCB_Codepoint PCBCALL PCB_WStringView_GetCodepoint(PCB_WStringView sv, size_t index) PCB_PureFn;
//See `PCB_U(16|32)String_GetCodepoint_unchecked`.
PCBAPI PCB_Codepoint PCBCALL PCB_WStringView_GetCodepoint_unchecked(PCB_WStringView sv, size_t index) PCB_PureFn;
PCB_maybe_inline PCB_WStringView PCBCALL PCB_WStringView_from_cstr(const wchar_t* PCB_restrict str) PCB_Nonnull_Arg(1) PCB_PureFn;
PCB_maybe_inline PCB_WStringView PCBCALL PCB_WStringView_from_parts(const wchar_t* PCB_restrict ptr, size_t length) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI PCB_WStringView PCBCALL PCB_WStringView_findCharFrom_n_basic(PCB_WStringView sv, PCB_WStringView accept, size_t n);
PCBAPI PCB_WStringView PCBCALL PCB_WStringView_findCharFrom_n(PCB_WStringView sv, PCB_WStringView accept, size_t n);
//----------------------------------------------------------------------------
PCBAPI void    PCBCALL PCB_U8String_destroy(PCB_U8String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_reserve(PCB_U8String* PCB_restrict str, const size_t howMany) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_reserve_to(PCB_U8String* PCB_restrict str, const size_t cap) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_resize(PCB_U8String* PCB_restrict str, const size_t targetLength) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_append(PCB_U8String* str, const PCB_U8String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U8String_append_sv(PCB_U8String* PCB_restrict str, PCB_U8StringView sv) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_append_cstr(PCB_U8String* PCB_restrict str, const PCB_char8* PCB_maybe_restrict cstr) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_U8String_append_cstrs(PCB_U8String* PCB_restrict str, PCB_U8CStringsView cstrs) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_U8String_append_cstr_v(PCB_U8String* PCB_restrict str, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool    PCBCALL PCB_U8String_append_chars(PCB_U8String* PCB_restrict str, const PCB_char8 c, const size_t howManyTimes) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_append_codepoint(PCB_U8String* PCB_restrict str, uint32_t codepoint) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_insert(PCB_U8String* PCB_maybe_restrict str, const PCB_U8String* PCB_maybe_restrict other, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U8String_insert_sv(PCB_U8String* PCB_restrict str, PCB_U8StringView sv, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_insert_cstr(PCB_U8String* PCB_restrict str, const PCB_char8* PCB_maybe_restrict cstr, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_U8String_insert_cstrs(PCB_U8String* PCB_restrict str, PCB_U8CStringsView cstrs, size_t position) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_U8String_insert_cstr_v(PCB_U8String* PCB_restrict str, size_t position, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool    PCBCALL PCB_U8String_insert_chars(PCB_U8String* PCB_restrict str, const PCB_char8 c, size_t howManyTimes, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_insert_codepoint(PCB_U8String* PCB_restrict str, uint32_t codepoint, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_replace_range(PCB_U8String* PCB_restrict str, size_t start, size_t length, PCB_U8StringView other) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_replace_range_chars(PCB_U8String* PCB_restrict str, size_t start, size_t length, const PCB_char8 c) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_remove_range(PCB_U8String* PCB_restrict str, size_t start, size_t length) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_setSuffix_char(PCB_U8String* PCB_restrict str, const PCB_char8 c) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_truncate_until_char(PCB_U8String* PCB_restrict str, const PCB_char8 c) PCB_Nonnull_Arg(1);
PCBAPI PCB_U8String PCBCALL PCB_U8String_clone(const PCB_U8String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_eq(const PCB_U8String* a, const PCB_U8String* b) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U8String_startsWith(const PCB_U8String* str, const PCB_U8String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U8String_startsWith_cstr(const PCB_U8String* PCB_restrict str, const PCB_char8* PCB_restrict other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U8String_startsWith_sv(const PCB_U8String* PCB_restrict str, const PCB_U8StringView other) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U8String_endsWith(const PCB_U8String* str, const PCB_U8String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U8String_endsWith_cstr(const PCB_U8String* PCB_restrict str, const PCB_char8* PCB_restrict other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U8String_endsWith_sv(const PCB_U8String* str, PCB_U8StringView other) PCB_Nonnull_Arg(1);
PCBAPI PCB_char8 PCBCALL PCB_U8String_pop(PCB_U8String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI size_t  PCBCALL PCB_U8String_pop_many(PCB_U8String* PCB_restrict str, size_t howMany, PCB_char8* PCB_restrict out) PCB_Nonnull_Arg(1);

PCBAPI bool PCBCALL PCB_U8StringView_startsWith(PCB_U8StringView sv, PCB_U8StringView other);
PCBAPI bool PCBCALL PCB_U8StringView_startsWith_cstr(PCB_U8StringView sv, const PCB_char8* PCB_restrict other) PCB_Nonnull_Arg(2);
PCBAPI bool PCBCALL PCB_U8StringView_endsWith(PCB_U8StringView sv, PCB_U8StringView other);
PCBAPI bool PCBCALL PCB_U8StringView_endsWith_cstr(PCB_U8StringView sv, const PCB_char8* PCB_restrict other) PCB_Nonnull_Arg(2);
//See `PCB_String_GetCodepoint`.
PCBAPI PCB_Codepoint PCBCALL PCB_U8StringView_GetCodepoint(PCB_U8StringView sv, size_t index) PCB_PureFn;
//See `PCB_String_GetCodepoint_unchecked`.
PCBAPI PCB_Codepoint PCBCALL PCB_U8StringView_GetCodepoint_unchecked(PCB_U8StringView sv, size_t index) PCB_PureFn;
PCB_maybe_inline PCB_U8StringView PCBCALL PCB_U8StringView_from_cstr(const PCB_char8* PCB_restrict str) PCB_Nonnull_Arg(1) PCB_PureFn;
PCB_maybe_inline PCB_U8StringView PCBCALL PCB_U8StringView_from_parts(const PCB_char8* PCB_restrict ptr, size_t length) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI PCB_U8StringView PCBCALL PCB_U8StringView_findCharFrom_n_basic(PCB_U8StringView sv, PCB_U8StringView accept, size_t n);
PCBAPI PCB_U8StringView PCBCALL PCB_U8StringView_findCharFrom_n(PCB_U8StringView sv, PCB_U8StringView accept, size_t n);
//----------------------------------------------------------------------------
PCBAPI void    PCBCALL PCB_U16String_destroy(PCB_U16String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_reserve(PCB_U16String* PCB_restrict str, const size_t howMany) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_reserve_to(PCB_U16String* PCB_restrict str, const size_t cap) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_resize(PCB_U16String* PCB_restrict str, const size_t targetLength) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_append(PCB_U16String* str, const PCB_U16String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U16String_append_sv(PCB_U16String* PCB_restrict str, PCB_U16StringView sv) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_append_cstr(PCB_U16String* PCB_restrict str, const PCB_char16* PCB_maybe_restrict cstr) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_U16String_append_cstrs(PCB_U16String* PCB_restrict str, PCB_U16CStringsView cstrs) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_U16String_append_cstr_v(PCB_U16String* PCB_restrict str, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool    PCBCALL PCB_U16String_append_chars(PCB_U16String* PCB_restrict str, const PCB_char16 c, const size_t howManyTimes) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_append_codepoint(PCB_U16String* PCB_restrict str, uint32_t codepoint) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_insert(PCB_U16String* PCB_maybe_restrict str, const PCB_U16String* PCB_maybe_restrict other, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U16String_insert_sv(PCB_U16String* PCB_restrict str, PCB_U16StringView sv, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_insert_cstr(PCB_U16String* PCB_restrict str, const PCB_char16* PCB_maybe_restrict cstr, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_U16String_insert_cstrs(PCB_U16String* PCB_restrict str, PCB_U16CStringsView cstrs, size_t position) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_U16String_insert_cstr_v(PCB_U16String* PCB_restrict str, size_t position, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool    PCBCALL PCB_U16String_insert_chars(PCB_U16String* PCB_restrict str, const PCB_char16 c, size_t howManyTimes, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_insert_codepoint(PCB_U16String* PCB_restrict str, uint32_t codepoint, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_replace_range(PCB_U16String* PCB_restrict str, size_t start, size_t length, PCB_U16StringView other) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_replace_range_chars(PCB_U16String* PCB_restrict str, size_t start, size_t length, const PCB_char16 c) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_remove_range(PCB_U16String* PCB_restrict str, size_t start, size_t length) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_setSuffix_char(PCB_U16String* PCB_restrict str, const PCB_char16 c) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_truncate_until_char(PCB_U16String* PCB_restrict str, const PCB_char16 c) PCB_Nonnull_Arg(1);
PCBAPI PCB_U16String PCBCALL PCB_U16String_clone(const PCB_U16String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_eq(const PCB_U16String* a, const PCB_U16String* b) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U16String_startsWith(const PCB_U16String* str, const PCB_U16String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U16String_startsWith_cstr(const PCB_U16String* PCB_restrict str, const PCB_char16* PCB_restrict other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U16String_startsWith_sv(const PCB_U16String* PCB_restrict str, const PCB_U16StringView other) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U16String_endsWith(const PCB_U16String* str, const PCB_U16String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U16String_endsWith_cstr(const PCB_U16String* PCB_restrict str, const PCB_char16* PCB_restrict other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U16String_endsWith_sv(const PCB_U16String* str, PCB_U16StringView other) PCB_Nonnull_Arg(1);
PCBAPI PCB_char16 PCBCALL PCB_U16String_pop(PCB_U16String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI size_t  PCBCALL PCB_U16String_pop_many(PCB_U16String* PCB_restrict str, size_t howMany, PCB_char16* PCB_restrict out) PCB_Nonnull_Arg(1);

PCBAPI bool PCBCALL PCB_U16StringView_startsWith(PCB_U16StringView sv, PCB_U16StringView other);
PCBAPI bool PCBCALL PCB_U16StringView_startsWith_cstr(PCB_U16StringView sv, const PCB_char16* PCB_restrict other) PCB_Nonnull_Arg(2);
PCBAPI bool PCBCALL PCB_U16StringView_endsWith(PCB_U16StringView sv, PCB_U16StringView other);
PCBAPI bool PCBCALL PCB_U16StringView_endsWith_cstr(PCB_U16StringView sv, const PCB_char16* PCB_restrict other) PCB_Nonnull_Arg(2);
/**
 * @brief Get the Unicode codepoint in `sv` from character at index `index`.
 * @return `PCB_Codepoint` structure with:
 * - `code` field in range [0, 0x10FFFF] on success,
 *   -1  if `sv.data[index]` is a low surrogate,
 *   -2  if the sequence is unfinished,
 *   -3  if `sv.data[index]`   is     a high surrogate,
 *      but `sv.data[index+1]` is not a low surrogate,
 *   -16 if `sv` is empty,
 *   -17 if `index` goes out of bounds,
 *   -18 if `sv.data + sv.length` or `sv.data + index + <decoded UTF-16 length>`
 *   would cause a pointer arithmetic overflow;
 * - `length` field describing how many characters to skip until the next codepoint
 *   or 0 if `code <= -16` (on an error unrelated to UTF-16 decoding).
 */
PCBAPI PCB_Codepoint PCBCALL PCB_U16StringView_GetCodepoint(
    PCB_U16StringView sv,
    size_t index
) PCB_PureFn;
/**
 * @brief Get the Unicode codepoint in `sv` from character at index `index`.
 *
 * This function is unsafe; only use it when absolutely certain that `sv` and `index`
 * are correct. Otherwise the behavior is undefined. You've been warned.
 * @return same as `PCB_U16StringView_GetCodepoint`, except the `length` field
 * is never 0.
 */
PCBAPI PCB_Codepoint PCBCALL PCB_U16StringView_GetCodepoint_unchecked(
    PCB_U16StringView sv,
    size_t index
) PCB_PureFn;
PCB_maybe_inline PCB_U16StringView PCBCALL PCB_U16StringView_from_cstr(const PCB_char16* PCB_restrict str) PCB_Nonnull_Arg(1) PCB_PureFn;
PCB_maybe_inline PCB_U16StringView PCBCALL PCB_U16StringView_from_parts(const PCB_char16* PCB_restrict ptr, size_t length) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI PCB_U16StringView PCBCALL PCB_U16StringView_findCharFrom_n_basic(PCB_U16StringView sv, PCB_U16StringView accept, size_t n);
PCBAPI PCB_U16StringView PCBCALL PCB_U16StringView_findCharFrom_n(PCB_U16StringView sv, PCB_U16StringView accept, size_t n);
//----------------------------------------------------------------------------
PCBAPI void    PCBCALL PCB_U32String_destroy(PCB_U32String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_reserve(PCB_U32String* PCB_restrict str, const size_t howMany) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_reserve_to(PCB_U32String* PCB_restrict str, const size_t cap) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_resize(PCB_U32String* PCB_restrict str, const size_t targetLength) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_append(PCB_U32String* str, const PCB_U32String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U32String_append_sv(PCB_U32String* PCB_restrict str, PCB_U32StringView sv) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_append_cstr(PCB_U32String* PCB_restrict str, const PCB_char32* PCB_maybe_restrict cstr) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_U32String_append_cstrs(PCB_U32String* PCB_restrict str, PCB_U32CStringsView cstrs) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_U32String_append_cstr_v(PCB_U32String* PCB_restrict str, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool    PCBCALL PCB_U32String_append_chars(PCB_U32String* PCB_restrict str, const PCB_char32 c, const size_t howManyTimes) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_append_codepoint(PCB_U32String* PCB_restrict str, uint32_t codepoint) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_insert(PCB_U32String* PCB_maybe_restrict str, const PCB_U32String* PCB_maybe_restrict other, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U32String_insert_sv(PCB_U32String* PCB_restrict str, PCB_U32StringView sv, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_insert_cstr(PCB_U32String* PCB_restrict str, const PCB_char32* PCB_maybe_restrict cstr, size_t position) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_ssize_t PCBCALL PCB_U32String_insert_cstrs(PCB_U32String* PCB_restrict str, PCB_U32CStringsView cstrs, size_t position) PCB_Nonnull_Arg(1);
PCBAPI PCB_ssize_t PCBCALL PCB_U32String_insert_cstr_v(PCB_U32String* PCB_restrict str, size_t position, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI bool    PCBCALL PCB_U32String_insert_chars(PCB_U32String* PCB_restrict str, const PCB_char32 c, size_t howManyTimes, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_insert_codepoint(PCB_U32String* PCB_restrict str, uint32_t codepoint, size_t position) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_replace_range(PCB_U32String* PCB_restrict str, size_t start, size_t length, PCB_U32StringView other) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_replace_range_chars(PCB_U32String* PCB_restrict str, size_t start, size_t length, const PCB_char32 c) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_remove_range(PCB_U32String* PCB_restrict str, size_t start, size_t length) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_setSuffix_char(PCB_U32String* PCB_restrict str, const PCB_char32 c) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_truncate_until_char(PCB_U32String* PCB_restrict str, const PCB_char32 c) PCB_Nonnull_Arg(1);
PCBAPI PCB_U32String PCBCALL PCB_U32String_clone(const PCB_U32String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_eq(const PCB_U32String* a, const PCB_U32String* b) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U32String_startsWith(const PCB_U32String* str, const PCB_U32String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U32String_startsWith_cstr(const PCB_U32String* PCB_restrict str, const PCB_char32* PCB_restrict other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U32String_startsWith_sv(const PCB_U32String* PCB_restrict str, const PCB_U32StringView other) PCB_Nonnull_Arg(1);
PCBAPI bool    PCBCALL PCB_U32String_endsWith(const PCB_U32String* str, const PCB_U32String* other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U32String_endsWith_cstr(const PCB_U32String* PCB_restrict str, const PCB_char32* PCB_restrict other) PCB_Nonnull_Arg(1, 2);
PCBAPI bool    PCBCALL PCB_U32String_endsWith_sv(const PCB_U32String* str, PCB_U32StringView other) PCB_Nonnull_Arg(1);
PCBAPI PCB_char32 PCBCALL PCB_U32String_pop(PCB_U32String* PCB_restrict str) PCB_Nonnull_Arg(1);
PCBAPI size_t  PCBCALL PCB_U32String_pop_many(PCB_U32String* PCB_restrict str, size_t howMany, PCB_char32* PCB_restrict out) PCB_Nonnull_Arg(1);

PCBAPI bool PCBCALL PCB_U32StringView_startsWith(PCB_U32StringView sv, PCB_U32StringView other);
PCBAPI bool PCBCALL PCB_U32StringView_startsWith_cstr(PCB_U32StringView sv, const PCB_char32* PCB_restrict other) PCB_Nonnull_Arg(2);
PCBAPI bool PCBCALL PCB_U32StringView_endsWith(PCB_U32StringView sv, PCB_U32StringView other);
PCBAPI bool PCBCALL PCB_U32StringView_endsWith_cstr(PCB_U32StringView sv, const PCB_char32* PCB_restrict other) PCB_Nonnull_Arg(2);
//Provided for API consistency.
PCBAPI PCB_Codepoint PCBCALL PCB_U32StringView_GetCodepoint(PCB_U32StringView sv, size_t index) PCB_PureFn;
PCBAPI PCB_Codepoint PCBCALL PCB_U32StringView_GetCodepoint_unchecked(PCB_U32StringView sv, size_t index) PCB_PureFn;
PCB_maybe_inline PCB_U32StringView PCBCALL PCB_U32StringView_from_cstr(const PCB_char32* PCB_restrict str) PCB_Nonnull_Arg(1) PCB_PureFn;
PCB_maybe_inline PCB_U32StringView PCBCALL PCB_U32StringView_from_parts(const PCB_char32* PCB_restrict ptr, size_t length) PCB_Nonnull_Arg(1) PCB_PureFn;
PCBAPI PCB_U32StringView PCBCALL PCB_U32StringView_findCharFrom_n_basic(PCB_U32StringView sv, PCB_U32StringView accept, size_t n);
PCBAPI PCB_U32StringView PCBCALL PCB_U32StringView_findCharFrom_n(PCB_U32StringView sv, PCB_U32StringView accept, size_t n);
//----------------------------------------------------------------------------

/**
 * @brief Check if `codepoint` is a valid Unicode character.
 */
PCBAPI bool PCBCALL PCB_IsValidUnicode(uint32_t codepoint) PCB_ConstFn;
/**
 * @brief Get the UTF-8 length of the Unicode `codepoint`.
 *
 * This function is unsafe; only use it when certain that `codepoint` is a
 * valid Unicode character. Otherwise the behavior is undefined.
 * You've been warned.
 * @return value in range [1, 4*].
 *
 * * - the full theoretical range of [1, 6] is available by #defining
 * `PCB_UTF8_FULL_RANGE`. It is disabled by default in compliance with RFC 3629.
 */
PCBAPI uint8_t PCBCALL PCB_GetUTF8Length_unchecked(uint32_t codepoint) PCB_ConstFn;
/**
 * @brief Get the UTF-8 length of the Unicode `codepoint`.
 * @return value in range [1, 4*] or 0 if `codepoint` is invalid.
 *
 * * - the full theoretical range of [1, 6] is available by #defining
 * `PCB_UTF8_FULL_RANGE`. It is disabled by default in compliance with RFC 3629.
 */
PCBAPI uint8_t PCBCALL PCB_GetUTF8Length(uint32_t codepoint) PCB_ConstFn;
/**
 * @brief Get the UTF-16 length of the Unicode `codepoint`.
 *
 * This function is unsafe; only use it when certain that `codepoint` is a
 * valid Unicode character. Otherwise the behavior is undefined.
 * You've been warned.
 * @return value in range [1, 2].
 */
PCBAPI uint8_t PCBCALL PCB_GetUTF16Length_unchecked(uint32_t codepoint) PCB_ConstFn;
/**
 * @brief Get the UTF-16 length of the Unicode `codepoint`.
 * @return value in range [1, 2] or 0 if `codepoint` is invalid.
 */
PCBAPI uint8_t PCBCALL PCB_GetUTF16Length(uint32_t codepoint) PCB_ConstFn;
//For API consistency.
PCBAPI uint8_t PCBCALL PCB_GetUTF32Length_unchecked(uint32_t codepoint) PCB_ConstFn;
PCBAPI uint8_t PCBCALL PCB_GetUTF32Length(uint32_t codepoint) PCB_ConstFn;
/**
 * @brief Store UTF-8-encoded `codepoint` in `buf`.
 *
 * This function is unsafe; only use it when certain that `buf` can hold
 * `codepoint` and that `codepoint` is within representable range.
 * Otherwise the behavior is undefined. You've been warned.
 * @return position after the encoded codepoint
 */
PCBAPI PCB_char8* PCBCALL PCB_StoreUTF8Codepoint(
    PCB_char8* buf,
    uint32_t codepoint
) PCB_Nonnull_Arg(1) PCB_Nonnull_Return;
/**
 * @brief Store UTF-16-encoded `codepoint` in `buf`.
 *
 * This function uses native endianness. It is the user's responsibility to
 * convert any outgoing UTF-16 to appropiate endianness and/or prepending
 * the octet stream with a BOM.
 *
 * This function is unsafe; only use it when certain that `buf` can hold
 * `codepoint` and that `codepoint` is within representable range.
 * Otherwise the behavior is undefined. You've been warned.
 * @return position after the encoded codepoint
 */
PCBAPI PCB_char16* PCBCALL PCB_StoreUTF16Codepoint(
    PCB_char16* buf,
    uint32_t codepoint
) PCB_Nonnull_Arg(1) PCB_Nonnull_Return;
//Again, for consistency.
static PCB_ForceInline PCB_char32* PCB_StoreUTF32Codepoint(
    PCB_char32* buf, uint32_t codepoint
) { *buf++ = codepoint; return buf; }

/**
 * Can you guess what these functions do?
 * See `PCB_VEC_OK` for return values.
 */

PCBAPI int PCBCALL PCB_CStrings_append(PCB_CStrings *cstrs, const char* cstr) PCB_Nonnull_Arg(1);
PCBAPI int PCBCALL PCB_CStrings_append_variadic(PCB_CStrings *cstrs, ...) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
PCBAPI int PCBCALL PCB_CStrings_append_multiple(PCB_CStrings *cstrs, const char *const *data, size_t n) PCB_Nonnull_Arg(1, 2);
#if PCB_HAS_STMT_EXPR
#define PCB_CStrings_append_many(cstrs, ...) __extension__ ({ \
    const char *const PCB_MANGLE(args)[] = { __VA_ARGS__ }; \
    PCB_CStrings_append_multiple(cstrs, PCB_MANGLE(args), PCB_ARRAY_LEN(PCB_MANGLE(args))); \
})
#else
#define PCB_CStrings_append_many(cstrs, ...) \
    PCB_CStrings_append_variadic(cstrs, __VA_ARGS__, NULL)
#endif //PCB_HAS_STMT_EXPR

PCBAPI int PCBCALL PCB_CStringPairs_append(PCB_CStringPairs *pairs, PCB_CStringPair pair) PCB_Nonnull_Arg(1);

PCBAPI int PCBCALL PCB_FS_CStrings_append(PCB_FS_CStrings *cstrs, const PCB_FS_char* cstr) PCB_Nonnull_Arg(1);
PCBAPI int PCBCALL PCB_FS_CStrings_append_multiple(PCB_FS_CStrings *cstrs, const PCB_FS_char *const *data, size_t n) PCB_Nonnull_Arg(1, 2);

/**
 * @brief Appends `arg`, which may be NULL, to `cmd`.
 * `arg` is converted to native filesystem encoding if necessary.
 * @return see `PCB_VEC_OK`.
 */
PCBAPI int PCBCALL PCB_ShellCommand_append_arg(
    PCB_ShellCommand *cmd,
    const char *arg
) PCB_Nonnull_Arg(1);
/**
 * @brief Appends `arg`, which may be NULL, to `cmd`.
 * @return see `PCB_VEC_OK`.
 */
PCBAPI int PCBCALL PCB_ShellCommand_append_arg_ne(
    PCB_ShellCommand *cmd,
    const PCB_FS_char *arg
) PCB_Nonnull_Arg(1);
/**
 * @brief Append a variable number of arguments to `cmd`. Each argument
 * MUST be of type `const char*`, otherwise the behavior is undefined.
 * The last argument MUST be NULL.
 *
 * You should use `PCB_ShellCommand_append_args`, which implicitly
 * adds a NULL at the end, instead of this function directly.
 *
 * The function resets the number of arguments in `cmd` to however many there
 * were at entry on error.
 *
 * @return see `PCB_VEC_OK`.
 */
PCBAPI int PCBCALL PCB_ShellCommand_append_args_variadic(
    PCB_ShellCommand *cmd,
    ...
) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;
/**
 * @brief Same as `PCB_ShellCommand_append_args_variadic`, except argument is
 * of type `const PCB_FS_char*` instead of `const char*`.
 */
PCBAPI int PCBCALL PCB_ShellCommand_append_args_ne_variadic(
    PCB_ShellCommand *cmd,
    ...
) PCB_Nonnull_Arg(1) PCB_Sentinel_Null;

/**
 * @brief Append a variable number of arguments to `cmd`.
 * To avoid problems with runtime variadics, this macro uses `append_n_args`
 * whenever possible.
 * @sa PCB_ShellCommand_append_args_variadic
 */
#if PCB_HAS_STMT_EXPR
#define PCB_ShellCommand_append_args(cmd, ...) __extension__ ({ \
    const char *const PCB_MANGLE(args)[] = { __VA_ARGS__ }; \
    PCB_ShellCommand_append_n_args(cmd, PCB_MANGLE(args), PCB_ARRAY_LEN(PCB_MANGLE(args))); \
})
#define PCB_ShellCommand_append_args_ne(cmd, ...) __extension__ ({ \
    const PCB_FS_char *const PCB_MANGLE(args)[] = { __VA_ARGS__ }; \
    PCB_ShellCommand_append_n_args_ne(cmd, PCB_MANGLE(args), PCB_ARRAY_LEN(PCB_MANGLE(args))); \
})
#else
#define PCB_ShellCommand_append_args(cmd, ...) \
    PCB_ShellCommand_append_args_variadic(cmd, __VA_ARGS__, NULL)
#define PCB_ShellCommand_append_args_ne(cmd, ...) \
    PCB_ShellCommand_append_args_ne_variadic(cmd, __VA_ARGS__, NULL)
#endif //PCB_HAS_STMT_EXPR

/**
 * @brief When using this function with argc and argv,
 * cast argv to `const char* const*` and argc to `unsigned int`.
 * @return see `PCB_VEC_OK`.
 */
PCBAPI int PCBCALL PCB_ShellCommand_append_n_args(
    PCB_ShellCommand *cmd,
    const char *const *args,
    size_t n
) PCB_Nonnull_Arg(1, 2);
PCBAPI int PCBCALL PCB_ShellCommand_append_n_args_ne(
    PCB_ShellCommand *cmd,
    const PCB_FS_char *const *args,
    size_t n
) PCB_Nonnull_Arg(1, 2);
PCBAPI void PCBCALL PCB_ShellCommand_reset(PCB_ShellCommand *cmd) PCB_Nonnull_Arg(1);
/**
 * @brief Free any resources associated with `cmd`.
 */
PCBAPI void PCBCALL PCB_ShellCommand_destroy(PCB_ShellCommand *cmd);

/**
 * @brief Returns a `PCB_Process` structure with data about itself.
 */
PCBAPI PCB_Process PCBCALL PCB_Process_self(void);
/**
 * @brief Create a `PCB_Process` struct with invalid fields (all other functions
 * rely on this fact). This function MUST be used instead of usual
 * zero-initialization, otherwise the behavior is undefined.
 */
PCBAPI PCB_Process PCBCALL PCB_Process_init(void) PCB_ConstFn;
/**
 * @brief Checks whether process `p` is a valid process.
 * NOTE: does NOT check whether `p` is an existing process.
 */
PCBAPI bool PCBCALL PCB_Process_isValid(const PCB_Process* p) PCB_Nonnull_Arg(1) PCB_PureFn;
/**
 * @brief Waits for process `p` to exit.
 * @return `true` if `p` exited, `false` on error; call `PCB_GetError()`
 * to get the error code.
 */
PCB_DeprecatedReason("Use PCB_Process_wait instead")
PCBAPI bool PCBCALL PCB_Process_waitForExit(PCB_Process* p) PCB_Nonnull_Arg(1);
/**
 * @brief Waits for process `p` to exit.
 * @return `PCB_OK()` if `p` exited; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CENORES: (POSIX) `p->handle` is not a child of the current process.
 * - POSIX domain (POSIX): See waitpid(2).
 * - WinAPI domain (Windows): See WaitForSingleObject.
 */
PCBAPI PCB_Status PCBCALL PCB_Process_wait(PCB_Process* p) PCB_Nonnull_Arg(1);
/**
 * @brief Checks if process `p` exited.
 * @return `PCB_OK(true)` if `p` exited, `PCB_OK(false)` if not; check with `PCB_ISOK()`.
 * On error, the returned status is in the POSIX domain (POSIX systems)
 * or WinAPI domain (Windows); see waitpid(2) and WaitForSingleObject respectively.
 */
PCBAPI PCB_Status PCBCALL PCB_Process_checkExit(PCB_Process* p) PCB_Nonnull_Arg(1);
/**
 * @brief Get the exit code of process `p`. Returned in the `code` field
 * if there is no error; check with `PCB_ISOK()`.
 *
 * You should only call it after `p` has exited.
 * Otherwise, on POSIX systems, the result will most likely be incorrect.
 * @return
 * On POSIX systems:
 *
 * - value in the range of [0, 255] for a normal exit,
 *
 * - `s + 256` if terminated by a signal with a numeric value `s`,
 *
 * - `(uint32_t)-1` otherwise - this can mean that `process` was stopped/continued; use
 *   `WIFSTOPPED`, `WSTOPSIG`, `WIFCONTINUED` macros inside
 *   `#if PCB_PLATFORM_POSIX` on `p->status`
 *   to handle that case since it's platform-specific.
 * On Windows, the entire range is used for exit codes.
 * This function can fail on Windows; see GetExitCodeProcess.
 *
 * Abnormal exits are logged as errors. See the implementation for what is
 * considered an "abnormal" exit.
 */
PCBAPI PCB_Status PCBCALL PCB_Process_getExitCode(const PCB_Process *p) PCB_Nonnull_Arg(1);
/**
 * @brief Destroys the passed `p` process structure, invalidates
 * its member fields.
 */
PCBAPI void PCBCALL PCB_Process_destroy(PCB_Process* p);

/**
 * @brief Waits for any process in `processes` to exit.
 * @return index of the exited process, -1 on error (call `PCB_GetError()`
 * to get the error code) or `-x-1` where `x` is the invalid entry index.
 */
PCBAPI int PCBCALL PCB_Processes_waitForAny(PCB_Processes* processes) PCB_Nonnull_Arg(1);
/**
 * @brief Waits for a subset of processes in `ps` in a range of
 * [`start`, `end`).
 * @return
 * - 0 on success,
 * -1 if `ps == NULL` (errno is set to EFAULT) or
 *   `end > ps->length || start >= end` (errno is set to EINVAL),
 * `-n-1` if waiting for the `n`th (at index `n-1`) process failed
 * (flip the sign and add 2 to get the index).
 *
 * In the last case, processes after the `n`th one are NOT waited on;
 * the caller must retry waiting on the rest.
 */
PCBAPI int PCBCALL PCB_Processes_waitForRange(
    PCB_Processes* PCB_restrict ps,
    size_t start,
    size_t end
) PCB_Nonnull_Arg(1);
/**
 * @brief Waits for all processes in `processes` to exit.
 * This function is equivalent to
 * `PCB_Processes_waitForRange(processes, 0, processes->length)`.
 * Read its documentation before using this function.
 * @return See `PCB_Processes_waitForRange`.
 */
PCBAPI int PCBCALL PCB_Processes_waitForAll(PCB_Processes* processes) PCB_Nonnull_Arg(1);

/**
 * @brief Spawns a child process, which runs `command` concurrently.
 * The process information is stored in `process`.
 *
 * On POSIX systems, if `command` is not null-terminated, this function will
 * append `NULL` to `command` prior to calling `exec` and remove it afterwards.
 *
 * On Windows, if `command->cwd != NULL`, it MUST be an absolute path.
 *
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEINVAL: `command` was empty or (Windows) resulted in an empty string.
 *   - PCB_CENORES:
 *      `command->argv.data[0]` (the file to be executed) doesn't exist
 *      or was not found in PATH.
 * - POSIX domain (POSIX):
 *     See pipe(2), fcntl(2) & F_SETFD(2), fork(2), execvp(2), (Linux)clone3(2).
 * - WinAPI domain (Windows): See CreateProcessA.
 * The returned status can also hold any value returned by `PCB_ShellCommand_render`.
 * On error, `*process` is initialized to invalid fields (see `PCB_Process_init`).
 *
 * @thread-safety
 * (Windows) Thread safe under all sane implementations.
 * It is not specified by the WinAPI documentation whether
 * GetEnvironmentStringsW is thread safe. However, all implementations seem
 * to internally use a lock, so in practice it, as well as this function,
 * are thread safe.
 *
 * (POSIX) Oh boy...here we go.
 * There are 5 possible scenarios of arguments provided in `command`:
 * <1> `command->argv.data[0]` contains a '/';
 * <2> `command->argv.data[0]` does not contain a '/';
 * <3> `command->env` is empty;
 * <4> `command->env.data[<last index>]` is NULL;
 * <5> `command->env.data[<last index>]` is not NULL.
 * Only a combination of <1> and <4> guarantees thread & signal safety without
 * external coordination.
 *
 * This is because <2> performs a PATH lookup, <3> uses `environ` as the child's
 * environment, while <5> mixes `command->env` with the parent's environment.
 * If this function was called while another thread was concurrently modifying
 * the process' environment, the fork(2)ed child process may inherit the
 * environment in a broken state.
 * The exact result heavily depends on the libc used. For example, musl makes
 * no consideration of multithreading with its `(((g|s)et)|put)env`
 * implementation, while glibc internally uses locks & atomics to safely
 * update `environ`.
 *
 * If `!(<1> && <4>)`, the function makes a best-effort attempt for minimizing
 * potential issues when used in a multithreaded context:
 * - no external function is called, except strlen, strncmp & memcpy
 *   (& confstr under glibc, which is de-facto async signal safe);
 * - no memory is allocated in the fork(2)ed child;
 * - no locks are used;
 * - stdio is not used;
 * - all parsing is done manually.
 * Therefore in practice, if the environment is not unsafely modified at
 * fork time, this API MAY be considered "safe in practice", though not in the
 * strict POSIX definition of "async signal safety".
 *
 * If `!(<1> && <4>)`, it is the caller's responsibility to ensure environment
 * isn't modified with concurrent calls to this function. Sorry about that,
 * POSIX is just broken in that regard.
 */
PCBAPI PCB_Status PCBCALL PCB_ShellCommand_runBg(
    PCB_ShellCommand *command,
    PCB_Process *process
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Runs `command` and waits for it to exit.
 * @return `PCB_OK(<exit code of `command`>)` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CEINVAL: `command` was empty.
 * - POSIX domain (POSIX): See waitpid(2).
 * - WinAPI domain (Windows): See WaitForSingleObject.
 * The returned status can also hold any value returned by `PCB_ShellCommand_runBg`.
 * @thread-safety See `PCB_ShellCommand_runBg`.
 * @sa PCB_ShellCommand_runBg (STRONGLY recommended)
 */
PCBAPI PCB_Status PCBCALL PCB_ShellCommand_runAndWait(PCB_ShellCommand* command) PCB_Nonnull_Arg(1);
/**
 * @brief Constructs a flat string from `command` with shell-safe escaping
 * into `buf`.
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CENOMEM: Insufficient memory.
 *   - PCB_CEFAULT:
 *      `command` contained a NULL argument followed by a non-NULL argument.
 *      For portability, trailing NULLs are allowed at the end.
 *      The one encountered was not at the end.
 */
PCBAPI PCB_Status PCBCALL PCB_ShellCommand_render(
    const PCB_ShellCommand *command,
    PCB_FS_String *buf
) PCB_Nonnull_Arg(1);



/**
 * @brief Creates a new arena allocator with `size` bytes as initial capacity
 * and default configuration.
 * @return a valid pointer to the arena
 * or NULL if `size == 0` or the allocation failed.
 * @sa PCB_Arena_destroy
 */
PCBAPI PCB_Arena* PCBCALL PCB_Arena_init(size_t size);
/**
 * @brief Creates a new arena allocator with `size` bytes as initial capacity.
 * @return see PCB_Arena_init.
 * @sa PCB_Arena_Flags
 *
 * NOTE: This function is subject to change in the near future.
 */
PCBAPI PCB_Arena* PCBCALL PCB_Arena_init_ex(size_t size, PCB_Arena_Flags flags);
/**
 * @brief Initialize a `PCB_Arena` in a chunk of memory pointed to by `mem`
 * and size `memsize` with default configuration.
 * @return a valid pointer to the arena or NULL if `memsize` is insufficient to
 * hold the arena.
 * @sa PCB_Arena_destroy
 */
PCBAPI PCB_Arena* PCBCALL PCB_Arena_init_in(void* mem, size_t memsize) PCB_Nonnull_Arg(1);
/**
 * @brief Initialize a `PCB_Arena` in a chunk of memory pointed to by `mem`
 * and size `memsize` with non-default behavior from `flags`.
 * @return see PCB_Arena_init_in.
 * @sa PCB_Arena_Flags
 *
 * NOTE: This function is subject to change in the near future.
 */
PCBAPI PCB_Arena* PCBCALL PCB_Arena_init_in_ex(
    void* mem,
    size_t memsize,
    PCB_Arena_Flags flags
) PCB_Nonnull_Arg(1);
#ifndef PCB_ARENA_TRACE_LOC
/**
 * @brief Allocates `size` bytes in `arena`.
 *
 * The actual number of bytes allocated will be rounded up to `sizeof(void*)`.
 *
 * @return a valid pointer to the allocated buffer aligned to `sizeof(void*)`
 * or NULL if `size == 0` or if allocation failed
 */
PCBAPI void* PCBCALL PCB_Arena_alloc(PCB_Arena* arena, size_t size) PCB_Nonnull_Arg(1);
/**
 * @brief Same as `PCB_Arena_alloc`, but clears (zeroes)
 * the buffer before return.
 */
PCBAPI void* PCBCALL PCB_Arena_zalloc(PCB_Arena* arena, size_t size) PCB_Nonnull_Arg(1);
/**
 * @brief Allocates `size` bytes in `arena` with at least `alignment` alignment.
 *
 * The actual number of bytes allocated will be rounded up to `sizeof(void*)`.
 *
 * `alignment` MUST be a power of 2 and a multiple of `sizeof(void*)` (1).
 *
 * @return a valid pointer to the allocated buffer aligned to
 * `min(sizeof(void*), alignment)` or NULL if any of the following occurs:
 *
 * - `size == 0 || alignment == 0`,
 *
 * - `alignment` is invalid,
 *
 * - allocation failed.
 *
 * @sa (1) posix_memalign(3)
 */
PCBAPI void* PCBCALL PCB_Arena_aligned_alloc(
    PCB_Arena* arena,
    size_t size,
    size_t alignment
) PCB_Nonnull_Arg(1);
/**
 * @brief Same as `PCB_Arena_aligned_alloc`, but zeroes (clears)
 * the buffer before return.
 */
PCBAPI void* PCBCALL PCB_Arena_aligned_zalloc(
    PCB_Arena* arena,
    size_t size,
    size_t alignment
) PCB_Nonnull_Arg(1);
/**
 * @brief Allocates the entire contiguous memory block left unallocated in `arena`.
 * If `arena` has a next node, that node is not considered for allocation.
 *
 * A pointer to the allocated memory is stored in `*ptr`
 * and the number of bytes allocated is stored in `*size`.
 * If there is no space left, `*ptr` is set to NULL and `*size` is set to 0.
 *
 * If `ptr == NULL`, memory is not allocated and `*size` is set to the number
 * of bytes that _would_ be allocated, i.e. queries `arena` for how much space
 * is left inside it.
 *
 * @return false if `arena == NULL || size == NULL` (subject to `PCB_SAFETY_CHECKS`),
 * true otherwise.
 */
PCBAPI bool PCBCALL PCB_Arena_alloc_whole(
    PCB_Arena* arena,
    void** ptr,
    size_t* size
) PCB_Nonnull_Arg(1, 3);
#else
PCBAPI void* PCBCALL PCB_Arena_alloc_loc(
    PCB_Arena* arena, size_t size,
    const char* file, int line, const char* func
) PCB_Nonnull_Arg(1, 3, 5);
PCBAPI void* PCBCALL PCB_Arena_zalloc_loc(
    PCB_Arena* arena, size_t size,
    const char* file, int line, const char* func
) PCB_Nonnull_Arg(1, 3, 5);
PCBAPI void* PCBCALL PCB_Arena_aligned_alloc_loc(
    PCB_Arena* arena,
    size_t size,
    size_t alignment,
    const char* file, int line, const char* func
) PCB_Nonnull_Arg(1, 4, 6);
PCBAPI void* PCBCALL PCB_Arena_aligned_zalloc_loc(
    PCB_Arena* arena, size_t size, size_t alignment,
    const char* file, int line, const char* func
) PCB_Nonnull_Arg(1, 4, 6);
PCBAPI bool PCBCALL PCB_Arena_alloc_whole_loc(
    PCB_Arena* arena,
    void** ptr,
    size_t* size,
    const char* file, int line, const char* func
) PCB_Nonnull_Arg(1, 3, 4, 6);
#define PCB_Arena_alloc(arena, size) PCB_Arena_alloc_loc(arena, size, __FILE__, __LINE__, __func__)
#define PCB_Arena_zalloc(arena, size) PCB_Arena_zalloc_loc(arena, size, __FILE__, __LINE__, __func__)
#define PCB_Arena_aligned_alloc(arena, size, alignment) PCB_Arena_aligned_alloc_loc(arena, size, alignment, __FILE__, __LINE__, __func__)
#define PCB_Arena_aligned_zalloc(arena, size, alignment) PCB_Arena_aligned_zalloc_loc(arena, size, alignment, __FILE__, __LINE__, __func__)
#define PCB_Arena_alloc_whole(arena, ptr, size) PCB_Arena_alloc_whole_loc(arena, ptr, size, __FILE__, __LINE__, __func__)
#endif //PCB_ARENA_TRACE_LOC

/**
 * @brief Returns a pointer to the next arena in the internal linked list
 * or NULL if `arena == NULL` or `arena` doesn't have a next node.
 */
PCBAPI PCB_Arena* PCBCALL PCB_Arena_next(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Get the number of bytes already allocated in `arena`.
 */
PCBAPI size_t PCBCALL PCB_Arena_allocated(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Get the number of bytes that can be allocated in `arena`.
 */
PCBAPI size_t PCBCALL PCB_Arena_allocatable(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Get `arena`'s current capacity in bytes.
 */
PCBAPI size_t PCBCALL PCB_Arena_capacity(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Get the number of bytes already allocated in `arena`,
 * including its successor nodes.
 */
PCBAPI size_t PCBCALL PCB_Arena_allocated_all(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Get the number of bytes that can be allocated in `arena`,
 * including its successor nodes.
 */
PCBAPI size_t PCBCALL PCB_Arena_allocatable_all(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Get `arena`'s current capacity in bytes,
 * including its successor nodes.
 */
PCBAPI size_t PCBCALL PCB_Arena_capacity_all(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Get `arena`'s flags. Only looks at the head of the internal linked list.
 * @sa PCB_Arena_next
 */
PCBAPI PCB_Arena_Flags PCBCALL PCB_Arena_flags(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Increment `arena`'s reference count. Does not affect successor nodes.
 */
PCBAPI void PCBCALL PCB_Arena_ref(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Decrement `arena`'s reference count. Destroys `arena` when count reaches
 * zero. Identical to `PCB_Arena_destroy`
 */
PCBAPI void PCBCALL PCB_Arena_unref(PCB_Arena* arena);
/**
 * @brief Enables storing additional metadata before each allocation.
 * This can only be done if `arena` is empty, including all of its successors.
 * @return whether successfully `enable`d (`!enable` -> disabled).
 * @sa PCB_Arena_reset
 * @sa PCB_ARENA_FLAG_ALLOC_META
 */
PCBAPI bool PCBCALL PCB_Arena_enable_allocMeta(
    PCB_Arena* arena,
    bool enable
) PCB_Nonnull_Arg(1);
/**
 * @brief `enable`s the behavior of `PCB_ARENA_WARN_NONEMPTY_ON_DESTROY` flag.
 * @return this function always succeeds.
 */
PCBAPI bool PCBCALL PCB_Arena_enable_wned(
    PCB_Arena* arena,
    bool enable
) PCB_Nonnull_Arg(1);
/**
 * @brief Create a mark for `arena`.
 *
 * A mark stores information about how much was allocated when this function
 * was called. It is used in conjunction with `PCB_Arena_restore(_to)` to implement
 * a stack allocator. Think of it as `asm("push rbp")`.
 *
 * `mark` is allocated in `arena` and cannot be used in `PCB_Arena_restore(_to)`
 * with a different arena.
 * @return pointer to the mark or NULL if allocation failed.
 * @sa PCB_Arena_alloc
 */
PCBAPI PCB_Arena_Mark* PCBCALL PCB_Arena_mark(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Restore the state of `arena` from `mark`.
 * `mark` becomes invalid after this function returns `true`.
 * You CANNOT use the same mark multiple times!!
 * @return `true` on success or `false` if `mark == NULL` or `arena`
 * holds less than what is recorded in `mark` (this can happen if you messed
 * up the LIFO order of `PCB_Arena_restore`) or if `mark` was not
 * allocated in `arena`.
 */
PCBAPI bool PCBCALL PCB_Arena_restore(PCB_Arena* arena, PCB_Arena_Mark* mark) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Restore the state of `arena` from `mark`.
 * Contrary to `PCB_Arena_restore`, `mark` is preserved and can be used later.
 * This is useful in memory-hungry loops.
 * @return same as `PCB_Arena_restore`
 */
PCBAPI bool PCBCALL PCB_Arena_restore_to(PCB_Arena* arena, PCB_Arena_Mark* mark) PCB_Nonnull_Arg(1, 2);
#ifndef PCB_Arena_scope
/**
 * @brief Create an allocation scope for `arena`.
 * The lifetime of objects allocated in `arena` in this scope ends when leaving it.
 *
 * It is defined as a `for` loop that runs exactly once, so you can leave
 * the scope prematurely by `continue`ing (⚠️do NOT however `break`⚠️, otherwise
 * objects won't be deallocated!!!).
 * A helper macro `PCB_Arena_scope_leave` is #defined to reduce the chance to
 * mess this up if needed.
 */
#define PCB_Arena_scope(arena)                                      \
for(                                                                \
    PCB_Arena_Mark* PCB_MANGLE(m) = PCB_Arena_mark(arena);          \
    PCB_MANGLE(m) != NULL;                                          \
    PCB_Arena_restore(arena, PCB_MANGLE(m)), PCB_MANGLE(m) = NULL   \
)
#define PCB_Arena_scope_leave() continue
#endif //PCB_Arena_scope
/**
 * @brief Free `ptr`, which was previously allocated with
 * `PCB_Arena_(z)alloc` or `PCB_Arena_aligned_(z)alloc`, from `arena`.
 * This is a no-op if `ptr` was not the last thing allocated in `arena` or
 * one of its successors or `arena` does not store allocation metadata.
 * The memory is simply leaked.
 * @sa PCB_Arena_enable_allocMeta
 */
PCBAPI void PCBCALL PCB_Arena_free(PCB_Arena* arena, void* ptr) PCB_Nonnull_Arg(1);
/**
 * @brief Change the size of an allocation pointed to by `ptr` to `size` bytes.
 * The following list of ifs should be followed from top to bottom.
 *
 * If `ptr == NULL`, the behavior is equivalent to calling `PCB_Arena_alloc`.
 * If `size == 0 && ptr != NULL`, a diagnostic is issued and NULL is returned.
 * ISO C does not define behavior for standard realloc for such inputs.
 * If `arena` does not store allocation metadata, the function fails with NULL.
 * If `size` is equal to the original size, `ptr` is returned without any modifications.
 * If `ptr` is *not* the last thing allocated in `arena` or one of its successors, then:
 * - if `size` is smaller than the original size, `ptr` is returned without
 *   any modifications and the difference is leaked;
 * - otherwise a new buffer of at least size `size` bytes is allocated, data
 *   from `ptr` is copied into the new buffer and `ptr` is leaked.
 * If `size` is greater than the original size and the old buffer cannot be
 * expanded in-place, a new buffer of at least `size` bytes is allocated, data
 * from `ptr` is copied into the new buffer and `ptr` is freed.
 *
 * In the happy path, the allocation is simply expanded/shrunk in-place.
 * In such case `ptr` is returned.
 *
 * After this function returns, `ptr` is considered invalid, unless it itself
 * is returned. It is not recommended to blindly reassign `ptr` to the value
 * returned.
 *
 * If `ptr` was created using `PCB_Arena_aligned_(z)alloc` and a new buffer
 * is created, the new buffer is aligned to at least the original alignment.
 * If `ptr` is not a pointer originally returned by one of the alloc functions,
 * the behavior is undefined.
 *
 * @return NULL for reasons described above or if allocating a new node
 * failed, `ptr` in some described cases, a new pointer otherwise.
 *
 * @note Passing `ptr` which does not belong to `arena` or any of its
 * successors is tolerated; currently NULL is returned.
 * Do not, however, rely on this behavior.
 * Future revisions may issue a diagnostic, abort, or do something else entirely.
 *
 * @sa PCB_Arena_alloc
 * @sa PCB_Arena_aligned_alloc
 * @sa PCB_Arena_free
 * @sa PCB_Arena_enable_allocMeta
 * @sa PCB_ARENA_FLAG_ALLOC_META
 * @sa https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3621.txt
 */
PCBAPI void* PCBCALL PCB_Arena_realloc(
    PCB_Arena* arena,
    void* ptr,
    size_t size
) PCB_Nonnull_Arg(1);
/**
 * @brief Resets `arena` as if nothing was allocated.
 */
PCBAPI void PCBCALL PCB_Arena_reset(PCB_Arena* arena) PCB_Nonnull_Arg(1);
/**
 * @brief Decrements `arena`'s reference count. If it reaches 0,
 * destroys `arena`, i.e. frees the backing store.
 * `arena`'s successors are destroyed in identical manner.
 *
 * Do not call this function if `arena` was created with `PCB_Arena_init_in`.
 * In that case the caller is responsible for managing the backing store.
 * You still need to call this function on `PCB_Arena_next(arena)`.
 */
PCBAPI void PCBCALL PCB_Arena_destroy(PCB_Arena* arena);
/**
 * @brief This function is not meant to be called by user code (note the "__")
 * and is exported for debugging purposes.
 *
 * If `arena` is being destroyed while non-empty
 * and `PCB_ARENA_FLAG_WARN_NONEMPTY_ON_DESTROY` is set, this function gets
 * called internally. You can set a breakpoint on it in the debugger
 * to detect such cases without breaking on all destroys.
 */
PCBAPI void PCBCALL PCB__Arena_diagnose_ned(PCB_Arena* arena);
/**
 * @brief `sprintf`s a new string in `arena`, variadic version.
 * @return pointer to the allocated string or NULL on error.
 * @sa PCB_Arena_alloc
 *
 * This function is only available if the library was compiled with stdio.h present.
 * Otherwise it always returns NULL.
 */
PCBAPI char* PCBCALL PCB_Arena_asprintf(
    PCB_Arena* arena,
    const char* fmt,
    ...
) PCB_Printf_Format(2, 3) PCB_Nonnull_Arg(1, 2);
/**
 * @brief `sprintf`s a new string in `arena`, argument version.
 * @return pointer to the allocated string or NULL on error.
 * @sa PCB_Arena_alloc
 *
 * This function is only available if the library was compiled with stdio.h present
 * and having access to va_copy.
 * Otherwise it always returns NULL.
 */
PCBAPI char* PCBCALL PCB_Arena_vasprintf(
    PCB_Arena* arena,
    const char* fmt,
    va_list args
) PCB_Printf_Format(2, 0) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Duplicates `str` in `arena`.
 * @return pointer to the duplicated string or NULL if `str == NULL` or if
 * allocation failed.
 * @sa PCB_Arena_alloc
 */
PCBAPI char* PCBCALL PCB_Arena_strdup(
    PCB_Arena* arena,
    const char* str
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Duplicates `str` in `arena`, copying at most `n` bytes.
 * @return pointer to the duplicated string or NULL if `str == NULL` or if
 * allocation failed.
 * @sa PCB_Arena_alloc
 */
PCBAPI char* PCBCALL PCB_Arena_strndup(
    PCB_Arena* arena,
    const char* str,
    size_t n
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Duplicates `wstr` in `arena`.
 * @return pointer to the duplicated string or NULL if allocation failed.
 * @sa PCB_Arena_alloc
 */
PCBAPI wchar_t* PCBCALL PCB_Arena_wcsdup(
    PCB_Arena* arena,
    const wchar_t *wstr
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Duplicates `wstr` in `arena`, copying at most `n` characters.
 * @return pointer to the duplicated string or NULL if allocation failed.
 * @sa PCB_Arena_alloc
 */
PCBAPI wchar_t* PCBCALL PCB_Arena_wcsndup(
    PCB_Arena* arena,
    const wchar_t *wstr,
    size_t n
) PCB_Nonnull_Arg(1, 2);
//For `strdup`ing a `PCB_FS_char*` string.
#if PCB_PLATFORM_WINDOWS
#define PCB_Arena_FS_strdup PCB_Arena_wcsdup
#define PCB_Arena_FS_strndup PCB_Arena_wcsndup
#else
#define PCB_Arena_FS_strdup PCB_Arena_strdup
#define PCB_Arena_FS_strndup PCB_Arena_strndup
#endif

/**
 * @brief Get a reference to the temporary storage.
 * The internal reference count is not incremented.
 *
 * You are allowed to do anything you want with this arena, except disabling
 * allocation metadata. If you do so anyway, certain library functions
 * using the temporary allocator will fail or cause undefined behavior.
 */
PCBAPI PCB_Arena* PCBCALL PCB_temp_get(void);
#ifndef PCB_ARENA_TRACE_LOC
//See PCB_Arena_alloc.
PCBAPI void* PCBCALL PCB_temp_alloc(size_t size);
//See PCB_Arena_zalloc.
PCBAPI void* PCBCALL PCB_temp_zalloc(size_t size);
//See PCB_Arena_aligned_alloc.
PCBAPI void* PCBCALL PCB_temp_aligned_alloc(size_t size, size_t alignment);
//See PCB_Arena_aligned_zalloc.
PCBAPI void* PCBCALL PCB_temp_aligned_zalloc(size_t size, size_t alignment);
#else
PCBAPI void* PCBCALL PCB_temp_alloc_loc(
    size_t size, const char* file, int line, const char* func
) PCB_Nonnull_Arg(2, 4);
PCBAPI void* PCBCALL PCB_temp_zalloc_loc(
    size_t size, const char* file, int line, const char* func
) PCB_Nonnull_Arg(2, 4);
PCBAPI void* PCBCALL PCB_temp_aligned_alloc_loc(
    size_t size, size_t alignment, const char* file, int line, const char* func
) PCB_Nonnull_Arg(3, 5);
PCBAPI void* PCBCALL PCB_temp_aligned_zalloc_loc(
    size_t size, size_t alignment, const char* file, int line, const char* func
) PCB_Nonnull_Arg(3, 5);
#define PCB_temp_alloc(size) \
    PCB_temp_alloc_loc(size, __FILE__, __LINE__, __func__)
#define PCB_temp_zalloc(size) \
    PCB_temp_zalloc_loc(size, __FILE__, __LINE__, __func__)
#define PCB_temp_aligned_alloc(size, alignment) \
    PCB_temp_aligned_alloc_loc(size, alignment, __FILE__, __LINE__, __func__)
#define PCB_temp_aligned_zalloc(size, alignment) \
    PCB_temp_aligned_zalloc_loc(size, alignment, __FILE__, __LINE__, __func__)
#endif //PCB_ARENA_TRACE_LOC
//See PCB_Arena_allocated_all.
PCBAPI size_t PCBCALL PCB_temp_allocated(void);
//See PCB_Arena_allocatable_all.
PCBAPI size_t PCBCALL PCB_temp_allocatable(void);
//See PCB_Arena_capacity_all.
PCBAPI size_t PCBCALL PCB_temp_capacity(void);
//See PCB_Arena_mark.
PCBAPI PCB_Arena_Mark* PCBCALL PCB_temp_mark(void);
//See PCB_Arena_restore.
PCBAPI bool PCBCALL PCB_temp_restore(PCB_Arena_Mark* mark) PCB_Nonnull_Arg(1);
//See PCB_Arena_restore_to.
PCBAPI bool PCBCALL PCB_temp_restore_to(PCB_Arena_Mark* mark) PCB_Nonnull_Arg(1);
//See PCB_Arena_scope.
#define PCB_temp_scope(arena)                               \
for(                                                        \
    PCB_Arena_Mark* PCB_MANGLE(m) = PCB_temp_mark();        \
    PCB_MANGLE(m) != NULL;                                  \
    PCB_temp_restore(PCB_MANGLE(m)), PCB_MANGLE(m) = NULL   \
)
#define PCB_temp_scope_leave PCB_Arena_scope_leave
//See PCB_Arena_free.
PCBAPI void PCBCALL PCB_temp_free(void* ptr);
//See PCB_Arena_realloc.
PCBAPI void* PCBCALL PCB_temp_realloc(void* ptr, size_t size);
//See PCB_Arena_reset.
PCBAPI void PCBCALL PCB_temp_reset(void);
//See PCB_Arena_asprintf.
PCBAPI char* PCBCALL PCB_temp_asprintf(
    const char* fmt, ...
) PCB_Printf_Format(1, 2) PCB_Nonnull_Arg(1);
//See PCB_Arena_vasprintf.
PCBAPI char* PCBCALL PCB_temp_vasprintf(
    const char* fmt, va_list args
) PCB_Printf_Format(1, 0) PCB_Nonnull_Arg(1);
//See PCB_Arena_strdup.
PCBAPI char* PCBCALL PCB_temp_strdup(const char* str) PCB_Nonnull_Arg(1);
//See PCB_Arena_strndup.
PCBAPI char* PCBCALL PCB_temp_strndup(const char* str, size_t n) PCB_Nonnull_Arg(1);



/**
 * @brief Get the number of cores in the system.
 * A value of 0 is returned on platforms that are not supported.
 */
PCBAPI size_t PCBCALL PCB_getNumberOfCores(void);

/**
 * @brief The name should be self-explanatory, but below is the concrete
 * explanation of why this function is needed.
 *
 * The library uses runtime linking of various system libraries to probe for
 * features, to avoid a load-time dependency for symbols that may not exist
 * on the host system and to access otherwise not exposed system APIs.
 * Because symbol lookup repeated on each function call would be expensive
 * and potentially not thread-safe, all symbols are looked up once and
 * the result is cached in a global object.
 * The lookup is done either lazily on the first call to a function marked
 * with a PFN thread safety requirement or eagerly via a call to this function.
 * If a PFN-marked function is called from multiple threads before the lookup,
 * it is possible for them to interleave so that one thread sees the lookup
 * as done while another hasn't yet stored all function pointers, leading
 * to a call to NULL. Adding synchronization is not worth the performance
 * overhead, even for just a single atomic load.
 *
 * @thread-safety MT-Safe <=> PFN
 */
PCBAPI void PCBCALL PCB_eagerly_load_lazily_loaded_pfns_for_thread_safety(void);

/* -------------------------------------------------------------- */
/*-------------- platform-specific functions ---------------------*/
/* -------------------------------------------------------------- */
#if PCB_PLATFORM_WINDOWS
/**
 * @brief Check whether Win32 APIs support opting out of the MAX_PATH limitation.
 * @thread-safety MT-Safe <=> Init
 */
PCBAPI bool PCBCALL PCB_Windows_can_opt_out_of_MAX_PATH(void);
PCBAPI bool PCBCALL PCB_Windows_running_under_WINE(void);
#endif //platform-specific functions



/**
 * @brief Check whether the `platform` implements a reasonable subset of POSIX.
 * This is a looser definition than strict compliance because, in practice,
 * the absolute entirety of POSIX is not needed for programs to be
 * more-or-less portable between different platforms with a POSIX layer.
 * @return 1 if `platform` is known to be POSIX`compatible, 0 if not.
 * In case of platforms that may or may not have a POSIX layer (for example
 * embedded), -1 is returned meaning "maybe".
 */
PCBAPI int PCBCALL PCB_Platform_RT_is_POSIX(PCB_Platform_RT platform) PCB_ConstFn;
/**
 * @brief Check whether the `platform` is known to implement a BSD-style system API.
 */
PCBAPI bool PCBCALL PCB_Platform_RT_is_BSD(PCB_Platform_RT platform) PCB_ConstFn;
/**
 * @brief Check whether the `platform` is an Apple platform.
 */
PCBAPI bool PCBCALL PCB_Platform_RT_is_Apple(PCB_Platform_RT platform) PCB_ConstFn;
/**
 * @brief Get the string version of the C standard from an integer value
 * `standard` (for example, `199901` for "c99").
 * @return a pointer to a static read-only string or NULL if a match wasn't found.
 */
PCBAPI const char* PCBCALL PCB_GetCStandardStr(long standard) PCB_ConstFn;
/**
 * @brief Get the string version of the C standard from an integer value
 * `standard` (for example, `202002` for "c++20").
 * @return a pointer to a static read-only string or NULL if a match wasn't found.
 */
PCBAPI const char* PCBCALL PCB_GetCppStandardStr(long standard) PCB_ConstFn;

/**
 * @brief Get the integer version of the C standard from a C string.
 *
 * @param standard C string containing "cX" where "X" identifies
 * the standard (for example "c99" for `199901`).
 * 'c' in "cX" MUST be lowercase, such is the requirement of GCC/Clang
 * for "-std=" flag.
 * @return non-zero integer value of a standard or 0 if a match wasn't found.
 * For C89, the value returned is exceptionally `1` since it didn't have
 * a specific value associated.
 */
PCBAPI long PCBCALL PCB_GetCStandardInt(const char* standard) PCB_Nonnull_Arg(1) PCB_PureFn;
/**
 * @brief Get the integer version of the C++ standard from a C string
 *
 * @param standard C string containing "c++X", where "X" identifies
 * the standard (for example "c++20" for `202002`).
 * 'c' in "c++X" MUST be lowercase, such is the requirement of GCC/Clang
 * for "-std=" flag.
 * @return non-zero integer value of a standard or 0 if a match wasn't found.
 */
PCBAPI long PCBCALL PCB_GetCppStandardInt(const char* standard) PCB_Nonnull_Arg(1) PCB_PureFn;
/**
 * @brief Format `*target` into `platform`-specific name, based on `bt`.
 *
 * If `*target` has a file extension, no change is made.
 * Otherwise a new string is allocated in `arena`, formatted based on
 * the platform's conventions and supersedes `*target`.
 *
 * For example, if `bt == PCB_BUILDTYPE_DYNAMICLIB`, `*target` is "bin/foo" and
 * `platform` is Linux, `*target` is replaced with "bin/libfoo.so".
 *
 * There may be strange results if `*target` is a weird filepath, like "/..////./".
 *
 * @return false if allocation fails, true otherwise.
 */
PCBAPI bool PCBCALL PCB_BuildType_formatName(
    PCB_BuildType bt, PCB_Platform_RT platform, const char **target, PCB_Arena* arena
) PCB_Nonnull_Arg(3, 4);
/**
 * @brief Returns a flag that specifies "compile without linking" based on `c`.
 */
PCBAPI const char* PCBCALL PCB_build_flag_cwl(PCB_Compiler_RT c) PCB_Nonnull_Return PCB_ConstFn;
/**
 * @brief Returns a flag that specifies "output to this filepath" based on `c`.
 */
PCBAPI const char* PCBCALL PCB_build_flag_output(PCB_Compiler_RT c) PCB_Nonnull_Return PCB_ConstFn;
/**
 * @brief Returns a flag that specifies "input files are C files" based on `c`,
 * If `c` is unknown, the flag is an empty string.
 *
 * NOTE: MSVC does not support building a subset of inputs as one language and
 * another subset as another language - all inputs must be of the same language.
 */
PCBAPI const char* PCBCALL PCB_build_flag_treat_inputs_as_c(
    PCB_Compiler_RT c
) PCB_Nonnull_Return PCB_ConstFn;
/**
 * @brief Returns a flag that specifies "input files are C++ files" based on `c`,
 * If `c` is unknown, the flag is an empty string.
 *
 * NOTE: MSVC does not support building a subset of inputs as one language and
 * another subset as another language - all inputs must be of the same language.
 */
PCBAPI const char* PCBCALL PCB_build_flag_treat_inputs_as_cpp(
    PCB_Compiler_RT c
) PCB_Nonnull_Return PCB_ConstFn;
/**
 * @brief Returns a flag that specifies "subsequent libraries should
 * be linked statically".
 */
PCBAPI const char* PCBCALL PCB_build_flag_default_to_static_linking(
    PCB_Compiler_RT c
) PCB_Nonnull_Return PCB_ConstFn;
/**
 * @brief Returns a flag that specifies "subsequent libraries should
 * be linked dynamically".
 */
PCBAPI const char* PCBCALL PCB_build_flag_default_to_dynamic_linking(
    PCB_Compiler_RT c
) PCB_Nonnull_Return PCB_ConstFn;
/**
 * @brief Returns an `arena`-allocated string that specifies the language
 * `standard` based on `compiler`.
 * If `gnu`, GNU extensions are enabled, unless `compiler` doesn't support them
 * (for example `PCB_COMPILERT_RT_MSVC`).
 * If `cpp`, the C++ version is used. Otherwise the C version is used.
 *
 * @return an `arena`-allocated string on success, NULL if allocation failed.
 *
 * If `standard == 0`, or `standard` is not a valid C/C++ standard integer value,
 * or `compiler` is `PCB_COMPILER_RT_UNKNOWN`, the returned string is empty;
 * check with `*<returned ptr> == '\0'`.
 * In the latter 2 cases a warning is issued.
 */
PCBAPI char* PCBCALL PCB_build_flag_standard(
    long standard,
    PCB_Arena* arena,
    PCB_Compiler_RT compiler,
    bool cpp,
    bool gnu
) PCB_Nonnull_Arg(2);
/**
 * @brief Appends diagnostic flags to `cstrs` chosen by the author of this library.
 * The specific set of warnings depend on the `compiler`, whether we're in `cpp`,
 * the compiler version and whether strict ISO conformance is requested.
 */
PCBAPI void PCBCALL PCB_build_flags_diagnostics_default(
    PCB_CStrings* cstrs,
    PCB_Compiler_RT compiler,
    bool cpp,
    unsigned int compilerVersion,
    bool strict_iso
) PCB_Nonnull_Arg(1);
#ifndef PCB_build_flags_diagnostics_current_default
#ifdef __cplusplus
#define PCB_build_flags_diagnostics_current_default(cstrs) \
    PCB_build_flags_diagnostics_default(cstrs, PCB_COMPILER_RT_CURRENT, true, PCB_COMPILER_VERSION, PCB_STRICT_ISO)
#else
#define PCB_build_flags_diagnostics_current_default(cstrs) \
    PCB_build_flags_diagnostics_default(cstrs, PCB_COMPILER_RT_CURRENT, false, PCB_COMPILER_VERSION, PCB_STRICT_ISO)
#endif //C++?
#endif //PCB_build_flags_diagnostics_current_default
/**
 * @brief Returns the preferred extension of the provided `c`ompiler for object files.
 * Defaults to ".o" for unknown compilers.
 * The returned view points to a static read-only null-terminated string.
 */
PCBAPI PCB_FS_StringView PCBCALL PCB_build_preferred_obj_file_ext(PCB_Compiler_RT c) PCB_ConstFn;

/**
 * @brief Initializes the passed `context`.
 *
 * @param options PCB_BuildOptions OR'ed together
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CENOMEM: Insufficient memory.
 * @sa PCB_BuildContext_configure
 */
PCBAPI PCB_Status PCBCALL PCB_BuildContext_init(
    PCB_BuildContext *context,
    PCB_BuildOptions options
) PCB_Nonnull_Arg(1);
/**
 * @brief Configure the passed `context`.
 * `context` is assumed to be initialized via `PCB_BuildContext_init`.
 *
 * If `context->target`'s fields indicate "unknown", the architecture & platform
 * fields are set to `PCB_ARCH_RT_CURRENT` & `PCB_PLATFORM_RT_CURRENT` respectively.
 *
 * If the build type is set to `PCB_BUILDTYPE_DYNAMICLIB` prior to calling
 * this function, a compilation flag is added to only export symbols
 * marked as "public" (in ELF terminology, with default visibility,
 * __declspec(dllexport) on Windows).
 *
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 * On error, the returned status can hold the following domain-code pairs:
 * - Common domain:
 *   - PCB_CENOMEM: Insufficient memory.
 */
PCBAPI PCB_Status PCBCALL PCB_BuildContext_configure(
    PCB_BuildContext *context,
    PCB_BuildOptions options
) PCB_Nonnull_Arg(1);
/**
 * @brief Create a PCB_BuildContext struct.
 *
 * This function exists for lazy users. It is generally
 * recommended to zero-initialize a `PCB_BuildContext`
 * and pass it to `PCB_BuildContext_init`, because it
 * allows for detecting initialization errors.
 *
 * @param flags PCB_BuildOptions OR'ed together
 * @return an initialized `PCB_BuildContext` struct.
 * Keep in mind that this function may silently fail,
 * which can cause subtle bugs.
 */
PCBAPI PCB_BuildContext PCBCALL PCB_BuildContext_create(PCB_BuildOptions options);
/**
 * @brief Resets `context` so it can be used in another build.
 * Equivalent to `PCB_BuildContext_reset_opt` with a zero-initialized `*opt`.
 */
PCBAPI void PCBCALL PCB_BuildContext_reset(PCB_BuildContext* context) PCB_Nonnull_Arg(1);
/**
 * @brief Resets `context` so it can be used in another build.
 * The additional `opt` structure contains additional information about which
 * fields to reset (or not) and how that differ from the default reset behavior.
 * By default, all fields are reset.
 * To reset using default options, pass a zeroed-out `*opt`
 * or use `PCB_BuildContext_reset`.
 */
PCBAPI void PCBCALL PCB_BuildContext_reset_opt(
    PCB_BuildContext* context,
    const PCB_BuildContext_ResetOptions* opt
) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Destroys the passed `context`.
 * Frees any memory allocated by PCB functions that
 * accept a `PCB_BuildContext` struct 
 * and resets every field to 0.
 *
 * Note that if you allocated memory in this structure
 * manually, you have to also free it manually.
 *
 * @param context build context
 */
PCBAPI void PCBCALL PCB_BuildContext_destroy(PCB_BuildContext* context) PCB_Nonnull_Arg(1);
PCBAPI PCB_Status PCBCALL PCB_needsRebuild(const char *src, const char *out) PCB_Nonnull_Arg(1, 2);
PCBAPI PCB_Status PCBCALL PCB_needsRebuild_ne(const PCB_FS_char *src, const PCB_FS_char *out) PCB_Nonnull_Arg(1, 2);
/**
 * @brief Build the target stored in `context`.
 * @return `PCB_OK()` on success; check with `PCB_ISOK()`.
 *
 * There are way too many error conditions that can occur and you most likely
 * a) don't care about literally all of them;
 * b) either can't recover or want to blindly continue execution.
 *
 * Moreover, this API is meant for use in a human-centric environment with visual
 * or otherwise direct access to logs. All meaningful errors are logged internally.
 *
 * As such, errors that are returned are largely undocumented.
 *
 * From the ones that you may actually care about:
 * - The PCB/build domain contains error values related to the build process.
 *   See `PCB_STATUS_DOMAIN_PCB_BUILD` for details.
 */
PCBAPI PCB_Status PCBCALL PCB_build_fromContext(PCB_BuildContext* context);
/**
 * @brief This function does some nice shit, like
 * automatically rebuilding the build system.
 *
 * To use it, simply put it as the first thing in main:
 * ```c
int main(int argc, char *argv[]) {
    PCB_REBUILD_THIS_SHIT(argc, argv);
    ...
}
```
 * After that and building the file, every subsequent change will be
 * detected and the file will be automatically rebuilt when the program is ran.
 * This way, you only need to build the build system manually once.
 *
 * The idea is shamelessly stole-I mean inspired by tsoding's nob.h's
 * "Go Rebuild Urself™ Technology" due to its utter brilliance.
 *
 * It is recommended to not use this function directly as it is
 * subject to change and sort of clunky. The vast majority of use cases are
 * handled by `PCB_REBUILD_THIS_SHIT`.
 *
 * @param src path/to/the/file to be rebuilt, only relevant if it
 * calls this function as the first statement in main(int, char*[]),
 * using it outside that will provide strange results.
 */
PCBAPI void PCBCALL PCB_rebuild_shit(int argc, char** argv, const char* src) PCB_Nonnull_Arg(2, 3);

//name shamelessly stolen from nob.h...or not
#ifndef PCB_REBUILD_THIS_SHIT
#define PCB_REBUILD_THIS_SHIT(argc, argv) PCB_rebuild_shit(argc, argv, __FILE__)
#endif //PCB_REBUILD_THIS_SHIT


/* --------------------------------------------------------------- */
/*--------------------  libc fallbacks  ---------------------------*/
/* --------------------------------------------------------------- */

#ifndef PCB_memcpy
PCBAPI void* PCBCALL PCB_memcpy(
    void* PCB_restrict dest, const void* PCB_restrict src, size_t n
) PCB_Nonnull_Arg(1, 2) PCB_Nonnull_Return;
#endif //PCB_memcpy unavailable externally

#ifndef PCB_memmove
PCBAPI void* PCBCALL PCB_memmove(
    void* dest, const void* src, size_t n
) PCB_Nonnull_Arg(1, 2) PCB_Nonnull_Return;
#endif //PCB_memmove unavailable externally

#ifndef PCB_memset
PCBAPI void* PCBCALL PCB_memset(
    void* dest, int v, size_t n
) PCB_Nonnull_Arg(1) PCB_Nonnull_Return;
#endif //PCB_memset unavailable externally

#ifndef PCB_memcmp
PCBAPI int PCBCALL PCB_memcmp(
    const void* p1, const void* p2, size_t n
) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
#endif //PCB_memcmp

#ifndef PCB_strcmp
PCBAPI int PCBCALL PCB_strcmp(const char *s1, const char *s2) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
#endif //PCB_strcmp

#ifndef PCB_strncmp
PCBAPI int PCBCALL PCB_strncmp(const char *s1, const char *s2, size_t n) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
#endif //PCB_strncmp

#ifndef PCB_strncasecmp
PCBAPI int PCBCALL PCB_strncasecmp(const char *s1, const char *s2, size_t n) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
#endif //PCB_strncasecmp

#ifndef PCB_strlen
PCBAPI size_t PCBCALL PCB_strlen(const char *s) PCB_Nonnull_Arg(1) PCB_PureFn;
#endif //PCB_strlen

#ifndef PCB_strnlen
PCBAPI size_t PCBCALL PCB_strnlen(const char *s, size_t n) PCB_Nonnull_Arg(1) PCB_PureFn;
#endif //PCB_strnlen

#ifndef PCB_wmemcmp
PCBAPI int PCBCALL PCB_wmemcmp(const wchar_t *s1, const wchar_t *s2, size_t n) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
#endif //PCB_wmemcmp

#ifndef PCB_wcscmp
PCBAPI int PCBCALL PCB_wcscmp(const wchar_t *s1, const wchar_t *s2) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
#endif //PCB_wcscmp

#ifndef PCB_wcsncmp
PCBAPI int PCBCALL PCB_wcsncmp(const wchar_t *s1, const wchar_t *s2, size_t n) PCB_Nonnull_Arg(1, 2) PCB_PureFn;
#endif //PCB_wcsncmp

#ifndef PCB_wcslen
PCBAPI int PCBCALL PCB_wcslen(const wchar_t *s) PCB_Nonnull_Arg(1) PCB_PureFn;
#endif //PCB_wcslen

#ifndef PCB_wcsnlen
PCBAPI size_t PCBCALL PCB_wcsnlen(const wchar_t *s, size_t n) PCB_Nonnull_Arg(1) PCB_PureFn;
#endif //PCB_wcsnlen

#ifndef PCB_isspace
PCBAPI int PCBCALL PCB_isspace(int ch);
#endif //PCB_isspace

#if !defined(PCB__ASSERT_HANDLED)
PCBAPI PCB_Noreturn void PCBCALL PCB__assert_fail(
    const char* exprStr, const char* file, unsigned int line, const char* func
);
#endif //PCB_HAS_ASSERT_H

#endif //PCB_NO_DECLARATIONS

#if !PCB_ENDIANNESS_KNOWN_AT_COMPILE_TIME
static PCB_ForceInline int PCB_getEndianness(void) {
#if USHRT_MAX > UCHAR_MAX
    unsigned short
#elif UINT_MAX > UCHAR_MAX
    unsigned int
#elif ULONG_MAX > UCHAR_MAX
    unsigned long
#elif ULLONG_MAX > UCHAR_MAX
    unsigned long long
#else
#error "WTF is this architecture? No type is larger than char. Won't be able to determine endianness."
    void
#endif //pick an integer type that is strictly larger than 1 byte (whatever 1 byte is)
    dummy = 1;
    return *(unsigned char*)&dummy == 1 ? PCB_LITTLE_ENDIAN : PCB_BIG_ENDIAN;
}
#endif //PCB_ENDIANNESS_KNOWN_AT_COMPILE_TIME


//Section 3: Implementation

#ifdef PCB_IMPLEMENTATION

#ifndef PCB_IMPLEMENTATION_LOG
#define PCB_IMPLEMENTATION_LOG
#endif //PCB_IMPLEMENTATION_LOG

#ifndef PCB_IMPLEMENTATION_ERR
#define PCB_IMPLEMENTATION_ERR
#endif //PCB_IMPLEMENTATION_ERR

#ifndef PCB_IMPLEMENTATION_FS
#define PCB_IMPLEMENTATION_FS
#endif //PCB_IMPLEMENTATION_FS

#ifndef PCB_IMPLEMENTATION_IO
#define PCB_IMPLEMENTATION_IO
#endif //PCB_IMPLEMENTATION_IO

#ifndef PCB_IMPLEMENTATION_STRING
#define PCB_IMPLEMENTATION_STRING
#endif //PCB_IMPLEMENTATION_STRING

#ifndef PCB_IMPLEMENTATION_PROCESS
#define PCB_IMPLEMENTATION_PROCESS
#endif //PCB_IMPLEMENTATION_PROCESS

#ifndef PCB_IMPLEMENTATION_ARENA
#define PCB_IMPLEMENTATION_ARENA
#endif //PCB_IMPLEMENTATION_ARENA

#ifndef PCB_IMPLEMENTATION_BUILD
#define PCB_IMPLEMENTATION_BUILD
#endif //PCB_IMPLEMENTATION_BUILD

#ifndef PCB_IMPLEMENTATION_LIBC_FALLBACKS
#define PCB_IMPLEMENTATION_LIBC_FALLBACKS
#endif //PCB_IMPLEMENTATION_LIBC_FALLBACKS

#endif //PCB_IMPLEMENTATION

#if defined(PCB_IMPLEMENTATION_LOG) || defined(PCB_IMPLEMENTATION_ERR) || \
    defined(PCB_IMPLEMENTATION_FS)  || defined(PCB_IMPLEMENTATION_IO) || \
    defined(PCB_IMPLEMENTATION_STRING) || \
    defined(PCB_IMPLEMENTATION_PROCESS) || defined(PCB_IMPLEMENTATION_ARENA) || \
    defined(PCB_IMPLEMENTATION_BUILD)
#define PCB_IMPLEMENTATION_ANY
#endif //Any implementation (except libc fallbacks) requested

#if defined(PCB_IMPLEMENTATION_STRING)
#if PCB_ARCH_x86_64 || PCB_ARCH_x86
//https://stackoverflow.com/questions/11228855/header-files-for-x86-simd-intrinsics
#include <smmintrin.h>
#endif //x86(_64)
#endif //This header tanks compile times, only #include it if actually needed


#ifdef PCB_IMPLEMENTATION_ANY
/*
 * Lacks support for a whole lot of features.
 * Variadic macros, "//" comments, mixing declarations with code,
 * declaring variables in for loops, `__func__`, comments after `#endif`,
 * compound literals, `va_copy` and various others.
 * Variadic macros and `__func__` are a hard requirement.
 */
#if !defined(__STDC_VERSION__) && !defined(__cplusplus)
#error "C89 is not supported"
#endif //C89/90?

#ifdef PCB_HAS_STDIO_H
#include <stdio.h>
#endif //PCB_HAS_STDIO_H
#ifdef PCB_HAS_STDLIB_H
#include <stdlib.h>
#endif //PCB_HAS_STDLIB_H
#if defined(PCB_HAS_STRING_H) && defined(PCB_NO_INLINE_EXPORTS)
#include <string.h>
#endif //PCB_HAS_STRING_H && <otherwise already included>
#ifdef PCB_HAS_WCHAR_H
#include <wchar.h>
#endif //PCB_HAS_WCHAR_H
#ifdef PCB_HAS_ERRNO_H
#include <errno.h>
#endif //PCB_HAS_ERRNO_H
#ifdef PCB_HAS_INTTYPES_H
#include <inttypes.h>
#endif //PCB_HAS_INTTYPES_H
#ifdef PCB_HAS_CTYPE_H
#include <ctype.h>
#endif //PCB_HAS_CTYPE_H
#ifdef PCB_HAS_TIME_H
#include <time.h>
#endif //PCB_HAS_TIME_H


#if PCB_PLATFORM_WINDOWS
#include <winternl.h>
#include <winnt.h>
#include <winbase.h>
#include <wingdi.h>
#include <wincon.h>

//nstatus.h isn't universally available with all Windows compilers, so
//we need to define these constants locally.
//See http://msdn.microsoft.com/en-us/library/cc704588.aspx.
#define PCB__NTSTATUS_SUCCESS (NTSTATUS)0x00000000
#define PCB__NTSTATUS_USER_APC (NTSTATUS)0x000000C0
#define PCB__NTSTATUS_ALERTED (NTSTATUS)0x00000101
#define PCB__NTSTATUS_TIMEOUT (NTSTATUS)0x00000102
#define PCB__NTSTATUS_OBJECT_NAME_NOT_FOUND (NTSTATUS)0xC0000034
#define PCB__NTSTATUS_ACCESS_DENIED (NTSTATUS)0xC0000022
#define PCB__NTSTATUS_ACCESS_VIOLATION (NTSTATUS)0xC0000005
#define PCB__NTSTATUS_NO_MEMORY (NTSTATUS)0xC0000017
#define PCB__NTSTATUS_BROKEN_PIPE (NTSTATUS)0xC000014B
#define PCB__NTSTATUS_INVALID_HANDLE (NTSTATUS)0xC0000008
#define PCB__NTSTATUS_DISK_QUOTA_EXCEEDED (NTSTATUS)0xC0000802
#define PCB__NTSTATUS_DISK_FULL (NTSTATUS)0xC000007F
#define PCB__NTSTATUS_NOT_A_DIRECTORY (NTSTATUS)0xC0000103
#define PCB__NTSTATUS_TOO_MANY_OPENED_FILES (NTSTATUS)0xC000011F
#define PCB__NTSTATUS_NOT_IMPLEMENTED (NTSTATUS)0xC0000002
#define PCB__NTSTATUS_MEDIA_WRITE_PROTECTED (NTSTATUS)0xC00000A2

//Defined as such in MinGW 16.1.0 headers, but not in MSVC headers.
#define PCB__NtCurrentProcess() PCB_reinterpret_cast(HANDLE)((LONG_PTR)-1)

#elif PCB_PLATFORM_POSIX
#ifdef PCB_HAS_STRINGS_H
#include <strings.h>
#endif //PCB_HAS_STRINGS_H
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/utsname.h>

//See https://www.gnu.org/software/gnulib/manual/html_node/fcntl_002eh.html.
#if (defined(AT_FDCWD) && AT_FDCWD+0 == -1) || !defined(AT_FDCWD)
#define PCB__AT_FDCWD (-2)
#else
#define PCB__AT_FDCWD AT_FDCWD
#endif

#if PCB_PLATFORM_LINUX
#include <sys/syscall.h>
#include <linux/sched.h>
#include <sched.h>
#include <poll.h>
#endif //Linux-specific headers
#endif //platforms-specific headers

#ifdef __SANITIZE_ADDRESS__
#include <sanitizer/asan_interface.h>
#endif //ASan

/* ---------------------------------------------------------------- */
/* ------------------------ Private macros ------------------------ */
/* ---------------------------------------------------------------- */
#define PCB__defer_l(val, label) PCB_defer_varl(result, val, label)
#define PCB__return_defer(val)   PCB_defer_varl(result, val, defer)
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG
#define PCB__Pragma_Suppress_enumeration_value_not_handled_in_switch() \
PCB_PushDiagnostics() \
PCB_IgnoreDiagnostic("-Wswitch-enum")
#define PCB__Pragma_No_Suppress_enumeration_value_not_handled_in_switch() \
PCB_PopDiagnostics()
#else
#define PCB__Pragma_Suppress_enumeration_value_not_handled_in_switch()
#define PCB__Pragma_No_Suppress_enumeration_value_not_handled_in_switch()
#endif


#define PCB__BUG(msg) do { \
    PCB_log(PCB_LOGLEVEL_FATAL, "%s:%d:%s: BUG: %s", __FILE__, __LINE__, __func__, msg); \
    PCB_abort(); \
} while(0)

#ifdef PCB_DEBUG_SELF
#define PCB__logTrace(...) PCB_logTrace(__VA_ARGS__)
#else
#define PCB__logTrace(...)
#endif //PCB_DEBUG_SELF

#if defined(PCB_DEBUG_SELF) && PCB_DEBUG_SELF+0
#define PCB__logDebug(...) PCB_logDebug(__VA_ARGS__)
#else
#define PCB__logDebug(...)
#endif //PCB_DEBUG_SELF

#if PCB_PLATFORM_POSIX
static struct {
    struct utsname strings;
    struct {
        uint32_t major, minor, patch;
    } version;
} PCB__SYSTEM_INFO = PCB_ZEROED;

PCB_InitFn(PCB__SYSTEM_INFO_GET) {
    int ret = uname(&PCB__SYSTEM_INFO.strings);
    if(ret < 0) return; //only EFAULT is possible, maybe we should _exit?
#if PCB_PLATFORM_AIX
    //https://www.ibm.com/docs/en/aix/7.2.0?topic=u-uname-command
    PCB__SYSTEM_INFO.version.major = PCB__SYSTEM_INFO.strings.version[0] - '0';
    PCB__SYSTEM_INFO.version.minor = PCB__SYSTEM_INFO.strings.release[0] - '0';
#else
    const unsigned char *C = (const unsigned char*)PCB__SYSTEM_INFO.strings.
#if PCB_PLATFORM_SOLARIS
        //uname -r on Solaris doesn't give enough information, but -v does.
        //See https://blogs.oracle.com/solaris/whats-in-a-uname- and "Solaris version check".
        version;
#else
        release;
#endif
    uint32_t v;

    //6.14.3-whatever
    //^
    v = 0;
    for(; *C >= '0' && *C <= '9'; C++) { v = v*10 + (*C - '0'); }
    PCB__SYSTEM_INFO.version.major = v;
    if(*C != '.') return;
    C++;

    //6.14.3-whatever
    //  ^
    v = 0;
    for(; *C >= '0' && *C <= '9'; C++) { v = v*10 + (*C - '0'); }
    PCB__SYSTEM_INFO.version.minor = v;
    //on some systems (like Sun) version returned in uname(2) lacks the patch component.
    //See https://man.freebsd.org/cgi/man.cgi?query=uname&sektion=1&manpath=SunOS+5.8
    if(*C != '.') return;
    C++;

    //6.14.3-whatever
    //     ^
    v = 0;
    for(; *C >= '0' && *C <= '9'; C++) { v = v*10 + (*C - '0'); }
    PCB__SYSTEM_INFO.version.patch = v;
    //We only care about kernel version (for now at least).
    //And holy hell, there's so much C++ here!
#endif
}

PCB_Unused static int PCB__SYSTEM_INFO_vercmp(
    uint32_t major, uint32_t minor, uint32_t patch
) {
    if(PCB__SYSTEM_INFO.version.major > major) return 1;
    if(PCB__SYSTEM_INFO.version.major < major) return -1;
    if(PCB__SYSTEM_INFO.version.minor > minor) return 1;
    if(PCB__SYSTEM_INFO.version.minor < minor) return -1;
    if(PCB__SYSTEM_INFO.version.patch > patch) return 1;
    if(PCB__SYSTEM_INFO.version.patch < patch) return -1;
    return 0;
}

#ifdef PCB_IMPLEMENTATION_PROCESS
#if PCB_PLATFORM_LINUX
static bool PCB__Linux_has_pidfd(void) {
    return (PCB__SYSTEM_INFO.version.major > 5 || (
        PCB__SYSTEM_INFO.version.major == 5 &&
        PCB__SYSTEM_INFO.version.minor >= 3
    ));
}
#endif //Linux-specific

static bool PCB__POSIX_has_fexecve(void) {
    //https://www.gnu.org/software/gnulib/manual/html_node/fexecve.html
#if PCB_PLATFORM_LINUX
    return true;
#elif PCB_PLATFORM_FREEBSD
    return PCB__SYSTEM_INFO.version.major >= 8;
#elif PCB_PLATFORM_NETBSD
    //https://man.netbsd.org/NetBSD-10.0/execve.2
    return PCB__SYSTEM_INFO.version.major >= 10;
#elif PCB_PLATFORM_SOLARIS
    //https://docs.oracle.com/cd/E23824_01/index.html
    return PCB__SYSTEM_INFO.version.major >= 11;
#elif PCB_PLATFORM_AIX
    //https://www.ibm.com/docs/en/aix/5.3.0?topic=aix-older-versions
    return PCB__SYSTEM_INFO.version.major >= 7;
#else
    return false;
#endif //platforms
}
#endif //PCB_IMPLEMENTATION_PROCESS
#elif PCB_PLATFORM_WINDOWS
static struct {
    OSVERSIONINFOEXW version;
    bool initialized;
} PCB__SYSTEM_INFO = PCB_ZEROED;

static void PCB__SYSTEM_INFO_GET(void) {
    if(PCB__SYSTEM_INFO.initialized) return;
    PCB__SYSTEM_INFO.version.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    //Should always be mapped, be we're paranoid.
    if(ntdll == NULL) return;
    //https://stackoverflow.com/questions/36543301/detecting-windows-10-version
    //Return value should be NTSTATUS, but we don't want to impose any particular
    //value of _WIN32_WINNT, so LONG, which is the same as NTSTATUS, is used.
    typedef LONG (WINAPI *RtlGetVersion_pfn)(OSVERSIONINFOW*);
    RtlGetVersion_pfn rtlGetVersion;
    FARPROC proc = GetProcAddress(ntdll, "RtlGetVersion");
    if(proc == NULL) return;

    PCB_static_assert(sizeof(proc) == sizeof(rtlGetVersion),);
    PCB_memcpy(&rtlGetVersion, &proc, sizeof(proc)); //direct `=` breaks strict aliasing
    rtlGetVersion((OSVERSIONINFOW*)&PCB__SYSTEM_INFO.version);

    PCB__SYSTEM_INFO.initialized = true;
}

bool PCB_Windows_can_opt_out_of_MAX_PATH(void) {
    PCB__SYSTEM_INFO_GET();
    const OSVERSIONINFOEXW *v = &PCB__SYSTEM_INFO.version;
    if(v->dwMajorVersion > 10) return true;
    if(v->dwMajorVersion == 10 && v->dwBuildNumber >= 14393) return true;
    return false;
}

bool PCB_Windows_running_under_WINE(void) {
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    return ntdll != NULL && GetProcAddress(ntdll, "wine_get_version") != NULL;
}
#endif //platform-specific version checks

#if PCB_ARCH_x86_64 || PCB_ARCH_x86
typedef struct {
    int manufacturer_id[4];
    int processor_info_and_features[4];
    int extended_features[3][4];
    int extended_proc_info[4];
} PCB__Cpuid;
PCB_alignas_cacheline static PCB__Cpuid PCB__cpuid;

PCB_InitFn(PCB__cpuid_get) {
    PCB_cpuid(PCB__cpuid.manufacturer_id, 0x0, 0x0);
    PCB_cpuid(PCB__cpuid.processor_info_and_features, 0x1, 0x0);
    for(int ecx = 0; ecx < 3; ecx++)
        PCB_cpuid(PCB__cpuid.extended_features[ecx], 0x7, ecx);
    PCB_cpuid(PCB__cpuid.extended_proc_info, 0x80000001, 0x0);
}
#endif //cpuid is really slow and we need to check CPU info in hot loops, cache it.
       //For now private.

#if PCB_PLATFORM_WINDOWS
typedef NTSTATUS (NTAPI *PCB__NtCreateFile_pfn)(
    HANDLE* FileHandle,
    ACCESS_MASK DesiredAccess,
    OBJECT_ATTRIBUTES* ObjectAttributes,
    IO_STATUS_BLOCK* IoStatusBlock,
    LARGE_INTEGER* AllocationSize,
    ULONG FileAttributes,
    ULONG ShareAccess,
    ULONG CreateDisposition,
    ULONG CreateOptions,
    void* EaBuffer,
    ULONG EaLength
);
typedef NTSTATUS (NTAPI *PCB__NtWriteFile_pfn)(
    HANDLE FileHandle,
    HANDLE Event,
    PIO_APC_ROUTINE ApcRoutine,
    void* ApcContext,
    IO_STATUS_BLOCK* IoStatusBlock,
    void* Buffer,
    ULONG Length,
    LARGE_INTEGER* ByteOffset,
    ULONG* Key
);
//Surprisingly, they have the same signature.
typedef PCB__NtWriteFile_pfn PCB__NtReadFile_pfn;
typedef ULONG (NTAPI *PCB__RtlNtStatusToDosError_pfn)(NTSTATUS Status);
typedef NTSTATUS (NTAPI *PCB__NtQueryInformationFile_pfn)(
    HANDLE FileHandle,
    IO_STATUS_BLOCK* IoStatusBlock,
    void* FileInformation,
    ULONG Length,
    FILE_INFORMATION_CLASS FileInformationClass
);
//Same here.
typedef PCB__NtQueryInformationFile_pfn PCB__NtSetInformationFile_pfn;
typedef NTSTATUS (NTAPI *PCB__NtFlushBuffersFile_pfn)(
    HANDLE FileHandle,
    IO_STATUS_BLOCK* IoStatusBLock
);
typedef NTSTATUS (NTAPI *PCB__NtFlushBuffersFileEx_pfn)(
    HANDLE FileHandle,
    ULONG Flags,
    void* Parameters,
    ULONG ParametersSize,
    IO_STATUS_BLOCK* IoStatusBLock
);
typedef NTSTATUS (NTAPI *PCB__NtDuplicateObject_pfn)(
    HANDLE SourceProcessHandle,
    HANDLE SourceHandle,
    HANDLE TargetProcessHandle,
    HANDLE *TargetHandle,
    ACCESS_MASK DesiredAccess,
    ULONG HandleAttributes,
    ULONG Options
);

typedef struct {
    PCB__NtCreateFile_pfn ntCreateFile;
    PCB__RtlNtStatusToDosError_pfn rtlNtStatusToDosError;
    PCB__NtReadFile_pfn ntReadFile;
    PCB__NtWriteFile_pfn ntWriteFile;
    PCB__NtQueryInformationFile_pfn ntQueryInformationFile;
    PCB__NtSetInformationFile_pfn ntSetInformationFile;
    PCB__NtFlushBuffersFile_pfn ntFlushBuffersFile;
    PCB__NtFlushBuffersFileEx_pfn ntFlushBuffersFileEx;
    PCB__NtDuplicateObject_pfn ntDuplicateObject;
} PCB__SysOps;

static PCB__SysOps PCB__sysops;

static void PCB__load_ntdll_pfns(void) {
    static bool loaded = false;
    if(loaded) return;
    PCB__SysOps *ops = &PCB__sysops;
    FARPROC proc;
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    //If ntdll isn't mapped, the process, or even the entire system, is beyond broken.
    if(ntdll == NULL) PCB_abort();

    proc = GetProcAddress(ntdll, "NtCreateFile");
    PCB_memcpy(&ops->ntCreateFile, &proc, sizeof(proc)); //direct `=` breaks strict aliasing

    proc = GetProcAddress(ntdll, "RtlNtStatusToDosError");
    PCB_memcpy(&ops->rtlNtStatusToDosError, &proc, sizeof(proc));

    proc = GetProcAddress(ntdll, "NtReadFile");
    PCB_memcpy(&ops->ntReadFile, &proc, sizeof(proc));

    proc = GetProcAddress(ntdll, "NtWriteFile");
    PCB_memcpy(&ops->ntWriteFile, &proc, sizeof(proc));

    proc = GetProcAddress(ntdll, "NtQueryInformationFile");
    PCB_memcpy(&ops->ntQueryInformationFile, &proc, sizeof(proc));

    proc = GetProcAddress(ntdll, "NtSetInformationFile");
    PCB_memcpy(&ops->ntSetInformationFile, &proc, sizeof(proc));

    proc = GetProcAddress(ntdll, "NtFlushBuffersFile");
    PCB_memcpy(&ops->ntFlushBuffersFile, &proc, sizeof(proc));

    proc = GetProcAddress(ntdll, "NtFlushBuffersFileEx");
    PCB_memcpy(&ops->ntFlushBuffersFileEx, &proc, sizeof(proc));

    proc = GetProcAddress(ntdll, "NtDuplicateObject");
    PCB_memcpy(&ops->ntDuplicateObject, &proc, sizeof(proc));

    loaded = true;
}
#endif //Windows-only shenanigans
#endif //PCB_IMPLEMENTATION_ANY

#ifdef PCB_IMPLEMENTATION_LIBC_FALLBACKS
#ifndef PCB_HAS_ERRNO_H
int errno_stub = 11;
#endif //PCB_HAS_ERRNO_H
#ifndef PCB_strcmp
int PCB_strcmp(const char *s1, const char *s2) {
    const unsigned char *x1 = (const unsigned char*)s1;
    const unsigned char *x2 = (const unsigned char*)s2;
    while(*x1 && *x1 == *x2) { ++x1; ++x2; }
    return (*x1 > *x2) - (*x1 < *x2);
}
#define PCB_strcmp PCB_strcmp
#endif //PCB_strcmp

#ifndef PCB_strncmp
int PCB_strncmp(const char *s1, const char *s2, size_t n) {
    const unsigned char *x1 = (const unsigned char*)s1;
    const unsigned char *x2 = (const unsigned char*)s2;
    while(n > 0 && *x1 && *x1 == *x2) { ++x1; ++x2; --n; }
    return n == 0 ? 0 : ((*x1 > *x2) - (*x1 < *x2));
}
#define PCB_strncmp PCB_strncmp
#endif //PCB_strncmp

#ifndef PCB_strncasecmp
static unsigned char PCB__tolower(unsigned char ch) { return (ch >= 'A' && ch <= 'Z') ? ch + 'a' - 'A' : ch; }

//https://stackoverflow.com/questions/7299119/source-code-for-strncasecmp-function
int PCB_strncasecmp(const char *s1, const char *s2, size_t n) {
    if(n == 0) return 0;
    const unsigned char *x1 = (const unsigned char*)s1;
    const unsigned char *x2 = (const unsigned char*)s2;
    while(n > 0 && PCB__tolower(*x1) == PCB__tolower(*x2)) { ++x1; ++x2; --n; }
    unsigned char c1 = PCB__tolower(*x1), c2 = PCB__tolower(*x2);
    return n == 0 ? 0 : ((c1 > c2) - (c1 < c2));
}
#define PCB_strncasecmp PCB_strncasecmp
#endif //PCB_strncasecmp

#ifndef PCB_strlen
size_t PCB_strlen(const char *s) {
    const char *cursor = s; while(*cursor++);
    return (size_t)(cursor - s);
}
#define PCB_strlen PCB_strlen
#endif //PCB_strlen

#ifndef PCB_strnlen
size_t PCB_strnlen(const char *s, size_t n) {
    const char *cursor = s;
    while(n > 0 && *cursor) { ++cursor; --n; }
    return (size_t)(cursor - s);
}
#define PCB_strnlen PCB_strnlen
#endif //PCB_strnlen

#ifndef PCB_memcpy
void* PCB_memcpy(void* PCB_restrict dest, const void* PCB_restrict src, size_t n) {
    char *d = (char*)dest;
    const char *s = (const char*)src;
    while(n > 0) *d++ = *s++, --n;
    return dest;
}
#define PCB_memcpy PCB_memcpy
#endif //PCB_memcpy

#ifndef PCB_memmove
void* PCB_memmove(void* dest, const void* src, size_t n) {
    char *d = (char*)dest;
    const char *s = (const char*)src;
    if(s < d && d < s + n) { //overlap check?
        s += n; d += n;
        while(n-- > 0) *--d = *--s;
    }
    else while(n-- > 0) *d++ = *s++;
    return dest;
}
#define PCB_memmove PCB_memmove
#endif //PCB_memmove

#ifndef PCB_memset
void* PCB_memset(void* s, int v, size_t n) {
    char *p = (char*)s;
    while(n-- > 0) *p++ = (char)v;
    return s;
}
#define PCB_memset PCB_memset
#endif //PCB_memset

#ifndef PCB_memcmp
int PCB_memcmp(const void* p1, const void* p2, size_t n) {
    const unsigned char *x1 = (const unsigned char*)p1;
    const unsigned char *x2 = (const unsigned char*)p2;
    while(*x1 == *x2 && n > 0) { ++x1; ++x2; --n; }
    return (*x1 > *x2) - (*x1 < *x2);
}
#define PCB_memcmp PCB_memcmp
#endif //PCB_memcmp

#ifndef PCB_wmemcmp
int PCB_wmemcmp(const wchar_t *s1, const wchar_t *s2, size_t n) {
    while(*s1 == *s2 && n > 0) { ++s1; ++s2; --n; }
    return (*s1 > *s2) - (*s1 < *s2);
}
#define PCB_wmemcmp PCB_wmemcmp
#endif //PCB_wmemcmp

#ifndef PCB_wcscmp
int PCB_wcscmp(const wchar_t *s1, const wchar_t *s2) {
    while(*s1 && *s1 == *s2) { ++s1; ++s2; }
    return (*s1 > *s2) - (*s1 < *s2);
}
#define PCB_wcscmp PCB_wcscmp
#endif //PCB_wcscmp

#ifndef PCB_wcsncmp
int PCB_wcsncmp(const wchar_t *s1, const wchar_t *s2, size_t n) {
    while(n > 0 && *s1 && *s1 == *s2) { ++s1; ++s2; --n; }
    return n == 0 ? 0 : ((*s1 > *s2) - (*s1 < *s2));
}
#define PCB_wcsncmp PCB_wcsncmp
#endif //PCB_wcsncmp

#ifndef PCB_wcslen
size_t PCB_wcslen(const wchar_t *s) {
    const wchar_t *cursor = s; while(*cursor) ++cursor;
    return (size_t)(cursor - s);
}
#define PCB_wcslen PCB_wcslen
#endif //PCB_wcslen

#ifndef PCB_wcsnlen
size_t PCB_wcsnlen(const wchar_t *s, size_t n) {
    const wchar_t *cursor = s;
    while(n > 0 && *cursor) { ++cursor; --n; }
    return (size_t)(cursor - s);
}
#define PCB_wcsnlen PCB_wcsnlen
#endif //PCB_wcsnlen

#ifndef PCB_isspace
int PCB_isspace(int ch) {
    switch(ch) {
        case ' ' : case '\t': case '\n':
        case '\r': case '\v': case '\f':
            return 1;
    } return 0;
}
#define PCB_isspace PCB_isspace
#endif //PCB_isspace

#if !defined(PCB__ASSERT_HANDLED)
void PCB__assert_fail(
    const char* exprStr, const char* file, unsigned int line, const char* func
) {
#if defined(PCB_HAS_STDIO_H) && defined(PCB_HAS_STDLIB_H)
    fprintf(stderr, "%s:%d:%s: assertion \"%s\" failed.", file, line, func, exprStr);
    abort();
#else
    (void)exprStr; (void)file; (void)line; (void)func;
#error "Assertions cannot be provided or are not implemented for the current platform."
}
#endif //sources of assertions
#endif //PCB_HAS_ASSERT_H
#endif //PCB_IMPLEMENTATION_LIBC_FALLBACKS


#if defined(PCB_IMPLEMENTATION_LOG) || defined(PCB_IMPLEMENTATION_ERR)
#ifndef PCB_fprintf
#error "PCB requires PCB_fprintf defined, but none is available. Perhaps you can't use libc, in which case you need to #define it manually."
#define PCB_fprintf(stream, fmt, ...) //stub
#endif //PCB_fprintf
#ifndef PCB_vfprintf
#define PCB_vfprintf(stream, fmt, args) //stub
#error "PCB requires PCB_vfprintf defined, but none is available. Perhaps you can't use libc, in which case you need to #define it manually."
#endif //PCB_vfprintf

#ifndef PCB_stdout
#define PCB_stdout 0 //stub
#error "PCB requires PCB_stdout, but none is available. Perhaps you can't use libc, in which case you need to #define it manually."
#endif //PCB_stdout
#ifndef PCB_stderr
#define PCB_stderr 0 //stub
#error "PCB requires PCB_stderr, but none is available. Perhaps you can't use libc, in which case you need to #define it manually."
#endif //PCB_stderr
#endif //PCB_IMPLEMENTATION_LOG, PCB_IMPLEMENTATION_ERR

#if defined(PCB_IMPLEMENTATION_LOG)
#ifndef PCB_fflush
#define PCB_fflush(stream) //stub
#error "PCB requires PCB_fflush, but none is available. Perhaps you can't use libc, in which case you need to #define it manually."
#endif //PCB_fflush
#endif //PCB_IMPLEMENTATION_LOG

//Section 3.1: Logging, messages, error handling
#ifdef PCB_IMPLEMENTATION_LOG
PCB_Aeqa PCB_check_aeqa(PCB_File f) {
    if(!PCB_File_isValid(f)) return PCB_AEQA_BAD_HANDLE;
#if PCB_PLATFORM_WINDOWS
    DWORD dw = GetFileType(f.handle);
    if(dw != FILE_TYPE_CHAR) { //TODO: similar checks as in POSIX version
        return PCB_AEQA_NO;
    }
    if(!GetConsoleMode(f.handle, &dw))
        return PCB_AEQA_OTHER_ERR;
    if(!SetConsoleMode(f.handle, dw | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        return PCB_AEQA_OTHER_ERR;
    return PCB_AEQA_YES;
#elif PCB_PLATFORM_POSIX
    struct stat s = PCB_ZEROED;
    if(fstat(f.handle, &s) < 0) switch(errno) {
      case EBADF: return PCB_AEQA_BAD_HANDLE;
      default:    return PCB_AEQA_OTHER_ERR;
    }
    if(S_ISREG(s.st_mode)) return PCB_AEQA_NO;
    if(S_ISDIR(s.st_mode)) return PCB_AEQA_NO;
    if(S_ISBLK(s.st_mode)) return PCB_AEQA_NO;
    //This should be impossible. After all, how in hell are you going to write(2) to a symlink?!
    if(S_ISLNK(s.st_mode)) return PCB_AEQA_NO;
    //A niche case where a child process' output is piped to the parent
    //where it's processed similarly to a terminal, but it's not a terminal.
    //This is rare, but possible, so we mark it as "possibly supported".
    if(S_ISFIFO(s.st_mode)) return PCB_AEQA_MAYBE;
    if(S_ISSOCK(s.st_mode)) return PCB_AEQA_MAYBE;
    if(!isatty(f.handle)) return PCB_AEQA_NO;
    //Assume that, if this refers to a terminal, then "supported".
    //May or may not actually be the case.
    //TODO: We should somehow distinguish physical serial output devices
    //like an Arduino from a terminal.
    return PCB_AEQA_YES;
#else
    //Assume no.
    //This disregards the infinite possibilities of embedded devices, but it's
    //simply not possible to determine support for all hardware/software.
    //Do this yourself if you care.
    return PCB_AEQA_NO;
#endif
}

void PCB_check_aeqa_std(PCB_Aeqa aeqa[2]) {
    aeqa[0] = PCB_check_aeqa(PCB_IO_get_stdout());
    aeqa[1] = PCB_check_aeqa(PCB_IO_get_stderr());
}

static const char* PCB__log_label(PCB_LogLevel level, PCB_Aeqa aeqa[2]) {
    switch(level) {
      case PCB_LOGLEVEL_NONE:
      case PCB_LOGLEVEL_NONE_NL:
        break;
      case PCB_LOGLEVEL_TRACE:
      case PCB_LOGLEVEL_TRACE_NL:
        if(aeqa[0] == PCB_AEQA_YES) return "[\033[38;5;238mTrace\033[0m] ";
        return "[Trace] ";
      case PCB_LOGLEVEL_DEBUG:
      case PCB_LOGLEVEL_DEBUG_NL:
        if(aeqa[0] == PCB_AEQA_YES) return "[\033[38;5;51mDebug\033[0m] ";
        return "[Debug] ";
      case PCB_LOGLEVEL_INFO:
      case PCB_LOGLEVEL_INFO_NL:
        return "[Info]  ";
      case PCB_LOGLEVEL_WARN:
      case PCB_LOGLEVEL_WARN_NL:
        if(aeqa[0] == PCB_AEQA_YES) return "[\033[38;5;214mWarn\033[0m]  ";
        return "[Warn]  ";
      case PCB_LOGLEVEL_ERROR:
      case PCB_LOGLEVEL_ERROR_NL:
        if(aeqa[1] == PCB_AEQA_YES) return "[\033[38;5;9mError\033[0m] ";
        return "[Error] ";
      case PCB_LOGLEVEL_FATAL:
      case PCB_LOGLEVEL_FATAL_NL:
        if(aeqa[1] == PCB_AEQA_YES) return "[\033[1m\033[38;5;1mFatal\033[0m] ";
        return "[Fatal] ";
      default: PCB_Unreachable;
    }
    return "";
}

void PCB_log(PCB_LogLevel level, const char* fmt, ...) {
    //TODO: Should probably be global.
    static PCB_Aeqa aeqa[2];
    if(aeqa[0] == PCB_AEQA_DUNNO || aeqa[1] == PCB_AEQA_DUNNO)
        PCB_check_aeqa_std(aeqa);

    const char* label = PCB__log_label(level, aeqa);

    va_list args;
    va_start(args, fmt);
    switch(level) {
      case PCB_LOGLEVEL_NONE:  case PCB_LOGLEVEL_NONE_NL:
      case PCB_LOGLEVEL_TRACE: case PCB_LOGLEVEL_TRACE_NL:
      case PCB_LOGLEVEL_DEBUG: case PCB_LOGLEVEL_DEBUG_NL:
      case PCB_LOGLEVEL_INFO:  case PCB_LOGLEVEL_INFO_NL:
      case PCB_LOGLEVEL_WARN:  case PCB_LOGLEVEL_WARN_NL:
        PCB_fprintf(PCB_stdout, "%s", label);
        PCB_vfprintf(PCB_stdout, fmt, args); break;
      case PCB_LOGLEVEL_ERROR: case PCB_LOGLEVEL_ERROR_NL:
      case PCB_LOGLEVEL_FATAL: case PCB_LOGLEVEL_FATAL_NL:
        PCB_fprintf(PCB_stderr, "%s", label);
        PCB_vfprintf(PCB_stderr, fmt, args); break;
      default: PCB_Unreachable;
    }
    va_end(args);
    switch(level) {
      case PCB_LOGLEVEL_NONE:  case PCB_LOGLEVEL_TRACE:
      case PCB_LOGLEVEL_DEBUG: case PCB_LOGLEVEL_INFO:
      case PCB_LOGLEVEL_WARN:
        PCB_fprintf(PCB_stdout, "\n"); break;
      case PCB_LOGLEVEL_ERROR: case PCB_LOGLEVEL_FATAL:
        PCB_fprintf(PCB_stderr, "\n"); break;
      case PCB_LOGLEVEL_NONE_NL:  case PCB_LOGLEVEL_TRACE_NL:
      case PCB_LOGLEVEL_DEBUG_NL: case PCB_LOGLEVEL_INFO_NL:
      case PCB_LOGLEVEL_WARN_NL:
#ifdef PCB_DEBUG
        PCB_fflush(PCB_stdout);
#endif  //explicitly flush if debugging is enabled
        //fallthrough since stderr isn't buffered
      case PCB_LOGLEVEL_ERROR_NL: case PCB_LOGLEVEL_FATAL_NL:
        break;
      default: PCB_Unreachable;
    }
}
#endif //PCB_IMPLEMENTATION_LOG


#ifdef PCB_IMPLEMENTATION_ERR
int PCB_GetError(void) {
#if PCB_PLATFORM_WINDOWS
    if(errno == 0) return (int)GetLastError();
    else return -errno;
#elif PCB_PLATFORM_POSIX
    return -errno;
#else
    return 0; //stub
#endif //platform
}

void PCB_ClearError(void) {
#if PCB_PLATFORM_WINDOWS
    SetLastError(0);
#endif //Windows scheiße
    errno = 0;
}

static bool PCB__strerror(int e, char *buf, size_t bufsize) {
#if defined(__STDC_LIB_EXT1__) || defined(__STDC_SECURE_LIB__)
    return strerror_s(buf, bufsize, e) == 0;
#else
    return (unsigned int)PCB_snprintf(buf, bufsize, "%s", strerror(e)) < bufsize;
#endif
}

static bool PCB__Status_toString_POSIX(int e, char *buf, size_t bufsize) {
#ifdef _GNU_SOURCE
    char *str = strerror_r(e, buf, bufsize);
    if(str != buf)
        return (unsigned int)PCB_snprintf(buf, bufsize, "%s", str) < bufsize;
    else return true; //no way to tell if it would fit or not
#elif defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE+0 >= 200112L
    int code = strerror_r(e, buf, bufsize), l;
    if(code < 0) code = errno; //glibc < 2.13
    if(code == 0) return true;
    //Stinky POSIX can't even guarantee that anything useful at all
    //was put into the buffer on error, despite many implementations doing so.
    //In the name of "portability" we have to therefore mindlessly waste
    //time overwriting it yet again so the caller (unlike us) doesn't
    //have to worry about the buffer being empty (or worse, containing garbage)
    //since they want to just report an error without all of the nonsense above.
    if(code == EINVAL) l = PCB_snprintf(buf, bufsize, "Unknown error %d", e);
    else l = PCB_snprintf(buf, bufsize, "No error information; buffer too small");
    return (unsigned int)l < bufsize;
#else
    return PCB__strerror(e, buf, bufsize);
#endif //this is really annoying...
}

#if PCB_PLATFORM_WINDOWS
static bool PCB__Status_toString_WinAPI(DWORD e, char *buf, size_t bufsize) {
    //Microsoft doesn't document behavior on error, but from looking at Wine's
    //implementation it seems that FormatMessageA may store nothing, so we
    //store a "degraded" message to always have something the user can interpret.
    (void)PCB_snprintf(buf, bufsize, "WinAPI error %lu", e);
    DWORD l = FormatMessageA(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, e, 0, buf, (DWORD)bufsize, NULL
    );
    if(l == 0) return false;
    return true;
}
#else
static bool PCB__Status_toString_WinAPI(uint32_t e, char *buf, size_t bufsize) {
    return (unsigned int)PCB_snprintf(buf, bufsize, "WinAPI error %u", e);
}
#endif //no WinAPI outside of Windows

static PCB_StringView PCB__Common_strerror(PCB_Common_Error e) {
    switch(e) {
      case PCB_CEOK:     return PCB_SV_LIT("Success");
      case PCB_CENOMEM:  return PCB_SV_LIT("Insufficient memory");
      case PCB_CEFAULT:  return PCB_SV_LIT("Bad memory address");
      case PCB_CEINVAL:  return PCB_SV_LIT("Invalid argument");
      case PCB_CESTUB:   return PCB_SV_LIT("Interface stubbed");
      case PCB_CEACCES:  return PCB_SV_LIT("Permission denied");
      case PCB_CENORES:  return PCB_SV_LIT("No such resource");
      case PCB_CE2BIG:   return PCB_SV_LIT("Too big");
      case PCB_CEEXIST:  return PCB_SV_LIT("Resource already exists");
      case PCB_CERDONLY: return PCB_SV_LIT("Resource is read-only");
      case PCB_CERANGE:  return PCB_SV_LIT("Value out of permitted range");
      case PCB_CEBADH:   return PCB_SV_LIT("Bad handle");
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_common(PCB_Common_Error e, char *buf, size_t bufsize) {
    const char *msg = PCB__Common_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown common error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}

static PCB_StringView PCB__IO_strerror(PCB_IO_Error e) {
    switch(e) {
      case PCB_IOERR_LOWLEVEL:          return PCB_SV_LIT("Low level I/O error");
      case PCB_IOERR_BROKEN_PIPE:       return PCB_SV_LIT("Broken pipe");
      case PCB_IOERR_NOT_SEEKABLE:      return PCB_SV_LIT("Data stream is not seekable");
      case PCB_IOERR_NOT_FLUSHABLE:     return PCB_SV_LIT("Data stream is not flushable");
      case PCB_IOERR_LOCKED:            return PCB_SV_LIT("Operation prevented by a lock");
      case PCB_IOERR_INVALID_ALIGNMENT: return PCB_SV_LIT("Invalid alignment");
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_IO(PCB_IO_Error e, char *buf, size_t bufsize) {
    const char *msg = PCB__IO_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown I/O error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}


static PCB_StringView PCB__FS_strerror(PCB_FS_Error e) {
    switch(e) {
      case PCB_FSERR_QUOTA:       return PCB_SV_LIT("Quota exceeded");
      case PCB_FSERR_INDIR_LIMIT: return PCB_SV_LIT("Too many indirections encountered");
      case PCB_FSERR_NO_SPACE:    return PCB_SV_LIT("No space left on the storage device");
      case PCB_FSERR_ISDIR:       return PCB_SV_LIT("Is a directory");
      case PCB_FSERR_NOTDIR:      return PCB_SV_LIT("Not a directory");
      case PCB_FSERR_ROFS:        return PCB_SV_LIT("Read-only filesystem");
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_FS(PCB_FS_Error e, char *buf, size_t bufsize) {
    const char *msg = PCB__FS_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown filesystem error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}

static PCB_StringView PCB__Net_strerror(PCB_Net_Error e) {
    switch(e) {
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_Net(PCB_Net_Error e, char *buf, size_t bufsize) {
    const char *msg = PCB__Net_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown filesystem error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}

static PCB_StringView PCB__Proc_strerror(PCB_Proc_Error e) {
    switch(e) {
      case PCB_PROCERR_LIMIT_FILE: return PCB_SV_LIT("Per-process limit of open files reached");
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_Proc(PCB_Proc_Error e, char *buf, size_t bufsize) {
    const char *msg = PCB__Proc_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown process error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}

static PCB_StringView PCB__OS_strerror(PCB_OS_Error e) {
    switch(e) {
      case PCB_OSERR_NOSYS:      return PCB_SV_LIT("System call not implemented");
      case PCB_OSERR_LIMIT_FILE: return PCB_SV_LIT("System limit of open files reached");
      case PCB_OSERR_LIMIT_PROC: return PCB_SV_LIT("System-imposed limit of processes reached");
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_OS(PCB_OS_Error e, char *buf, size_t bufsize) {
    const char *msg = PCB__OS_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown OS-wide error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}

static PCB_StringView PCB__Result_strerror(PCB_Result e) {
    switch(e) {
      case PCB_RESULT_SUCCESS: return PCB_SV_LIT("Success");
      case PCB_RESULT_BUFFER_TOO_SMALL: return PCB_SV_LIT("Buffer too small");
      case PCB_RESULT_TOCTOU:
        return PCB_SV_LIT("Time-of-check-time-of-use condition was detected");
      case PCB_RESULT_RESOURCE_MAY_HAVE_BEEN_LEAKED:
        return PCB_SV_LIT("Resource may have been leaked");
      case PCB_RESULT_COUNT:
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_PCB(PCB_Result e, char *buf, size_t bufsize) {
    const char *msg = PCB__Result_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown PCB error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}

static const char PCB_BUILD_RESULT_NO_SRC_STR[] = "No source specified";
static const char PCB_BUILD_RESULT_NO_NAME_1SRC_STR[] =
    "Builds with 1 source file require specifying the output name";
static const char PCB_BUILD_RESULT_NO_BUILD_PATH_STR[] = "No build path specified";
static const char PCB_BUILD_RESULT_NO_NAME_NON_COMP_STR[] =
    "Non-compilation builds require specifying the output name";


static PCB_StringView PCB__Build_Result_strerror(PCB_Build_Result e) {
    switch(e) {
      case PCB_BUILD_RESULT_SUCCESS: return PCB_SV_LIT("Success");
      case PCB_BUILD_RESULT_COMPILATION_ERROR: return PCB_SV_LIT("Compilation error");
      case PCB_BUILD_RESULT_ARCHIVAL_ERROR: return PCB_SV_LIT("Archival error");
      case PCB_BUILD_RESULT_LINKING_ERROR: return PCB_SV_LIT("Linking error");
      case PCB_BUILD_RESULT_NO_SRC: return PCB_SV_LIT(PCB_BUILD_RESULT_NO_SRC_STR);
      case PCB_BUILD_RESULT_NO_NAME_1SRC: return PCB_SV_LIT(PCB_BUILD_RESULT_NO_NAME_1SRC_STR);
      case PCB_BUILD_RESULT_NO_BUILD_PATH: return PCB_SV_LIT(PCB_BUILD_RESULT_NO_BUILD_PATH_STR);
      case PCB_BUILD_RESULT_NO_OBJ_TO_ARCHIVE: return PCB_SV_LIT("No object files to archive");
      case PCB_BUILD_RESULT_NO_OBJ_TO_LINK: return PCB_SV_LIT("No object files to link");
      case PCB_BUILD_RESULT_ILLEGAL_USER_STATE: return PCB_SV_LIT("Illegal user-provided state");
      case PCB_BUILD_RESULT_NO_NAME_NON_COMP: return PCB_SV_LIT(PCB_BUILD_RESULT_NO_NAME_NON_COMP_STR);
      default: return PCB_ZEROED_T(PCB_StringView);
    }
}

static bool PCB__Status_toString_PCB_build(PCB_Build_Result e, char *buf, size_t bufsize) {
    const char *msg = PCB__Build_Result_strerror(e).data;
    int required = msg == NULL
        ? PCB_snprintf(buf, bufsize, "Unknown PCB/build error %u", (unsigned int)e)
        : PCB_snprintf(buf, bufsize, "%s", msg);
    return (unsigned int)required < bufsize;
}

bool PCB_Status_toString(PCB_Status st, char* buf, size_t bufsize) {
    if(buf == NULL) return false;
    switch(st.domain) {
      case PCB_STATUS_DOMAIN_SUCCESS:
        return (unsigned int)PCB_snprintf(buf, bufsize, "Success") < bufsize;
      case PCB_STATUS_DOMAIN_COMMON:
        return PCB__Status_toString_common((PCB_Common_Error)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_C:
        return PCB__strerror((int)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_POSIX:
        return PCB__Status_toString_POSIX((int)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_WINAPI:
        return PCB__Status_toString_WinAPI(st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_IO:
        return PCB__Status_toString_IO((PCB_IO_Error)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_FS:
        return PCB__Status_toString_FS((PCB_FS_Error)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_NET:
        return PCB__Status_toString_Net((PCB_Net_Error)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_PROC:
        return PCB__Status_toString_Proc((PCB_Proc_Error)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_OS:
        return PCB__Status_toString_OS((PCB_OS_Error)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_PCB:
        return PCB__Status_toString_PCB((PCB_Result)st.code, buf, bufsize);
      case PCB_STATUS_DOMAIN_PCB_BUILD:
        return PCB__Status_toString_PCB_build((PCB_Build_Result)st.code, buf, bufsize);
      default:
        return (unsigned int)PCB_snprintf(
            buf, bufsize, "Unknown domain-code pair (%u, %u)", st.domain, st.code
        ) < bufsize;
    }
}

PCB_StringView PCB_Status_domain(PCB_Status st) {
    switch(st.domain) {
      case PCB_STATUS_DOMAIN_SUCCESS:   return PCB_SV_LIT("Success");
      case PCB_STATUS_DOMAIN_COMMON:    return PCB_SV_LIT("Common");
      case PCB_STATUS_DOMAIN_C:         return PCB_SV_LIT("ISO C");
      case PCB_STATUS_DOMAIN_POSIX:     return PCB_SV_LIT("POSIX");
      case PCB_STATUS_DOMAIN_WINAPI:    return PCB_SV_LIT("WinAPI");
      case PCB_STATUS_DOMAIN_IO:        return PCB_SV_LIT("I/O");
      case PCB_STATUS_DOMAIN_FS:        return PCB_SV_LIT("Filesystem");
      case PCB_STATUS_DOMAIN_NET:       return PCB_SV_LIT("Network");
      case PCB_STATUS_DOMAIN_PROC:      return PCB_SV_LIT("Process");
      case PCB_STATUS_DOMAIN_OS:        return PCB_SV_LIT("OS");
      case PCB_STATUS_DOMAIN_PCB:       return PCB_SV_LIT("PCB");
      case PCB_STATUS_DOMAIN_PCB_BUILD: return PCB_SV_LIT("PCB/build");
      default:                          return PCB_SV_LIT("Unknown");
    }
}

void PCB_Status_log(PCB_Status status, const char *fmt, ...) {
    //WinAPI error message have an implicit '\n'.
    const char *end = status.domain == PCB_STATUS_DOMAIN_WINAPI ? "" : "\n";
    char buf[256], *usermsg;
    va_list args;

    PCB_Status_toString(status, buf, sizeof(buf));
    va_start(args, fmt);
    usermsg = PCB_temp_vasprintf(fmt, args);
    if(usermsg == NULL) {
        PCB_fprintf(PCB_stderr, "[Error] ");
        PCB_vfprintf(PCB_stderr, fmt, args);
        PCB_fprintf(PCB_stderr, ": %s%s", buf, end);
    } else {
        PCB_log(PCB_LOGLEVEL_ERROR_NL, "%s: %s%s", usermsg, buf, end);
        PCB_temp_free(usermsg);
    }
    va_end(args);
}

PCB_StringView PCB_Common_strerror(PCB_Common_Error e) {
    PCB_StringView msg = PCB__Common_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}

PCB_StringView PCB_IO_strerror(PCB_IO_Error e) {
    PCB_StringView msg = PCB__IO_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}

PCB_StringView PCB_FS_strerror(PCB_FS_Error e) {
    PCB_StringView msg = PCB__FS_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}

PCB_StringView PCB_Net_strerror(PCB_Net_Error e) {
    PCB_StringView msg = PCB__Net_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}

PCB_StringView PCB_Proc_strerror(PCB_Proc_Error e) {
    PCB_StringView msg = PCB__Proc_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}

PCB_StringView PCB_OS_strerror(PCB_OS_Error e) {
    PCB_StringView msg = PCB__OS_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}
PCB_StringView PCB_Result_strerror(PCB_Result e) {
    PCB_StringView msg = PCB__Result_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}

PCB_StringView PCB_Build_Result_strerror(PCB_Build_Result e) {
    PCB_StringView msg = PCB__Build_Result_strerror(e);
    if(msg.data == NULL) return PCB_SV_LIT("Unknown error");
    return msg;
}
#endif //PCB_IMPLEMENTATION_ERR


//Section 3.2: Platform-independent (sort of) filesystem functions
#if defined(PCB_IMPLEMENTATION_FS) || defined(PCB_IMPLEMENTATION_PROCESS)
//Implementation of a lexical path normalizer for Windows.
#if PCB_PLATFORM_WINDOWS
static bool PCB__Windows_append_cp_w(PCB_WString* buf, uint32_t cp) {
    uint8_t cpl = PCB_GetUTF16Length_unchecked(cp);
    if(PCB_unlikely(buf->length + cpl > buf->capacity)) {
        size_t new_cap = buf->capacity*2;
        if(new_cap == 0) new_cap = 4;
        wchar_t* new_buf = (wchar_t*)PCB_temp_realloc(buf->data, new_cap*sizeof(*buf->data));
        if(new_buf == NULL) {
            PCB_temp_free(buf->data);
            return false;
        }
        buf->data = new_buf;
        buf->capacity = new_cap;
    }
    PCB_StoreUTF16Codepoint((PCB_char16*)(buf->data + buf->length), cp);
    buf->length += cpl;
    return true;
}

static bool PCB__Windows_append_cp(PCB_String* buf, uint32_t cp) {
    uint8_t cpl = PCB_GetUTF8Length_unchecked(cp);
    if(PCB_unlikely(buf->length + cpl > buf->capacity)) {
        size_t new_cap = buf->capacity*2;
        if(new_cap == 0) new_cap = 8;
        char* new_buf = (char*)PCB_temp_realloc(buf->data, new_cap*sizeof(*buf->data));
        if(new_buf == NULL) {
            PCB_temp_free(buf->data);
            return false;
        }
        buf->data = new_buf;
        buf->capacity = new_cap;
    }
    PCB_StoreUTF8Codepoint((PCB_char8*)buf->data + buf->length, cp);
    buf->length += cpl;
    return true;
}

static void PCB__bswap_FS_char(PCB_FS_char* path, size_t n) {
    while(n-- > 0) {
        PCB_FS_char c = *path;
        *path++ = (PCB_FS_char)((unsigned int)(c << 8) | (unsigned int)(c >> 8));
    }
}

typedef enum { //NOTE: some stupid header defines RELATIVE and ABSOLUTE
    PCB__WINDOWS_PATH_RELATIVE,
    PCB__WINDOWS_PATH_RELATIVE_DRIVE,
    PCB__WINDOWS_PATH_ABSOLUTE,
    PCB__WINDOWS_PATH_NT,
    PCB__WINDOWS_PATH_DRIVE,
    PCB__WINDOWS_PATH_DEVICE,
    PCB__WINDOWS_PATH_UNC,
} PCB__Windows_Path_Type;

static PCB__Windows_Path_Type PCB__Windows_path_getType(const char* path) {
    if( //drive letter
        ((path[0] >= 'A' && path[0] <= 'Z') ||
         (path[0] >= 'a' && path[0] <= 'z')) &&
        path[1] == ':'
    ) {
        //This one matters a LOT.
        //C:[^\].* is relative, but C:\.* is absolute.
        return (path[2] == '\\' || path[2] == '/')
            ? PCB__WINDOWS_PATH_DRIVE
            : PCB__WINDOWS_PATH_RELATIVE_DRIVE;
    }
    //absolute paths; treating '/' as root is a PCB extension
    else if(path[0] == '\\' || path[0] == '/') {
        if(path[1] == '\\' || path[1] == '/') { //device, NT, UNC
            if(path[2] == '.' && (path[3] == '\\' || path[3] == '/'))
                return PCB__WINDOWS_PATH_DEVICE;
            else if(path[2] == '?' && (path[3] == '\\' || path[3] == '/'))
                return PCB__WINDOWS_PATH_NT;
            else
                return PCB__WINDOWS_PATH_UNC;
        } else return PCB__WINDOWS_PATH_ABSOLUTE;
    } else return PCB__WINDOWS_PATH_RELATIVE;
}

static const char* PCB__Windows_append_UNC_server_share(
    PCB_WString* buf, const char* path
) {
    PCB_Codepoint cp;
    PCB_StringView sv = PCB_StringView_from_cstr(path);
    enum { SEP1, SERVER, SEP2, SHARE, DONE } state = SEP1;
    for(; sv.length > 0 && state != DONE; sv.data += cp.length, sv.length -= cp.length) {
        cp = PCB_StringView_GetCodepoint_unchecked(sv, 0);
        if(cp.code < 0) cp.code = 0xFFFD;
        else if(cp.code == '/') cp.code = '\\';

        if(cp.code == '\\') switch(state) {
            case SEP1: continue; //skip
            case SERVER: state = SEP2; break;
            case SEP2: continue; //skip
            case SHARE: state = DONE; break;
            case DONE:
          default: PCB_Unreachable;
        } else switch(state) {
            case SEP1: state = SERVER; break;
            case SERVER: break;
            case SEP2: state = SHARE; break;
            case SHARE: break;
            case DONE:
            default: PCB_Unreachable;
        }
        if(!PCB__Windows_append_cp_w(buf, (uint32_t)cp.code)) return NULL;
    }
    //NOTE: We could reject invalid paths like "\\server\", but it's probably
    //better for the system API/kernel to signal that.
    return sv.data;
}

static const char* PCB__Windows_append_device(
    PCB_WString* buf, const char* path
) {
    PCB_Codepoint cp;
    PCB_StringView sv = PCB_StringView_from_cstr(path);
    for(; sv.length > 0; sv.data += cp.length, sv.length -= cp.length) {
        cp = PCB_StringView_GetCodepoint_unchecked(sv, 0);
        if(cp.code < 0) cp.code = 0xFFFD;
        else if(cp.code == '\\' || cp.code == '/') {
            if(!PCB__Windows_append_cp_w(buf, '\\')) return NULL;
            return sv.data+1;
        }
        if(!PCB__Windows_append_cp_w(buf, (uint32_t)cp.code)) return NULL;
    }
    //NOTE: If we reached here, `path` was probably invalid (like "\\.\PIPE").
    return sv.data;
}

static bool PCB__Windows_append_NT_prefix(PCB_WString* buf) {
    const unsigned char prefix[] = {'\\','\\','?','\\'};
    PCB_Arr_forEach_it(prefix, c, const unsigned char)
        if(!PCB__Windows_append_cp_w(buf, *c)) return false;
    return true;
}

static const char* PCB__Windows_append_NT_namespace(
    PCB_WString* buf, const char* path
) {
    if( //drive letter
        ((path[0] >= 'A' && path[0] <= 'Z') ||
         (path[0] >= 'a' && path[0] <= 'z')) &&
        path[1] == ':' &&
        (path[2] == '\\' || path[2] == '/')
    ) {
        for(int _ = 0; _ < 2; _++)
            if(!PCB__Windows_append_cp_w(buf, (unsigned char)*path++)) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        return path;
    } else if(
        path[0] == 'U' && path[1] == 'N' && path[2] == 'C' &&
        (path[3] == '\\' || path[3] == '/')
    ) {
        for(int _ = 0; _ < 3; _++)
            if(!PCB__Windows_append_cp_w(buf, (unsigned char)*path++)) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        return PCB__Windows_append_UNC_server_share(buf, path);
    } else {
        return PCB__Windows_append_device(buf, path);
    }
}

static const char* PCB__Windows_path_to_NT_namespace(
    PCB_WString* buf, const char* path, PCB__Windows_Path_Type type
) {
    switch(type) {
      case PCB__WINDOWS_PATH_RELATIVE: return path;
      case PCB__WINDOWS_PATH_RELATIVE_DRIVE:
        if(!PCB__Windows_append_cp_w(buf, *path)) return NULL;
        if(!PCB__Windows_append_cp_w(buf, ':')) return NULL;
        return path + 2;
      case PCB__WINDOWS_PATH_ABSOLUTE:
        if(!PCB__Windows_append_cp_w(buf, '\\')) return NULL;
        return path + 1;
      case PCB__WINDOWS_PATH_NT:
        if(!PCB__Windows_append_NT_prefix(buf)) return NULL;
        return PCB__Windows_append_NT_namespace(buf, path+4);
      case PCB__WINDOWS_PATH_DEVICE:
        if(!PCB__Windows_append_NT_prefix(buf)) return NULL;
        return PCB__Windows_append_device(buf, path+4/*skip "\\.\"*/);
      case PCB__WINDOWS_PATH_DRIVE:
        if(!PCB__Windows_append_NT_prefix(buf)) return NULL;
        for(int _ = 0; _ < 2; _++)
            if(!PCB__Windows_append_cp_w(buf, (unsigned char)*path++)) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        return path;
      case PCB__WINDOWS_PATH_UNC: {
        const unsigned char prefix_unc[] = {'U','N','C','\\'};
        if(!PCB__Windows_append_NT_prefix(buf)) return NULL;
        PCB_Arr_forEach_it(prefix_unc, c, const unsigned char)
            if(!PCB__Windows_append_cp_w(buf, *c)) return NULL;
        return PCB__Windows_append_UNC_server_share(buf, path+2/*skip "\\"*/);
      }
      default: PCB_Unreachable;
    }
}

static const char* PCB__Windows_parse_and_append_prefix(
    PCB_WString* buf, const char* path, PCB__Windows_Path_Type type
) {
    //Supposedly some APIs still can't opt out despite this being a thing, smh.
    if(PCB_Windows_can_opt_out_of_MAX_PATH())
        return PCB__Windows_path_to_NT_namespace(buf, path, type);
    switch(type) {
      case PCB__WINDOWS_PATH_RELATIVE:
          return path;
      case PCB__WINDOWS_PATH_RELATIVE_DRIVE:
        if(!PCB__Windows_append_cp_w(buf, (unsigned char)*path++)) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, ':'))) return NULL;
        return path;
      case PCB__WINDOWS_PATH_ABSOLUTE:
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        return path;
      case PCB__WINDOWS_PATH_NT:
        if(!PCB__Windows_append_NT_prefix(buf)) return NULL;
        return PCB__Windows_append_NT_namespace(buf, path +4/*skip "\\?\"*/);
      case PCB__WINDOWS_PATH_DRIVE:
        if(!PCB__Windows_append_cp_w(buf, (unsigned char)*path++)) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (unsigned char)*path++)) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        return path;
      case PCB__WINDOWS_PATH_UNC:
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        return PCB__Windows_append_UNC_server_share(buf, path);
      case PCB__WINDOWS_PATH_DEVICE:
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '.'))) return NULL;
        if(!PCB__Windows_append_cp_w(buf, (++path, '\\'))) return NULL;
        return PCB__Windows_append_device(buf, path);
      default: PCB_Unreachable;
    }
}

static bool PCB__Windows_path_go_up(PCB_WString* buf, int_least32_t *toplevel_idx) {
    buf->length -= 2; //remove ".."
    //start prior to '\', if there is one; otherwise will get negative
    int_least32_t i = (int_least32_t)(uint_least32_t)buf->length - 2;
    int_least32_t toplevel_abs_idx = *toplevel_idx < 0 ? -*toplevel_idx : *toplevel_idx;
    while(i > toplevel_abs_idx && buf->data[i] != '\\') --i;
    if(i <= toplevel_abs_idx) {
        if(*toplevel_idx <= 0) {
            //Something was skipped. For example:
            //- "a\.."; "a\" needs to be removed;
            //- "..\a\.."; "a\" needs to be removed, but not "..\";
            if(buf->length > (uint_least32_t)toplevel_abs_idx) {
                buf->length = (uint_least32_t)toplevel_abs_idx;
                return true; //'\' cannot be added
            }
            buf->length += 2; //restore ".."
            //"..\" is added to the toplevel.
            //This is counted as negative because if it was
            //positive, encountering another "..\" would remove
            //it instead of stacking.
            *toplevel_idx -= 3;
            return false; //don't skip adding '\'
        } else {
            buf->length = (uint_least32_t)*toplevel_idx;
            return true; //would duplicate '\'
        }
    } else {
        buf->length = (uint_least32_t)i + 1;
        return true; //would duplicate '\'
    }
}
#endif //Windows only

const PCB_FS_char* PCB_toNativePath(const char* path) {
#if !PCB_PLATFORM_WINDOWS
    return path; //Already in native encoding.
#else
    PCB_CHECK(path == NULL, NULL);
    PCB_WString buf = PCB_ZEROED;
    PCB_Codepoint cp;
    PCB__Windows_Path_Type path_type = PCB__Windows_path_getType(path);

    //TODO: In multiple places there is a need to work with Unicode, which
    //requires conversion to a string view, which requires a call to strlen.
    //We should work with string views internally to avoid remeasuring.
    path = PCB__Windows_parse_and_append_prefix(&buf, path, path_type);
    if(path == NULL) return NULL;
    //"toplevel" is the position before which characters already in `buf`
    //will not be removed by any number of "..".
    //For "C:\..\", toplevel is "C:\"; ".." will not remove it.
    //If `buf` is empty, then there's no current top level, i.e. path is relative.
    //This value can go negative, meaning `path` is relative and there is some
    //unstrippable component, for "C:..\foo", toplevel is "C:..\".
    int_least32_t toplevel_idx = (int_least32_t)(uint_least32_t)buf.length;
    if(path_type == PCB__WINDOWS_PATH_RELATIVE_DRIVE) {
        PCB_assert(buf.length == 2);
        toplevel_idx = -2;
    }
    enum {
        PARSED_DIRSEP, //"[/\]+"
        PARSED_PATH_COMPONENT, //"foo"
        PARSED_PATH_COMPONENT_DOT, //"foo[.]"
        PARSED_PATH_COMPONENT_DOT2, //"foo[.].*"
        PARSED_DOT, //"[.]"
        PARSED_DOT2, //"[.][.]"
    } state = PARSED_DIRSEP;
    PCB_StringView sv = PCB_StringView_from_cstr(path);
    for(; sv.length > 0; sv.data += cp.length, sv.length -= cp.length) {
        cp = PCB_StringView_GetCodepoint_unchecked(sv, 0);
        uint32_t to_append = cp.code;
        if(cp.code < 0)         to_append = 0xFFFD;
        else if(cp.code == '/') to_append = '\\';
        if(to_append == '\\') switch(state) {
          case PARSED_DIRSEP: continue; //duplicate, skip
          case PARSED_PATH_COMPONENT: state = PARSED_DIRSEP; break;
          case PARSED_PATH_COMPONENT_DOT:
            state = PARSED_DIRSEP;
            --buf.length; //".\"
            break;
          case PARSED_PATH_COMPONENT_DOT2: state = PARSED_DIRSEP; break;
          case PARSED_DOT:
            --buf.length; continue;
          case PARSED_DOT2:
            state = PARSED_DIRSEP;
            if(PCB__Windows_path_go_up(&buf, &toplevel_idx)) continue;
            break;
          default: PCB_Unreachable;
        } else switch(state) {
          case PARSED_DIRSEP:
            if(to_append == '.') state = PARSED_DOT;
            else state = PARSED_PATH_COMPONENT;
            break;
          case PARSED_PATH_COMPONENT:
            if(to_append == '.') state = PARSED_PATH_COMPONENT_DOT;
            break;
          case PARSED_PATH_COMPONENT_DOT:
            state = PARSED_PATH_COMPONENT_DOT2;
            break;
          case PARSED_PATH_COMPONENT_DOT2:
            break;
          case PARSED_DOT:
            if(to_append == '.') state = PARSED_DOT2;
            else state = PARSED_PATH_COMPONENT;
            break;
          case PARSED_DOT2:
            state = PARSED_PATH_COMPONENT;
            break;
          default: PCB_Unreachable;
        }
        if(!PCB__Windows_append_cp_w(&buf, to_append)) return NULL;
    }
    switch(state) {
      case PARSED_DIRSEP: break;
      case PARSED_PATH_COMPONENT: //fallthrough
      case PARSED_PATH_COMPONENT_DOT: //fallthrough
      case PARSED_PATH_COMPONENT_DOT2: //fallthrough
      case PARSED_DOT:
        while(buf.length > 0) {
            wchar_t c = buf.data[buf.length-1];
            if(c == '.' || c == ' ') --buf.length;
            else break;
        }
        break;
      case PARSED_DOT2:
        if(PCB__Windows_path_go_up(&buf, &toplevel_idx)) break;
        if(!PCB__Windows_append_cp_w(&buf, '\\')) return NULL;
        break;
      default: PCB_Unreachable;
    }
    if(!PCB__Windows_append_cp_w(&buf, '\0')) return NULL;
    //Shrink the allocated buffer if we overallocated.
    //This cannot fail unless the temporary arena was destroyed by another thread.
    //Why would anyone in their right mind want to do that? No clue.
    //Will treat it as user bug.
    buf.data = (wchar_t*)PCB_temp_realloc(buf.data, buf.length*sizeof(*buf.data));
    PCB_assert(buf.data != NULL);
    //Windows specifically uses UTF-16LE.
    if(PCB_ENDIANNESS != PCB_LITTLE_ENDIAN) PCB__bswap_FS_char(buf.data, buf.length);
    return buf.data;
#endif //On Windows, `path` is transcoded to UTF-16.
}

const char* PCB_fromNativePath(const PCB_FS_char* path) {
#if PCB_PLATFORM_WINDOWS
    PCB_String buf = PCB_ZEROED;
    PCB_WStringView sv = PCB_WStringView_from_cstr(path);
    PCB_Codepoint cp;
    if(PCB_ENDIANNESS == PCB_LITTLE_ENDIAN) {
        for(; sv.length > 0; sv.data += cp.length, sv.length -= cp.length) {
            cp = PCB_WStringView_GetCodepoint(sv, 0);
            if(cp.code < 0) cp.code = 0xFFFD;
            if(!PCB__Windows_append_cp(&buf, cp.code)) return NULL;
        }
    } else {
        //On big-endian systems we have to perform this humiliation ritual
        //involving conversion to UTF-16BE (because Windows uses UTF-16LE),
        //but since we can't modify `path`, it has to be done in chunks
        //of <max length of UTF-16-encoded codepoint = 2>...
        for(; sv.length >= 2; sv.data += cp.length, sv.length -= cp.length) {
            wchar_t buf_be[2] = { sv.data[0], sv.data[1] };
            PCB__bswap_FS_char(buf_be, 2);
            PCB_WStringView buf_be_sv = {buf_be, 2};
            cp = PCB_WStringView_GetCodepoint_unchecked(buf_be_sv, 0);
            if(cp.code < 0) cp.code = 0xFFFD;
            if(!PCB__Windows_append_cp(&buf, cp.code)) return NULL;
        }
        //...and then one more time if there is a word left.
        if(sv.length == 1) {
            wchar_t buf_be = (*sv.data << 8) | (*sv.data >> 8);
            PCB_WStringView buf_be_sv = {&buf_be, 1};
            cp = PCB_WStringView_GetCodepoint_unchecked(buf_be_sv, 0);
            if(cp.code < 0) cp.code = 0xFFFD;
            if(!PCB__Windows_append_cp(&buf, cp.code)) return NULL;
        }
    }
    if(!PCB__Windows_append_cp(&buf, '\0')) return NULL;
    //Shrink if overallocated; see `PCB_toNativePath`.
    buf.data = (char*)PCB_temp_realloc(buf.data, buf.length*sizeof(*buf.data));
    PCB_assert(buf.data != NULL);
    return buf.data;
#else
    return path;
#endif //On Windows, `path` is transcoded back to UTF-8.
}

#if PCB_PLATFORM_WINDOWS
void PCB_freeNativePath(const PCB_FS_char* path) {
    PCB_temp_free(PCB_const_cast(PCB_FS_char*)(path));
}

void PCB_freePath(const char* path) {
    PCB_temp_free(PCB_const_cast(char*)(path));
}
#else
void PCB_freeNativePath(const PCB_FS_char* path) { (void)path; }
void PCB_freePath(const char* path) { (void)path; }
#endif //noop outside of Windows

bool PCB_isAbsolutePath(const PCB_FS_char* path) {
    PCB_CHECK_NULL(path, false);
#if PCB_PLATFORM_WINDOWS
    //Reference: https://chrisdenton.github.io/omnipath/Details.html.
    if(path[0] == '\0') return false; //""
    //All paths starting with '\' are absolute from the view of the NT kernel.
    //Dunno about Win32, but `PathIsRelativeW` seems to agree.
    if(path[0] == '\\') return true;
    if(!(path[0] >= 'A' && path[0] <= 'Z') && !(path[0] >= 'a' && path[0] <= 'z')) return false;
    switch(path[1]) {
      case '\0': return false; //"[a-zA-Z]"
      case ':':
        switch(path[2]) {
          case '\0': return false; //"[a-zA-Z]:"
          case '\\': return true;
          case '/':  return true; //for compatibility with WinAPI
          default:   return false;
        }
      default: return false;
    }
#elif PCB_PLATFORM_POSIX
    return *path == '/';
#else
    (void)path;
    return false; //stub
#endif //platforms
}
#endif //both the file & process subsystem work with paths

#ifdef PCB_IMPLEMENTATION_FS
#if defined(__GLIBC__) && __GLIBC__+0 >= 2 && __GLIBC_MINOR__+0 >= 12 && ( \
    (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE+0 >= 200809L) || \
    (defined(_XOPEN_SOURCE) && _XOPEN_SOURCE+0 >= 700) || \
    (__GLIBC_MINOR__+0 <= 19 && (defined(_BSD_SOURCE) || defined(_SVID_SOURCE))) \
)
#define PCB__POSIX_HAS_NS_STAT_TIMESTAMPS
#endif //see stat(3type)

#if PCB_PLATFORM_WINDOWS
static PCB_Status PCB__Windows_translate_NTSTATUS(NTSTATUS status) {
    PCB__logTrace("0x%08lX", status);
    if(status == PCB__NTSTATUS_SUCCESS) return PCB_OK();
    ULONG e = PCB__sysops.rtlNtStatusToDosError(status);
    SetLastError(e);
    if(!NT_ERROR(status)) return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
    switch(status) {
      case PCB__NTSTATUS_INVALID_HANDLE:
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
      case PCB__NTSTATUS_OBJECT_NAME_NOT_FOUND:
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
      case PCB__NTSTATUS_ACCESS_DENIED:
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
      case PCB__NTSTATUS_ACCESS_VIOLATION:
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT);
      case PCB__NTSTATUS_NO_MEMORY:
        return PCB_CERR_NOMEM;
      case PCB__NTSTATUS_BROKEN_PIPE:
        return PCB_STATUS(PCB_STATUS_DOMAIN_IO, PCB_IOERR_BROKEN_PIPE);
      case PCB__NTSTATUS_DISK_QUOTA_EXCEEDED:
        return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_QUOTA);
      case PCB__NTSTATUS_DISK_FULL:
        return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_NO_SPACE);
      case PCB__NTSTATUS_NOT_A_DIRECTORY:
        return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_NOTDIR);
      //This one is more complex.
      //NT kernel doesn't really impose a limit of open files (i.e. handles) in
      //the system and is instead limited by memory.
      //There are, however, per-process limits.
      //That being said, we may be running under Wine and the underlying
      //POSIX system may impose system-wide limits, but the NT API doesn't
      //have an error value corresponding to POSIX's ENFILE, so this info is lost.
      case PCB__NTSTATUS_TOO_MANY_OPENED_FILES:
        return PCB_STATUS(PCB_STATUS_DOMAIN_PROC, PCB_PROCERR_LIMIT_FILE);
      case PCB__NTSTATUS_NOT_IMPLEMENTED:
        return PCB_STATUS(PCB_STATUS_DOMAIN_OS, PCB_OSERR_NOSYS);
      case PCB__NTSTATUS_MEDIA_WRITE_PROTECTED:
        return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_ROFS);
      default: return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
    }
}
static PCB_Status64 PCB__Windows_translate_NTSTATUS_64(NTSTATUS status) {
    PCB_Status s = PCB__Windows_translate_NTSTATUS(status);
    return PCB_STATUS64(s.domain, s.code);
}
#elif PCB_PLATFORM_POSIX
static PCB_Status PCB__POSIX_translate_errno(int e) {
    switch(e) {
      case EBADF:  return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
      case ENOMEM: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENOMEM);
      case EACCES: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
      case EEXIST: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEEXIST);
      case EFAULT: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT);
      case EFBIG:  return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CE2BIG);
      case EDQUOT: return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_QUOTA);
      case ELOOP:  return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_INDIR_LIMIT);
      case EMFILE: return PCB_STATUS(PCB_STATUS_DOMAIN_PROC, PCB_PROCERR_LIMIT_FILE);
      case ENFILE: return PCB_STATUS(PCB_STATUS_DOMAIN_OS, PCB_OSERR_LIMIT_FILE);
      case ENOSPC: return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_NO_SPACE);
      case EISDIR: return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_ISDIR);
      case EROFS:  return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_ROFS);
      case EIO:    return PCB_STATUS(PCB_STATUS_DOMAIN_IO, PCB_IOERR_LOWLEVEL);
      case EPIPE:  return PCB_STATUS(PCB_STATUS_DOMAIN_IO, PCB_IOERR_BROKEN_PIPE);
      case ESPIPE: return PCB_STATUS(PCB_STATUS_DOMAIN_IO, PCB_IOERR_NOT_SEEKABLE);
      case ENOSYS: return PCB_STATUS(PCB_STATUS_DOMAIN_OS, PCB_OSERR_NOSYS);
      default:     return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
    }
}

static PCB_Status64 PCB__POSIX_translate_errno_64(int e) {
    PCB_Status s = PCB__POSIX_translate_errno(e);
    return PCB_STATUS64(s.domain, s.code);
}
#endif //platforms

PCB_Status PCB_FS_open_ne(
    PCB_File *file, const PCB_FS_char *path, PCB_File_Options options
) {
#if PCB_PLATFORM_WINDOWS
    PCB_File base = { NULL };
    return PCB_FS_openat_ne(file, base, path, options);
#elif PCB_PLATFORM_POSIX
    PCB_File base = { PCB__AT_FDCWD };
    return PCB_FS_openat_ne(file, base, path, options);
#else
    (void)path;
    *file = PCB_File_init();
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_openat_ne(
    PCB_File *file, PCB_File base,
    const PCB_FS_char *path, PCB_File_Options options
) {
#if PCB_PLATFORM_WINDOWS
    ACCESS_MASK desired_access = FILE_READ_ATTRIBUTES | SYNCHRONIZE;
    OBJECT_ATTRIBUTES oa = PCB_ZEROED;
    IO_STATUS_BLOCK iosb;
    UNICODE_STRING path_;
    ULONG file_attributes = 0,
          share_access = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
          crd = 0, //create disposition
          create_options = FILE_SYNCHRONOUS_IO_ALERT;
    NTSTATUS status;
#elif PCB_PLATFORM_POSIX
    int flags = 0, val, advice = POSIX_FADV_NORMAL;
    bool dir_created = false;
#endif //platforms

    PCB_CHECK_NULL(file, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    *file = PCB_File_init();
    if((options & PCB_FILE_OPTION_APPEND) != 0 && (options & PCB_FILE_OPTION_WRITE) == 0)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
#if PCB_PLATFORM_WINDOWS
    if(options & PCB_FILE_OPTION_DIRECT) options |= PCB_FILE_OPTION_PERSISTENT;
    PCB__load_ntdll_pfns();
    //TODO: normalize `path` instead of requiring the user to provide a path like this
    if(path[0] != '\\') {
        if(base.handle != NULL)
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    } else {
        if(!(path[1] == '?' && path[2] == '?' && path[3] == '\\'))
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    }
    path_.Buffer = PCB_const_cast(wchar_t*)(path);
    size_t pathlen = PCB_wcslen(path);
    if(pathlen > 32767) return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CE2BIG);
    path_.Length = path_.MaximumLength = (USHORT)(pathlen*sizeof(*path));

    if(options & PCB_FILE_OPTION_DIRECTORY) {
        file_attributes |= FILE_ATTRIBUTE_DIRECTORY;
        create_options |= FILE_DIRECTORY_FILE;
        if(options & PCB_FILE_OPTION_WRITE)
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
        if(options & PCB_FILE_OPTION_EXECUTE)
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
        if(options & PCB_FILE_OPTION_APPEND)
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
        if(options & PCB_FILE_OPTION_READ)
            desired_access |= FILE_LIST_DIRECTORY | FILE_TRAVERSE;
    } else {
        file_attributes |= FILE_ATTRIBUTE_NORMAL;
        create_options |= FILE_NON_DIRECTORY_FILE;
        if(options & PCB_FILE_OPTION_READ)
            desired_access |= STANDARD_RIGHTS_READ | FILE_READ_DATA | FILE_READ_EA;
        if(options & PCB_FILE_OPTION_WRITE)
            desired_access |= STANDARD_RIGHTS_WRITE | FILE_WRITE_DATA |
                              FILE_WRITE_ATTRIBUTES | FILE_WRITE_EA;
        if(options & PCB_FILE_OPTION_EXECUTE)
            desired_access |= STANDARD_RIGHTS_EXECUTE | FILE_EXECUTE;
        if(options & PCB_FILE_OPTION_APPEND)
            desired_access |= FILE_APPEND_DATA;
    }

    switch(options & PCB_FILE_OPTION_DISPOSITION_MASK) {
      case PCB_FILE_OPTION_OPEN:               crd = FILE_OPEN;         break;
      case PCB_FILE_OPTION_CREATE:             crd = FILE_CREATE;       break;
      case PCB_FILE_OPTION_CREATE_OPEN:        crd = FILE_OPEN_IF;      break;
      case PCB_FILE_OPTION_TRUNCATE:           crd = FILE_OVERWRITE;    break;
      case PCB_FILE_OPTION_TRUNCATE_OR_CREATE: crd = FILE_OVERWRITE_IF; break;
      default: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    }
    oa.Length = sizeof(oa);
    oa.ObjectName = &path_;
    oa.Attributes |= OBJ_CASE_INSENSITIVE;
    if(options & PCB_FILE_OPTION_INHERIT) oa.Attributes |= OBJ_INHERIT;
    if(base.handle == NULL) oa.RootDirectory = NULL;
    else if(base.handle == INVALID_HANDLE_VALUE)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    else oa.RootDirectory = base.handle;

    if(options & PCB_FILE_OPTION_PERSISTENT) create_options |= FILE_WRITE_THROUGH;
    if(options & PCB_FILE_OPTION_DIRECT)     create_options |= FILE_NO_INTERMEDIATE_BUFFERING;
    switch(options & PCB_FILE_OPTION_ACCESS_HINT_MASK) {
      case PCB_FILE_OPTION_ACCESS_HINT_DEFAULT: break;
      case PCB_FILE_OPTION_ACCESS_HINT_SEQUENTIAL:
        //Despite this being worded as if "non-sequential access is not allowed",
        //the documentation for CreateFileW's FILE_FLAG_SEQUENTIAL_SCAN states that
        //"(...) correct operation is still guaranteed".
        create_options |= FILE_SEQUENTIAL_ONLY; break;
      case PCB_FILE_OPTION_ACCESS_HINT_RANDOM:
        create_options |= FILE_RANDOM_ACCESS; break;
      default: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    }

    status = PCB__sysops.ntCreateFile(
        &file->handle,
        desired_access,
        &oa,
        &iosb,
        NULL, //Allocation size
        file_attributes,
        share_access,
        crd,
        create_options,
        NULL, //Extended attributes buffer
        0 //Size of the above
    );
    return PCB__Windows_translate_NTSTATUS(status);
#elif PCB_PLATFORM_POSIX
    if(options & PCB_FILE_OPTION_DIRECTORY) {
        flags |= O_DIRECTORY;
        if(options & PCB_FILE_OPTION_WRITE)
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
        if(options & PCB_FILE_OPTION_EXECUTE)
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
        if(options & PCB_FILE_OPTION_READ)
            flags |= O_RDONLY;
#if PCB_PLATFORM_LINUX
        else
            flags |= O_PATH;
#endif
        switch(options & PCB_FILE_OPTION_DISPOSITION_MASK) {
          case PCB_FILE_OPTION_OPEN: break;
          case PCB_FILE_OPTION_CREATE: //fallthrough
          case PCB_FILE_OPTION_CREATE_OPEN:
            if(mkdirat(base.handle, path, 0755) == 0) { dir_created = true; break; }
            switch(val = errno) {
              case EACCES: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
              case ENOENT: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
              case EEXIST:
                if((options & PCB_FILE_OPTION_DISPOSITION_MASK) == PCB_FILE_OPTION_CREATE_OPEN) break;
                return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEEXIST);
              default: return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)val);
            } break;
          case PCB_FILE_OPTION_TRUNCATE:           //fallthrough
          case PCB_FILE_OPTION_TRUNCATE_OR_CREATE: //fallthrough
          default: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
        }
    } else {
        const PCB_File_Options RDWR = PCB_FILE_OPTION_READ | PCB_FILE_OPTION_WRITE;
        if(options & PCB_FILE_OPTION_EXECUTE) {
            if(options & RDWR) return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
#if PCB_PLATFORM_LINUX
            flags |= O_PATH;
#else
            flags |= O_EXEC;
#endif
        } else if((options & RDWR) == RDWR) {
            flags |= O_RDWR;
        } else {
            if(options & PCB_FILE_OPTION_WRITE) flags |= O_WRONLY;
            if(options & PCB_FILE_OPTION_READ)  flags |= O_RDONLY;
        }
        if(options & PCB_FILE_OPTION_APPEND) flags |= O_APPEND;
        switch(options & PCB_FILE_OPTION_DISPOSITION_MASK) {
          case PCB_FILE_OPTION_OPEN:                                           break;
          case PCB_FILE_OPTION_CREATE:             flags |= O_CREAT | O_EXCL;  break;
          case PCB_FILE_OPTION_CREATE_OPEN:        flags |= O_CREAT;           break;
          case PCB_FILE_OPTION_TRUNCATE:           flags |= O_TRUNC;           break;
          case PCB_FILE_OPTION_TRUNCATE_OR_CREATE: flags |= O_CREAT | O_TRUNC; break;
          default: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
        }

        if(options & PCB_FILE_OPTION_PERSISTENT)
#if PCB_PLATFORM_DRAGONFLY
            flags |= O_FSYNC;
#else
            //NOTE: https://stackoverflow.com/questions/76519402/macos-not-posix-compliant
            flags |= O_DSYNC;
#endif
    }
    if(!(options & PCB_FILE_OPTION_INHERIT)) flags |= O_CLOEXEC;

    if(options & PCB_FILE_OPTION_DIRECT) {
//Solaris also has an equivalent of this, but it's enabled on a per-file basis
//rather than per-descriptor, so I'm not sure whether we should use it.
//We may use it if people complain.
//See https://docs.oracle.com/cd/E86824_01/html/E54766/directio-3c.html.
#if PCB_PLATFORM_LINUX || PCB_PLATFORM_FREEBSD || PCB_PLATFORM_NETBSD
#if PCB_PLATFORM_LINUX
        if(PCB__SYSTEM_INFO_vercmp(2, 4, 10) >= 0)
#elif PCB_PLATFORM_FREEBSD
        if(PCB__SYSTEM_INFO_vercmp(4, 4, 0) >= 0)
#elif PCB_PLATFORM_NETBSD
        if(PCB__SYSTEM_INFO_vercmp(4, 0, 0) >= 0)
#endif
            flags |= O_DIRECT;
        else return PCB_STATUS(PCB_STATUS_DOMAIN_OS, PCB_OSERR_NOSYS);
#elif PCB_PLATFORM_DRAGONFLY || PCB_PLATFORM_AIX
        flags |= O_DIRECT;
#endif
    }
    switch(options & PCB_FILE_OPTION_ACCESS_HINT_MASK) {
      case PCB_FILE_OPTION_ACCESS_HINT_DEFAULT: break;
      case PCB_FILE_OPTION_ACCESS_HINT_SEQUENTIAL:
        advice = POSIX_FADV_SEQUENTIAL; break;
      case PCB_FILE_OPTION_ACCESS_HINT_RANDOM:
        advice = POSIX_FADV_RANDOM; break;
      default: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    }
retry:
    val = openat(base.handle, path, flags, 0644);
    if(val >= 0) {
        file->handle = val;
        if(advice != POSIX_FADV_NORMAL) (void)posix_fadvise(val, 0, 0, advice);
        return PCB_OK();
    }
    switch(val = errno) {
      case EINTR:  goto retry;
      case EISDIR:
        if(flags & O_TMPFILE) return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)val);
        else return PCB_STATUS(PCB_STATUS_DOMAIN_FS, PCB_FSERR_ISDIR);
      case ENOENT:
        //User requested to create & open the created directory, but it was
        //somehow concurrently deleted.
        if(dir_created) return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_TOCTOU);
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
      default: return PCB__POSIX_translate_errno(val);
    }
#else
    (void)path; (void)base;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status64 PCBCALL PCB_File_read(
    PCB_File f, void* buf, size_t bufsize, const uint64_t *offset
) {
    PCB_CHECK_NULL(buf, PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_WINDOWS
    if(bufsize > ULONG_MAX) bufsize = ULONG_MAX;
    PCB__load_ntdll_pfns();
    if(!PCB_File_isValid(f)) return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
    IO_STATUS_BLOCK iosb = PCB_ZEROED;
    LARGE_INTEGER byte_offset;
    if(offset != NULL) byte_offset.QuadPart = *offset;
    NTSTATUS status = PCB__sysops.ntReadFile(
        f.handle,
        NULL/*event*/, NULL/*APC Routine*/, NULL/*APC Routine context*/,
        &iosb,
        buf,
        (ULONG)bufsize,
        offset == NULL ? NULL : &byte_offset,
        NULL/*Some random key nobody cares about*/
    );
    switch(status) {
      case PCB__NTSTATUS_SUCCESS: return PCB_OK64(iosb.Information);
      //On Windows, BROKEN_PIPE on read means there are no more writers, i.e. EOF.
      case PCB__NTSTATUS_BROKEN_PIPE: return PCB_OK64(0);
      default: return PCB__Windows_translate_NTSTATUS_64(status);
    }
#elif PCB_PLATFORM_POSIX
    ssize_t r;
    int e;
    if(!PCB_File_isValid(f)) return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
retry:
    if(offset != NULL) r = pread(f.handle, buf, bufsize, (off_t)*offset);
    else               r =  read(f.handle, buf, bufsize);
    if(r >= 0) return PCB_OK64((size_t)r);
    switch(e = errno) {
      case EINTR: goto retry;
      case EINVAL: return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
      //POSIX, in its infinite wisdom, uses EBADF for both "invalid fildes"
      //and "not open for reading".
      //PCB_CEBADH should be used instead, but it's impossible to check if
      //`f.handle` is valid without a race condition and additional syscalls.
      case EBADF:  return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
      default:     return PCB__POSIX_translate_errno_64(e);
    }
#else
    (void)buf; (void)bufsize; (void)offset;
    return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status64 PCBCALL PCB_File_write(
    PCB_File f, const void* buf, size_t bufsize, const uint64_t *offset
) {
    PCB_CHECK_NULL(buf, PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_WINDOWS
    if(bufsize > ULONG_MAX) bufsize = ULONG_MAX;
    PCB__load_ntdll_pfns();
    if(!PCB_File_isValid(f)) return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
    IO_STATUS_BLOCK iosb = PCB_ZEROED;
    LARGE_INTEGER byte_offset;
    if(offset != NULL) byte_offset.QuadPart = *offset;
    NTSTATUS status = PCB__sysops.ntWriteFile(
        f.handle,
        NULL/*event*/, NULL/*APC Routine*/, NULL/*APC Routine context*/,
        &iosb,
        PCB_const_cast(void*)(buf),
        (ULONG)bufsize,
        offset == NULL ? NULL : &byte_offset,
        NULL/*Some random key nobody cares about*/
    );
    if(status == PCB__NTSTATUS_SUCCESS) return PCB_OK64(iosb.Information);
    return PCB__Windows_translate_NTSTATUS_64(status);
#elif PCB_PLATFORM_POSIX
    ssize_t w;
    int e;
    if(!PCB_File_isValid(f)) return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
retry:
    if(offset != NULL) w = pwrite(f.handle, buf, bufsize, (off_t)*offset);
    else               w =  write(f.handle, buf, bufsize);
    if(w >= 0) return PCB_OK64((size_t)w);
    switch(e = errno) {
      case EINTR: goto retry;
      case EINVAL: return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
      //POSIX, in its infinite wisdom, uses EBADF for both "invalid fildes"
      //and "not open for writing".
      //PCB_CEBADH should be used instead, but it's impossible to check if
      //`f.handle` is valid without a race condition and additional syscalls.
      case EBADF: return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
      default:    return PCB__POSIX_translate_errno_64(e);
    }
#else
    (void)buf; (void)bufsize; (void)offset;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status64 PCB_File_seek(
    PCB_File f, int64_t offset, PCB_File_Seek_Mode mode
) {
#if PCB_PLATFORM_WINDOWS
    IO_STATUS_BLOCK iosb;
    NTSTATUS st;
    //MSVC doesn't ship with these definitions...
    struct { LARGE_INTEGER CurrentByteOffset; } info; //FILE_POSITION_INFORMATION
    const int posinfo = 14, stdinfo = 5;
    PCB__load_ntdll_pfns();
    switch(mode) {
      case PCB_FILE_SEEK_MODE_ABS: {
        info.CurrentByteOffset.QuadPart = offset;
      } break;
      case PCB_FILE_SEEK_MODE_REL: {
        st = PCB__sysops.ntQueryInformationFile(
            f.handle, &iosb, &info, sizeof(info), (FILE_INFORMATION_CLASS)posinfo
        );
        if(st != PCB__NTSTATUS_SUCCESS) return PCB__Windows_translate_NTSTATUS_64(st);
        if(offset == 0) goto end; //Avoids an unnecessary syscall.
        info.CurrentByteOffset.QuadPart += offset;
      } break;
      case PCB_FILE_SEEK_MODE_REL_END: {
        FILE_STANDARD_INFO sinfo;
        st = PCB__sysops.ntQueryInformationFile(
            f.handle, &iosb, &sinfo, sizeof(sinfo), (FILE_INFORMATION_CLASS)stdinfo
        );
        if(st != PCB__NTSTATUS_SUCCESS) return PCB__Windows_translate_NTSTATUS_64(st);
        info.CurrentByteOffset.QuadPart = sinfo.EndOfFile.QuadPart + offset;
      } break;
      default: PCB_Unreachable;
    }
    st = PCB__sysops.ntSetInformationFile(
        f.handle, &iosb, &info, sizeof(info), (FILE_INFORMATION_CLASS)posinfo
    );
    if(st != PCB__NTSTATUS_SUCCESS) return PCB__Windows_translate_NTSTATUS_64(st);
end:
    return PCB_OK64((uint64_t)info.CurrentByteOffset.QuadPart);
#elif PCB_PLATFORM_POSIX
    int whence;
    switch(mode) {
      case PCB_FILE_SEEK_MODE_ABS:     whence = SEEK_SET; break;
      case PCB_FILE_SEEK_MODE_REL:     whence = SEEK_CUR; break;
      case PCB_FILE_SEEK_MODE_REL_END: whence = SEEK_END; break;
      default: PCB_Unreachable;
    }
    off_t result = lseek(f.handle, offset, whence);
    if(result == (off_t)-1) {
        int e = errno;
        switch(e) {
          case EINVAL: return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CERANGE);
          default:     return PCB__POSIX_translate_errno_64(e);
        }
    }
    return PCB_OK64((uint64_t)(int64_t)result);
#else
    (void)f; (void)offset; (void)mode;
    return PCB_STATUS64(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_File_flush(PCB_File f, PCB_File_Flush_Mode mode) {
#if PCB_PLATFORM_WINDOWS
    PCB__SYSTEM_INFO_GET();
    PCB__load_ntdll_pfns();
    if(!PCB_File_isValid(f)) return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
    IO_STATUS_BLOCK iosb;
    if(PCB__sysops.ntFlushBuffersFileEx != NULL) {
        ULONG flags = 0;
        //Constants taken from the Windows SDK's ntifs.h header.
        //https://github.com/tpn/winsdk-10
        switch(mode) {
          case PCB_FILE_FLUSH_MODE_ALL: break;
          case PCB_FILE_FLUSH_MODE_DATA_ONLY:
            //Windows 10 Anniversary Update (RS1)
            if(PCB__SYSTEM_INFO.version.dwBuildNumber >= 14393)
                flags = 0x4;
            //Otherwise not available; we'll use the stronger variant.
            break;
          case PCB_FILE_FLUSH_MODE_ALL_NOSYNC:
            flags = 0x2; break;
          case PCB_FILE_FLUSH_MODE_DATA_ONLY_NOSYNC:
            flags = 0x1; break;
          default: PCB_Unreachable;
        }
        NTSTATUS status = PCB__sysops.ntFlushBuffersFileEx(f.handle, flags, NULL, 0, &iosb);
        if(status == PCB__NTSTATUS_ACCESS_DENIED)
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
        return PCB__Windows_translate_NTSTATUS(status);
    } else if(PCB__sysops.ntFlushBuffersFile != NULL) {
        return PCB__Windows_translate_NTSTATUS(PCB__sysops.ntFlushBuffersFile(f.handle, &iosb));
    } else {
        //NOTE: There is FlushFileBuffers, but it requires GENERIC_WRITE access,
        //which we don't use in `PCB_FS_openat_ne`, so I'm not sure if using it
        //is safe. Will do more research another time, for now it's treated
        //as unsafe.
        return PCB_STATUS(PCB_STATUS_DOMAIN_OS, PCB_OSERR_NOSYS);
    }
#elif PCB_PLATFORM_POSIX
    int ret;
    if(!PCB_File_isValid(f)) return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
retry:
    switch(mode) {
      case PCB_FILE_FLUSH_MODE_ALL: //fallthrough
      case PCB_FILE_FLUSH_MODE_ALL_NOSYNC:
        ret = fsync(f.handle);
        break;
      case PCB_FILE_FLUSH_MODE_DATA_ONLY: //fallthrough
      case PCB_FILE_FLUSH_MODE_DATA_ONLY_NOSYNC:
        ret = fdatasync(f.handle);
        break;
      default: PCB_Unreachable;
    }
    if(ret == 0) return PCB_OK();
    switch(ret = errno) {
      case EINTR: goto retry;
#if PCB_PLATFORM_LINUX
      case EROFS: //fallthrough
#endif //why?
      case EINVAL:
        return PCB_STATUS(PCB_STATUS_DOMAIN_IO, PCB_IOERR_NOT_FLUSHABLE);
      default:
        return PCB__POSIX_translate_errno(ret);
    }
#else
    (void)f; (void)mode;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_File_close(PCB_File f) {
#if PCB_PLATFORM_WINDOWS
    return CloseHandle(f.handle) ? PCB_OK() : PCB_STATUS_NATIVE_SYSTEM_API();
#elif PCB_PLATFORM_POSIX
    int e;
#if !PCB_PLATFORM_LINUX && !PCB_PLATFORM_HPUX
    /*
     * Until POSIX.1-2024, it was unspecified whether an interrupted close(2)
     * would actually close the file descriptor.
     * Some systems <1>, like Linux, close it, while some <2>, like HP-UX, don't.
     *
     * To make sure it's closed, we'd need to call close(2) until it doesn't fail with EINTR.
     * This of course would result in a race on systems <1> for which there isn't a
     * coded exception:
     * When this thread closes the fd and gets interrupted, it will retry,
     * while another thread may have interleaved so that it opens a file with
     * the same fd as the one closed by this thread, which will retry and
     * close the file opened by another thread.
     *
     * Because of this, on those other systems we return immediately after
     * erroring with EINTR, which may or may not leak the fd.
     * This way the caller can at least structure their code around this issue
     * and try to close again when they know a race isn't possible.
     * If we were to retry and a race was triggered, the application probably
     * would not be able to recover.
     *
     * The above `#if` should ideally grow in the future to avoid this problem.
     * These 2 systems are the only ones mentioned in the Linux close(2) manpage.
     * TODO: Use posix_close when available; see SUSv5.
     */
#endif //this conditional block is only for documentation purposes
#if PCB_PLATFORM_MACOS
    //This is supposedly "not recommended" and "may break in the future".
    //I don't care. The alternative is a descriptor leak or a race condition.
    if(syscall(SYS_close_nocancel, f.handle) == 0) return PCB_OK();
    return PCB__POSIX_translate_errno(e = errno);
#else
retry:
    if(close(f.handle) == 0) return PCB_OK();
    switch(e = errno) {
      case EINTR:
#if PCB_PLATFORM_LINUX
        //Linux guarantees that an interrupted close(2) will close the fd.
        return PCB_OK();
#elif PCB_PLATFORM_HPUX
       //HP-UX guarantees the opposite.
        goto retry;
#else
        //We have no idea on other systems, so it's safer to potentially leak it.
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_RESOURCE_MAY_HAVE_BEEN_LEAKED);
#endif
      //See SUSv5's description of close.
      case EINPROGRESS: return PCB_OK();
      case EBADF: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
      default: return PCB__POSIX_translate_errno(e);
    }
    if(0) goto retry; //suppress "unused label"
#endif //Mac has a separate syscall without this problem
#else
    (void)f; return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_File_close_invalidate(PCB_File *f) {
    PCB_CHECK_NULL(f, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_Status result = PCB_File_close(*f);
    if(PCB_ISOK(result)) *f = PCB_File_init();
    return result;
}

PCB_Status PCB_File_dup(PCB_File *dst, PCB_File src, PCB_File_Options options) {
    PCB_CHECK_NULL(dst, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    bool inheritable = (options & PCB_FILE_OPTION_INHERIT) != 0;
#if PCB_PLATFORM_WINDOWS
    PCB__load_ntdll_pfns();
    if(!PCB_File_isValid(src)) return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
    NTSTATUS status = PCB__sysops.ntDuplicateObject(
        PCB__NtCurrentProcess(),
        src.handle,
        PCB__NtCurrentProcess(),
        &dst->handle,
        0, //ignored
        OBJ_CASE_INSENSITIVE | (inheritable ? OBJ_INHERIT : 0),
        DUPLICATE_SAME_ACCESS
    );
    return PCB__Windows_translate_NTSTATUS(status);
#elif PCB_PLATFORM_POSIX
    if(!PCB_File_isValid(src)) return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEBADH);
    dst->handle = fcntl(src.handle, inheritable ? F_DUPFD : F_DUPFD_CLOEXEC, 0);
    if(dst->handle < 0) return PCB__POSIX_translate_errno(errno);
    return PCB_OK();
#else
    (void)src; (void)inheritable;
    *dst = PCB_File_init();
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_File_query_alignment(PCB_File f) {
#if PCB_PLATFORM_WINDOWS
    const FILE_INFORMATION_CLASS aligninfo = (FILE_INFORMATION_CLASS)17;
    ULONG align;
    IO_STATUS_BLOCK iosb;
    PCB__load_ntdll_pfns();
    NTSTATUS st = PCB__sysops.ntQueryInformationFile(f.handle, &iosb, &align, sizeof(align), aligninfo);
    if(st != PCB__NTSTATUS_SUCCESS) return PCB__Windows_translate_NTSTATUS(st);
    return PCB_OK(align);
#elif PCB_PLATFORM_POSIX
#if PCB_PLATFORM_LINUX
    if(PCB__SYSTEM_INFO_vercmp(6, 1, 0) >= 0) {
        struct statx buf;
        long ret = syscall(SYS_statx, f.handle, "", AT_EMPTY_PATH | AT_STATX_SYNC_AS_STAT, STATX_DIOALIGN, &buf);
        if(ret == 0) {
            uint32_t max_align = buf.stx_dio_mem_align > buf.stx_dio_offset_align
                ? buf.stx_dio_mem_align : buf.stx_dio_offset_align;
            return PCB_OK(max_align);
        }
        //musl does not set errno, while glibc does.
        //NOTE: EPERM == 1. Thankfully, statx doesn't return it.
        return PCB__POSIX_translate_errno(ret == -1 ? errno : -(int)ret);
    }
    //open(2) recommends using ioctl(2) to query alignment, but that requires
    //somehow getting an fd to the block device housing `f`, as using a regular
    //file's descriptor doesn't work, which is non-trivial.
#endif //Linux-specific
    struct stat st;
    if(fstat(f.handle, &st) < 0) return PCB__POSIX_translate_errno(errno);
    return PCB_OK((uint32_t)st.st_blksize);
#else
    (void)f;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

bool PCB_mkdir(const char* path) {
#if PCB_PLATFORM_POSIX
    if(mkdir(path, 0775) == -1) {
        PCB_Status status = {PCB_STATUS_DOMAIN_POSIX, (unsigned int)errno};
        switch(status.code) {
          case EEXIST: //not an error if already exists
            return true;
          default:
            PCB_Status_log(status, "Failed to create directory \"%s\"", path);
            return false;
        }
    }
    return true;
#elif PCB_PLATFORM_WINDOWS
    errno = 0;
    if(!CreateDirectoryA(path, NULL)) {
        PCB_Status status = {PCB_STATUS_DOMAIN_WINAPI, GetLastError()};
        if(status.code == ERROR_ALREADY_EXISTS) return true;
        PCB_Status_log(status, "Failed to create directory \"%s\"", path);
        return false;
    }
    return true;
#endif //platform
}

PCB_Status PCB_File_Info_get(
    PCB_File_Info* info, const char* path, bool follow_symlinks
) {
#if PCB_PLATFORM_WINDOWS
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    const PCB_FS_char* npath = PCB_toNativePath(path);
    if(npath == NULL) return PCB_CERR_NOMEM;
    PCB_Status result = PCB_File_Info_get_ne(info, npath, follow_symlinks);
    PCB_freeNativePath(npath);
    return result;
#else
    return PCB_File_Info_get_ne(info, path, follow_symlinks);
#endif
}

#if PCB_PLATFORM_POSIX
static PCB_FileType PCB__FileType_from_stat(const struct stat *s) {
    if(S_ISREG(s->st_mode)) return PCB_FILETYPE_REG;
    if(S_ISDIR(s->st_mode)) return PCB_FILETYPE_DIR;
    if(S_ISCHR(s->st_mode)) return PCB_FILETYPE_CHAR;
    if(S_ISBLK(s->st_mode)) return PCB_FILETYPE_BLK;
    if(S_ISLNK(s->st_mode)) return PCB_FILETYPE_SYMLINK;
    if(S_ISFIFO(s->st_mode) || S_ISSOCK(s->st_mode)) return PCB_FILETYPE_STREAM;
    return PCB_FILETYPE_UNKNOWN;
}

static void PCB__File_Info_from_stat_notype(PCB_File_Info *info, const struct stat *s) {
    uint64_t atime, mtime, ctime;
    info->ino = s->st_ino;
    info->dev = s->st_dev;
    info->hardlinks = s->st_nlink;
    info->uid = s->st_uid;
    info->gid = s->st_gid;
    info->rdev = s->st_rdev;
    info->size = (uint64_t)(int64_t)s->st_size;
    info->blksize = s->st_blksize;
    info->blocks = s->st_blocks;
#ifdef PCB__POSIX_HAS_NS_STAT_TIMESTAMPS
    atime = (uint64_t)s->st_atim.tv_sec * 1000000000UL + (uint64_t)s->st_atim.tv_nsec;
    mtime = (uint64_t)s->st_mtim.tv_sec * 1000000000UL + (uint64_t)s->st_mtim.tv_nsec;
    ctime = (uint64_t)s->st_ctim.tv_sec * 1000000000UL + (uint64_t)s->st_ctim.tv_nsec;
#else
    atime = (uint64_t)s->st_atime       * 1000000000UL;
    mtime = (uint64_t)s->st_mtime       * 1000000000UL;
    ctime = (uint64_t)s->st_ctime       * 1000000000UL;
#endif //PCB__POSIX_HAS_NS_STAT_TIMESTAMPS
    info->timestamps.access        = atime;
    info->timestamps.modification  = mtime;
    info->timestamps.status_change = ctime;
}
#elif PCB_PLATFORM_WINDOWS
static PCB_FileType PCB__FileType_from_handle(HANDLE f) {
    switch(GetFileType(f)) {
      case FILE_TYPE_DISK: return PCB_FILETYPE_REG;
      case FILE_TYPE_CHAR: return PCB_FILETYPE_CHAR;
      case FILE_TYPE_PIPE: return PCB_FILETYPE_STREAM;
      case FILE_TYPE_UNKNOWN:
        if(GetLastError() == NO_ERROR) return PCB_FILETYPE_UNKNOWN;
        else return PCB_FILETYPE_ERROR;
      default: return PCB_FILETYPE_UNKNOWN;
    }
}

static void PCB__File_Info_timestamps_from_FILETIMEs(
    PCB_File_Info *info,
    const FILETIME *at, const FILETIME *mt,
    const FILETIME *ct
) {
    uint64_t atime = (uint64_t)(at->dwHighDateTime) << 32 | at->dwLowDateTime;
    uint64_t mtime = (uint64_t)(mt->dwHighDateTime) << 32 | mt->dwLowDateTime;
    uint64_t ctime = (uint64_t)(ct->dwHighDateTime) << 32 | ct->dwLowDateTime;
    info->timestamps.access       = atime;
    info->timestamps.modification = mtime;
    info->timestamps.creation     = ctime;
}

static void PCB__File_Info_from_hinfo(
    PCB_File_Info *info, const BY_HANDLE_FILE_INFORMATION *hinfo
) {
    const FILETIME *fatime = &hinfo->ftLastAccessTime,
                   *fmtime = &hinfo->ftLastWriteTime,
                   *fctime = &hinfo->ftCreationTime;
    PCB__File_Info_timestamps_from_FILETIMEs(info, fatime, fmtime, fctime);
    info->size = (uint64_t)hinfo->nFileSizeHigh << 32 | hinfo->nFileSizeLow;
    info->links = hinfo->nNumberOfLinks;
    info->attributes = hinfo->dwFileAttributes;
    if(info->attributes & FILE_ATTRIBUTE_DIRECTORY)
        info->type = PCB_FILETYPE_DIR;
}

static bool PCB__File_Info_standard(PCB_File_Info *info, HANDLE f) {
    FILE_STANDARD_INFO sinfo;
    if(!GetFileInformationByHandleEx(f, FileStandardInfo, &sinfo, sizeof(sinfo)))
        return false;
    info->links = sinfo.NumberOfLinks;
    info->size = sinfo.EndOfFile.QuadPart;
    return true;
}
#endif //platform-specific helpers

PCB_Status PCB_File_Info_get_ne(
    PCB_File_Info* info, const PCB_FS_char* path, bool follow_symlinks
) {
    PCB_CHECK_NULL(info, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_WINDOWS || PCB_PLATFORM_POSIX
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_Status result = PCB_OK();
#if PCB_PLATFORM_POSIX
    struct stat s;
    int e, combined_type;
    if(lstat(path, &s) < 0) {
        info->type = PCB_FILETYPE_ERROR;
        switch(e = errno) {
          case ENOENT:
            info->type = PCB_FILETYPE_NONE;
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
          case EACCES:
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
          default:
            return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
        }
    }
    info->type = PCB__FileType_from_stat(&s);
    PCB__File_Info_from_stat_notype(info, &s);
    if(!(follow_symlinks && info->type == PCB_FILETYPE_SYMLINK)) return PCB_OK();
    if(stat(path, &s) < 0) {
        switch(e = errno) {
          case ENOENT:
            info->type = PCB_FILETYPE_NONE_SYM;
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
          case EACCES:
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
          default:
            return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
        }
    }
    combined_type = info->type | PCB__FileType_from_stat(&s);
    info->type = (PCB_FileType)combined_type;
    PCB__File_Info_from_stat_notype(info, &s);
#else
    HANDLE f = CreateFileW(
        path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL
    );
    DWORD e;
    BY_HANDLE_FILE_INFORMATION hinfo;
    (void)follow_symlinks;
    if(f == INVALID_HANDLE_VALUE) {
        info->type = PCB_FILETYPE_ERROR;
        switch(e = GetLastError()) {
          case ERROR_ACCESS_DENIED:
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
          case ERROR_FILE_NOT_FOUND:
            info->type = PCB_FILETYPE_NONE;
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
          default:
            return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
        }
    }
    if(!GetFileInformationByHandle(f, &hinfo)) {
        info->type = PCB_FILETYPE_ERROR;
        PCB__return_defer(PCB_STATUS_NATIVE_SYSTEM_API());
    }
    PCB__File_Info_from_hinfo(info, &hinfo);
    //TODO: Windows has something called "reparse points"
    //that are used for symlinks and "junctions". Implement logic for them.
    if(info->type != PCB_FILETYPE_DIR) do {
        info->type = PCB__FileType_from_handle(f);
        if(info->type != PCB_FILETYPE_ERROR) break;
        PCB__return_defer(PCB_STATUS_NATIVE_SYSTEM_API());
    } while(0);
defer:
    CloseHandle(f);
#endif
    return result;
#else
    (void)path; (void)follow_symlinks;
    info->type = PCB_FILETYPE_ERROR;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_mkdir(const char* path) {
#if PCB_PLATFORM_POSIX || PCB_PLATFORM_WINDOWS
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    const PCB_FS_char* npath = PCB_toNativePath(path);
    if(npath == NULL) return PCB_CERR_NOMEM;
    PCB_Status result = PCB_FS_mkdir_ne(npath);
    PCB_freeNativePath(npath);
    return result;
#else
    (void)path; return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_mkdir_ne(const PCB_FS_char* path) {
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_POSIX
    if(mkdir(path, 0775) < 0) return PCB_STATUS_NATIVE_SYSTEM_API();
    return PCB_OK(0);
#elif PCB_PLATFORM_WINDOWS
    if(!CreateDirectoryW(path, NULL))
        return PCB_STATUS_NATIVE_SYSTEM_API();
    return PCB_OK(0);
#else
    (void)path; return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_mkdir_if_not_exists(const char* path) {
#if PCB_PLATFORM_POSIX || PCB_PLATFORM_WINDOWS
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    const PCB_FS_char* npath = PCB_toNativePath(path);
    if(npath == NULL) return PCB_CERR_NOMEM;
    PCB_Status result = PCB_FS_mkdir_if_not_exists_ne(npath);
    PCB_freeNativePath(npath);
    return result;
#else
    (void)path; return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB)
#endif //platforms
}

PCB_Status PCB_FS_mkdir_if_not_exists_ne(const PCB_FS_char* path) {
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_Status result = PCB_FS_mkdir_ne(path);
PCB__Pragma_Suppress_enumeration_value_not_handled_in_switch()
    switch(result.domain) {
#if PCB_PLATFORM_POSIX || PCB_PLATFORM_WINDOWS
      case PCB_STATUS_DOMAIN_SUCCESS: return result;
      case PCB_STATUS_DOMAIN_COMMON: return result;
#if PCB_PLATFORM_POSIX
      case PCB_STATUS_DOMAIN_POSIX:
        if(result.code == EEXIST) return PCB_OK(0);
        return result;
#elif PCB_PLATFORM_WINDOWS
      case PCB_STATUS_DOMAIN_WINAPI:
        if(result.code == ERROR_ALREADY_EXISTS) return PCB_OK(0);
        return result;
#endif //POSIX || Windows
      default: PCB_Unreachable;
#else
      default: return result;
#endif
    }
PCB__Pragma_No_Suppress_enumeration_value_not_handled_in_switch()
}

PCB_Status PCB_FS_rm(const char* path) {
#if PCB_PLATFORM_POSIX || PCB_PLATFORM_WINDOWS
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    const PCB_FS_char* npath = PCB_toNativePath(path);
    if(npath == NULL) return PCB_CERR_NOMEM;
    PCB_Status result = PCB_FS_rm_ne(npath);
    PCB_freeNativePath(npath);
    return result;
#else
    (void)path; return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB)
#endif //platforms
}

PCB_Status PCB_FS_rm_ne(const PCB_FS_char* path) {
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_POSIX
    if(unlink(path) < 0) return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (uint32_t)errno);
    return PCB_OK(0);
#elif PCB_PLATFORM_WINDOWS
    if(!DeleteFileW(path))
        return PCB_STATUS_NATIVE_SYSTEM_API();
    return PCB_OK(0);
#else
    (void)path; return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_getcwd(PCB_StringSlice buf) {
#if PCB_PLATFORM_WINDOWS
    (void)buf;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#else
    return PCB_FS_getcwd_ne(buf);
#endif //Windows?
}

PCB_Status PCB_FS_getcwd_ne(PCB_FS_StringSlice buf) {
    PCB_CHECK(buf.data == NULL, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_WINDOWS
    DWORD reqlen = GetCurrentDirectoryW((DWORD)buf.length, buf.data);
    if(reqlen == 0)
        return PCB_STATUS_NATIVE_SYSTEM_API();
    if(reqlen <= buf.length) return PCB_OK((uint32_t)reqlen);
    return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_BUFFER_TOO_SMALL);
#elif PCB_PLATFORM_POSIX
    if(getcwd(buf.data, buf.length) == NULL) {
        int e = errno;
        switch(e) {
          case ERANGE:
            return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_BUFFER_TOO_SMALL);
          default: return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
        }
    }
    return PCB_OK((uint32_t)PCB_strlen(buf.data));
#else
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_getcwd_tmp_ne(PCB_FS_String *buf) {
#if PCB_PLATFORM_WINDOWS || PCB_PLATFORM_POSIX
    PCB_Status result;
    PCB_CHECK_NULL(buf, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    buf->length = 0;
#if PCB_PLATFORM_WINDOWS
    buf->capacity = MAX_PATH;
#else
    buf->capacity = PATH_MAX;
#endif
    buf->data = (PCB_FS_char*)PCB_temp_alloc(buf->capacity*sizeof(*buf->data));
    if(buf->data == NULL) { buf->capacity = 0; return PCB_CERR_NOMEM; }
    while(true) {
        PCB_FS_StringSlice sbuf = {buf->data, buf->capacity};
        result = PCB_FS_getcwd_ne(sbuf);
        if(PCB_ISOK(result)) {
            buf->length = result.code;
            return result;
        } else if(result.domain == PCB_STATUS_DOMAIN_PCB) { //buffer too small
            size_t new_cap = buf->capacity*2;
            PCB_FS_char *new_buf = (PCB_FS_char*)PCB_temp_realloc(
                buf->data, sizeof(*buf->data)*new_cap
            );
            if(new_buf == NULL) PCB__return_defer(PCB_CERR_NOMEM);
            buf->data = new_buf;
            buf->capacity = new_cap;
        } else {
            goto defer;
        }
    }
defer:
    PCB_temp_free(buf->data);
    buf->data = NULL;
    buf->length = buf->capacity = 0;
    return result;
#else
    (void)buf;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_Exists(const char *path) {
    PCB_File_Info info;
    PCB_Status result = PCB_File_Info_get(&info, path, true);
    if(result.domain == PCB_STATUS_DOMAIN_COMMON && result.code == PCB_CENORES)
        return PCB_OK(false);
    else if(!PCB_ISOK(result)) return result;
    return PCB_OK(info.type != PCB_FILETYPE_NONE);
}

PCB_Status PCB_FS_Exists_PATH(const char *target, PCB_StringView *PATH) {
#if PCB_PLATFORM_WINDOWS || PCB_PLATFORM_POSIX
    PCB_CHECK_NULL(target, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_NULL(PATH  , PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));

    PCB_Status result = PCB_OK(0);
    PCB_String path = PCB_ZEROED;
    const size_t tL = PCB_strlen(target);
    while(!PCB_String_isEmpty(PATH)) {
        const char sep[2] = { PCB_FS_PATH_DELIM, '\0' };
        //PATH component
        PCB_StringView comp = PCB_StringView_findCharFrom_cstr(*PATH, sep);
        bool last = false;
        if(PCB_String_isEmpty(&comp)) {
            comp = *PATH; last = true;
        } else {
            comp.length = (size_t)(comp.data - PATH->data);
            comp.data = PATH->data;
        }
        const size_t len = comp.length + tL + 1 /*'\0'*/ + 1 /*'/'*/;
        if(comp.length == 0) goto next; //`comp` is malformed, skip
        if(len > path.capacity) {
            PCB_temp_free(path.data);
            path.data = (char*)PCB_temp_alloc(len*sizeof(*path.data));
            if(path.data == NULL) PCB__return_defer(PCB_CERR_NOMEM);
            path.capacity = len;
        }
        PCB_assume(path.data != NULL);
        PCB_memcpy(path.data, comp.data, sizeof(*comp.data) * comp.length);
        if(
            comp.data[comp.length - 1] == PCB_FS_PATH_DELIM
#if PCB_PLATFORM_WINDOWS
            || comp.data[comp.length - 1] == '/'
#endif
        ) {
            PCB_memcpy(path.data + comp.length, target, sizeof(*target) * (tL + 1) /*'\0'*/);
        } else {
            path.data[comp.length] = PCB_FS_DIR_DELIM;
            PCB_memcpy(path.data + comp.length + 1, target, sizeof(*target) * (tL + 1));
        }
        result = PCB_FS_Exists(path.data);
        if(!PCB_ISOK(result)) goto defer;
        if(result.code) {
            PCB_temp_free(path.data);
            return PCB_OK((uint32_t)comp.length);
        }
    next:;
        const size_t shiftAmount = comp.length + (last ? 0 : 1);
        PATH->data   += shiftAmount;
        PATH->length -= shiftAmount;
    }
defer:
    PCB_temp_free(path.data);
    return result;
#else
    (void)target; (void)PATH;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_FileType PCB_FS_GetType(const char* path) {
    PCB_File_Info info;
    PCB_File_Info_get(&info, path, true);
    return info.type;
}

PCB_FileType PCB_FS_GetType_ne(const PCB_FS_char* path) {
    PCB_File_Info info;
    PCB_File_Info_get_ne(&info, path, true);
    return info.type;
}

uint64_t PCB_FS_GetModificationTime(const char* path) {
    PCB_File_Info info;
    PCB_File_Info_get(&info, path, true);
    if(info.type == PCB_FILETYPE_ERROR) return 0;
    else if((info.type & PCB_FILETYPE_SYMLINK_IGN) == PCB_FILETYPE_NONE) return 1;
    return info.timestamps.modification;
}

uint64_t PCB_FS_GetModificationTime_ne(const PCB_FS_char* path) {
    PCB_File_Info info;
    PCB_File_Info_get_ne(&info, path, true);
    if(info.type == PCB_FILETYPE_ERROR) return 0;
    else if((info.type & PCB_FILETYPE_SYMLINK_IGN) == PCB_FILETYPE_NONE) return 1;
    return info.timestamps.modification;
}

PCB_Status PCB_FS_ReadEntireFile(const char *path, PCB_String *buf) {
    PCB_Status result;
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_NULL(buf,  PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    FILE *f; int64_t s;
    int e;
    f = fopen(path, "rb");
    if(f == NULL) return PCB_STATUS(PCB_STATUS_DOMAIN_C, (unsigned int)errno);
    if(fseek(f, 0, SEEK_END) == -1)
        PCB__return_defer(PCB_STATUS(PCB_STATUS_DOMAIN_C, (unsigned int)errno));
#if PCB_PLATFORM_WINDOWS
    s = _ftelli64(f);
#else
    s = ftell(f);
#endif
    if(s == -1)
        PCB__return_defer(PCB_STATUS(PCB_STATUS_DOMAIN_C, (unsigned int)errno));
    if(fseek(f, 0, SEEK_SET) == -1)
        PCB__return_defer(PCB_STATUS(PCB_STATUS_DOMAIN_C, (unsigned int)errno));
    if(!PCB_String_reserve(buf, (size_t)s)) PCB__return_defer(PCB_CERR_NOMEM);
    fread(buf->data + buf->length, 1, (size_t)s, f);
    e = ferror(f);
    if(e != 0)
        PCB__return_defer(PCB_STATUS(PCB_STATUS_DOMAIN_C, (unsigned int)e));
    buf->data[buf->length += (size_t)s] = '\0';
    result = PCB_OK();
defer:
    if(f != NULL) fclose(f);
    return result;
}

PCB_Status PCB_FS_WriteEntireFile(const char *path, const PCB_RBuffer buf) {
    PCB_Status result = PCB_OK();
    PCB_CHECK_NULL(path, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    FILE *f = fopen(path, "wb");
    if(f == NULL) {
        int e = errno;
        if(e == ENOMEM) return PCB_CERR_NOMEM;
        return PCB_STATUS(PCB_STATUS_DOMAIN_C, (unsigned int)e);
    }
    if(!PCB_Vec_isEmpty(&buf)) do {
        if(fwrite(buf.data, buf.length, 1, f) == 1) break;
        if(ferror(f))
            PCB__return_defer(PCB_STATUS(PCB_STATUS_DOMAIN_C, (unsigned int)errno));
        //Unreachable?
    } while(0);
defer:
    fclose(f);
    return result;
}

//skip until not separator
static PCB_StringView PCB__FS_SUNS(PCB_StringView path) {
    for(; path.length > 0; --path.length) { //skip duplicated separators
        if(path.data[path.length-1] == PCB_FS_DIR_DELIM) continue;
#if PCB_PLATFORM_WINDOWS
        if(path.data[path.length-1] == '/') continue;
#endif
        break;
    }
    return path;
}

PCB_StringView PCB_FS_Basename(PCB_StringView path) {
    if(PCB_String_isEmpty(&path)) return PCB_StringView_from_cstr(".");
    const char sep[2] = { PCB_FS_DIR_DELIM, '\0' };
#if PCB_PLATFORM_WINDOWS
    const char sep_alt[2] = "/";
#endif
    PCB_StringView dirsep = PCB_StringView_rsubcstr(path, sep);
#if PCB_PLATFORM_WINDOWS
    //CMD allows for paths with '/'. Dunno if it internally replaces them with '\'.
    //We'll assume Windows is chill with '/' as a directory separator.
    PCB_StringView dirsep_alt = PCB_StringView_rsubcstr(path, sep_alt);
    if(PCB_String_isEmpty(&dirsep)) dirsep = dirsep_alt;
    else if(!PCB_String_isEmpty(&dirsep_alt) && dirsep_alt.data > dirsep.data)
        dirsep = dirsep_alt; //use rightmost separator
#endif
    if(PCB_String_isEmpty(&dirsep)) return path;
    PCB_StringView base = { dirsep.data + 1, dirsep.length - 1 };
    if(base.length > 0) return base;
    path = PCB__FS_SUNS(path);
    //`path` was just separators
    //return the leftmost one, it shouldn't matter which one is actually returned
    if(path.length == 0) { path.length = 1; return path; }
    //Find *previous* separator, i.e. apply identical logic a 2nd time and not more.
    //A loop here would imply that we could potentially do so more than twice, but
    //we don't. DO NOT factor it out into a loop.
    dirsep = PCB_StringView_rsubcstr(path, sep);
#if PCB_PLATFORM_WINDOWS
    dirsep_alt = PCB_StringView_rsubcstr(path, sep_alt);
    if(PCB_String_isEmpty(&dirsep)) dirsep = dirsep_alt;
    else if(!PCB_String_isEmpty(&dirsep_alt) && dirsep_alt.data > dirsep.data)
        dirsep = dirsep_alt;
#endif
    if(PCB_String_isEmpty(&dirsep)) return path;
    return PCB_CLITERAL(PCB_StringView){ dirsep.data + 1, dirsep.length - 1 };
}

PCB_StringView PCB_FS_Dirname(PCB_StringView path) {
    if(PCB_String_isEmpty(&path)) return PCB_StringView_from_cstr(".");
    char sep[2]=  { PCB_FS_DIR_DELIM, '\0' };
#if PCB_PLATFORM_WINDOWS
    char sep_alt[2] = "/";
#endif
    PCB_StringView dirsep = PCB_StringView_rsubcstr(path, sep);
#if PCB_PLATFORM_WINDOWS
    PCB_StringView dirsep_alt = PCB_StringView_rsubcstr(path, sep_alt);
    if(PCB_String_isEmpty(&dirsep)) dirsep = dirsep_alt;
    //use rightmost separator
    else if(!PCB_String_isEmpty(&dirsep_alt) && dirsep_alt.data > dirsep.data)
        dirsep = dirsep_alt;
#endif
    if(PCB_String_isEmpty(&dirsep)) return PCB_StringView_from_cstr(".");
    path.length = (size_t)(dirsep.data - path.data);
    path = PCB__FS_SUNS(path);
    if(path.length == 0) path.length = 1; //`path` was just separators
    return path;
}

PCB_StringView PCB_FS_Extension(PCB_StringView path) {
    path = PCB_FS_Basename(path);
    PCB_assert(!PCB_String_isEmpty(&path));
    return PCB_FS_Extension_base(path);
}

PCB_StringView PCB_FS_Extension_base(PCB_StringView path) {
    PCB_StringView last_dot = PCB_StringView_rsubcstr(path, ".");
    if(PCB_String_isEmpty(&last_dot)) return last_dot;
    PCB_StringView ext = { last_dot.data + 1, last_dot.length - 1};
    //It's better to crash than have OOB reads, as seen in Mongobleed.
    if(ext.length == 0) ext.data = NULL;
    return ext;
}

struct PCB_FS_Iterator_Internal {
#if PCB_PLATFORM_WINDOWS
    //This structure is not stored on the stack to allow restarting of traversal
    //in case of OOM.
    WIN32_FIND_DATAW findData;
#else
    char dummy; //so the structure isn't empty
#endif
    //TODO: File ID set to avoid repetitions & infinite recursion
};

#if PCB_PLATFORM_WINDOWS || PCB_PLATFORM_POSIX
#if PCB_PLATFORM_WINDOWS
//FindFirstFile returns file data.
//This differs significantly from the POSIX API in that there's no open->read->close lifecycle.
//Instead there is (open+read)->read->close, which is honestly stupid design.
//To work around it, after the FindFirstFile call, a flag is set that prevents
//a call to FindNextFile if the loaded entry isn't skipped.
#define PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY ((uint32_t)1 << 31)
#endif
//There was OOM.
//If `next` is called again, retry a failed operation.
//This depends on what exactly failed.
#define PCB__FS_ITERATOR_FLAG_OOM ((uint32_t)1 << 30)

//NOTE: There are filesystems with larger limits, or even no limits.
//See https://en.wikipedia.org/wiki/Comparison_of_file_systems#Limits.
//This limit doesn't apply outside of stream mode as entries are
//allocated on the fly.
static const size_t PCB__FS_IT_MAX_SUPPORTED_COMPONENT_BYTES = 1024;

#if PCB_PLATFORM_WINDOWS
static PCB_Status PCB__File_Type_from_handle(PCB_File_Info *info, const wchar_t* filepath) {
    PCB_Status result = PCB_OK();
    HANDLE f = CreateFileW(
        filepath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL
    );
    if(f == INVALID_HANDLE_VALUE) {
        DWORD e = GetLastError();
        switch(e) {
          case ERROR_ACCESS_DENIED:
            info->type = PCB_FILETYPE_ERROR;
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
          case ERROR_FILE_NOT_FOUND:
            info->type = PCB_FILETYPE_NONE;
            return PCB_OK();
          default:
            return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
        }
    }
    info->type = PCB__FileType_from_handle(f);
    if(info->type == PCB_FILETYPE_ERROR)
        result = PCB_STATUS_NATIVE_SYSTEM_API();
    PCB__File_Info_standard(info, f);
    CloseHandle(f);
    return result;
}

static PCB_Status PCB__File_Info_from_dirent(
    PCB_File_Info *info, const WIN32_FIND_DATAW *data, const wchar_t* filepath
) {
    const FILETIME *fatime = &data->ftLastAccessTime,
                   *fmtime = &data->ftLastWriteTime,
                   *fctime = &data->ftCreationTime;
    PCB__File_Info_timestamps_from_FILETIMEs(info, fatime, fmtime, fctime);

    info->size = (uint64_t)(data->nFileSizeHigh) << 32 | data->nFileSizeLow;
    info->attributes = data->dwFileAttributes;
    if(data->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
        info->type = PCB_FILETYPE_DIR;
        return PCB_OK();
    }
    //This is probably incorrect, but Windows has weird semantics, so I dunno.
    else if(data->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
        info->type = PCB_FILETYPE_SYMLINK;
        return PCB_OK();
    }
    return PCB__File_Type_from_handle(info, filepath);
}
#elif PCB_PLATFORM_POSIX
static PCB_Status PCB__File_Info_from_dirent(
    PCB_File_Info *info, int dirfd, struct dirent *dirent,
    PCB_FS_Iterator_Flags flags
) {
    int e;
    info->ino = dirent->d_ino;
    switch(dirent->d_type) {
      case DT_BLK:     info->type = PCB_FILETYPE_BLK;     break;
      case DT_CHR:     info->type = PCB_FILETYPE_CHAR;    break;
      case DT_DIR:     info->type = PCB_FILETYPE_DIR;     break;
      case DT_LNK:     info->type = PCB_FILETYPE_SYMLINK; break;
      case DT_REG:     info->type = PCB_FILETYPE_REG;     break;
      case DT_FIFO:    info->type = PCB_FILETYPE_STREAM;  break;
      case DT_SOCK:    info->type = PCB_FILETYPE_STREAM;  break;
      case DT_UNKNOWN: info->type = PCB_FILETYPE_UNKNOWN; break;
      default:         info->type = PCB_FILETYPE_UNKNOWN; break;
    }
    if(!(flags & PCB_FS_ITERATOR_FLAG_FULL_FILE_INFO)) return PCB_OK();
    struct stat s;
    bool follow = (flags & PCB_FS_ITERATOR_FLAG_FOLLOW_SYMLINKS) != 0;
    int stat_flags = (follow ? 0 : AT_SYMLINK_NOFOLLOW);
    if(fstatat(dirfd, dirent->d_name, &s, stat_flags) < 0) {
        e = errno;
        if(e == ENOENT) {
            info->ino = 0; //https://stackoverflow.com/questions/2099121/why-do-inode-numbers-start-from-1-and-not-0
            if(info->type == PCB_FILETYPE_SYMLINK && follow) {
                info->type = PCB_FILETYPE_NONE_SYM;
                //We can't tell if the symlink is dangling or was itself deleted.
                return PCB_OK();
            } else {
                info->type = PCB_FILETYPE_NONE;
                return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_TOCTOU);
            }
        } else {
            info->type = PCB_FILETYPE_ERROR;
            return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
        }
    }
    PCB_FileType stat_type = PCB__FileType_from_stat(&s);
    PCB__File_Info_from_stat_notype(info, &s);
    //If symlinks are followed, we can't tell if it was actually followed or
    //was concurrently changed without doing another fstatat(2).
    if(info->type == PCB_FILETYPE_SYMLINK && follow) {
        int combined = info->type | stat_type;
        info->type = (PCB_FileType)combined;
    } else {
        bool file_type_mismatch = stat_type != info->type;
        info->type = stat_type;
        if(file_type_mismatch)
            return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_TOCTOU);
    }
    return PCB_OK();
}
#endif //platforms

static PCB_Status PCB__FS_Iterator_store_name(
    PCB_FS_Iterator *it, PCB_FS_Iterator_Entry *ent, const PCB_FS_char *name
) {
    const size_t L = PCB_FS_strlen(name);
    PCB_FS_StringView sv = PCB_FS_StringView_from_parts(name, L);
    if(!(it->flags & PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH)) {
        if(!PCB_FS_String_append_sv(&it->current_filepath, sv)) return PCB_CERR_NOMEM;
    }
    if(L >= PCB__FS_IT_MAX_SUPPORTED_COMPONENT_BYTES)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CE2BIG);
    ent->namelength = (uint32_t)L;
    PCB_memcpy(ent->name, name, (L+1)*sizeof(*ent->name));
    return PCB_OK();
}

#if PCB_PLATFORM_POSIX
static PCB_Status PCB__FS_Iterator_POSIX_opendir_1st(
    PCB_FS_Iterator_Frame *frame, const char* filepath, const int open_flags
) {
    int e;
retry:
    frame->handle.fd = openat(AT_FDCWD, filepath, open_flags);
    if(frame->handle.fd >= 0) return PCB_OK();
    e = errno;
    switch(e) {
      case EINTR:   goto retry;
      case EACCES:  return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
      case ENOENT:  return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
      case ENOTDIR: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
      default:      return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
    }
}

static PCB_Status PCB__FS_Iterator_POSIX_opendir(
    PCB_FS_Iterator_Frame *frame, PCB_FS_Iterator_Entry *pent, /*previous entry*/
    const int open_flags
) {
    int e;
retry:
    frame->handle.fd = openat((frame-1)->handle.fd, pent->name, open_flags);
    if(frame->handle.fd >= 0) return PCB_OK();
    e = errno;
    switch(e) {
      case EINTR: goto retry;
      case ELOOP:
        if(open_flags & O_NOFOLLOW) {
            pent->info.type = PCB_FILETYPE_SYMLINK;
            //Previously read entry was a directory, but it was changed to
            //a symlink in the meantime.
            return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_TOCTOU);
        }
        else return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
      case ENOTDIR:
        pent->info.type = PCB_FILETYPE_UNKNOWN;
        //Previously read entry was a directory, but it was changed to
        //a different type in the meantime.
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_TOCTOU);
      case ENOENT:
        pent->info.type = PCB_FILETYPE_NONE;
        //Previously read entry was a directory, but it was deleted.
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_TOCTOU);
      case EACCES:
        pent->info.type = PCB_FILETYPE_ERROR;
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
      default:
        return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
    }
}
#elif PCB_PLATFORM_WINDOWS
static PCB_Status PCB__FS_Iterator_Win32_opendir(
    PCB_FS_Iterator *it, PCB_FS_Iterator_Frame *frame, WIN32_FIND_DATAW *data
) {
    PCB_FS_String *str = &it->current_filepath;
    if(!PCB_FS_String_setSuffix_char(str, '*')) return PCB_CERR_NOMEM;

    frame->handle = FindFirstFileW(str->data, data);
    PCB_FS_String_pop(str);
    if(frame->handle != INVALID_HANDLE_VALUE) return PCB_OK();

    DWORD e = GetLastError();
    switch(e) {
      case ERROR_ACCESS_DENIED:
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEACCES);
      case ERROR_FILE_NOT_FOUND: //fallthrough
      case ERROR_PATH_NOT_FOUND:
        if(it->stack.length != 1) {
            it->ent->info.type = PCB_FILETYPE_NONE;
            return PCB_STATUS(PCB_STATUS_DOMAIN_PCB, PCB_RESULT_TOCTOU);
        }
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
      default:
        return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
    }
}
#endif //platform-specific helper functions

static PCB_FS_Iterator_Entry_List* PCB_FS_Iterator_Entry_List_new(
    PCB_Arena* arena, const PCB_FS_char *filename
) {
    PCB_FS_Iterator_Entry_List *lent;
    size_t L = PCB_FS_strlen(filename);
    size_t lent_size = sizeof(PCB_FS_Iterator_Entry_List*) +
                       offsetof(PCB_FS_Iterator_Entry, name) +
                       (L+1)*sizeof(*filename);
    lent = (PCB_FS_Iterator_Entry_List*)PCB_Arena_zalloc(arena, lent_size);
    if(lent == NULL) return NULL;
    lent->next = NULL;
    PCB_memcpy(lent->ent.name, filename, (L+1)*sizeof(*filename));
    lent->ent.namelength = (uint32_t)L;
    return lent;
}

static bool PCB__FS_Iterator_entry_skip(
    const PCB_FS_Iterator *it, const PCB_FS_char *path
) {
    if(it->flags & PCB_FS_ITERATOR_FLAG_DONT_IGNORE_CUR_PAR) return false;
    if(PCB_FS_strcmp(path, PCB_FS_LIT(".")) == 0) return true;
    if(PCB_FS_strcmp(path, PCB_FS_LIT("..")) == 0) return true;
    return false;
}

static PCB_Status PCB__FS_Iterator_init_frame_handle(
    PCB_FS_Iterator *it, PCB_FS_Iterator_Frame *frame, const PCB_FS_char *filepath
) {
    PCB_Status result = PCB_OK();
#if PCB_PLATFORM_WINDOWS
    (void)filepath;
    result = PCB__FS_Iterator_Win32_opendir(it, frame, &it->_priv->findData);
    if(!PCB_ISOK(result)) return result;

    if(!PCB__FS_Iterator_entry_skip(it, it->_priv->findData.cFileName)) {
        PCB_FS_Iterator_Entry *ent = it->ent;
        if(it->flags & PCB_FS_ITERATOR_FLAG_PRELOAD) {
            PCB_FS_Iterator_Entry_List *lent = PCB_FS_Iterator_Entry_List_new(
                it->arena, it->_priv->findData.cFileName
            );
            if(lent == NULL) PCB__defer_l(PCB_CERR_NOMEM, error_handle);
            ent = &lent->ent;
            frame->current.list_head = lent;
            frame->entry_array.length += 1; //cache for list length
        } else {
            result = PCB__FS_Iterator_store_name(it, ent, it->_priv->findData.cFileName);
            if(!PCB_ISOK(result)) goto error_handle;
        }
        result = PCB__File_Info_from_dirent(&ent->info, &it->_priv->findData, it->current_filepath.data);
        if(!PCB_ISOK(result)) goto error_arena;
        it->flags |= PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY;
    }
#elif PCB_PLATFORM_POSIX
    const int OPEN_FLAGS =
        O_DIRECTORY |
        O_RDONLY |
        (it->flags & PCB_FS_ITERATOR_FLAG_FOLLOW_SYMLINKS ? O_NOFOLLOW : 0);
    if(it->stack.length == 1) //first frame
        result = PCB__FS_Iterator_POSIX_opendir_1st(frame, filepath, OPEN_FLAGS);
    else
        result = PCB__FS_Iterator_POSIX_opendir(frame, it->ent, OPEN_FLAGS);
    if(!PCB_ISOK(result)) return result;
    frame->handle.stream = fdopendir(frame->handle.fd);
    if(frame->handle.stream == NULL) {
        int e = errno;
        if(e == ENOMEM)
            result = PCB_CERR_NOMEM;
        else //these should not happen if fdopendir(3) tells the truth
            result = PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
        goto error_handle;
    }
#endif //platforms
    return result;
#if PCB_PLATFORM_WINDOWS
error_arena:
    if(it->flags & PCB_FS_ITERATOR_FLAG_PRELOAD)
        PCB_Arena_restore(it->arena, frame->previous.arena_state);
#endif
error_handle:
#if PCB_PLATFORM_WINDOWS
    FindClose(frame->handle);
#elif PCB_PLATFORM_POSIX
    close(frame->handle.fd);
#endif //platforms
    return result;
}

static PCB_Status PCB__FS_Iterator_new_frame(
    PCB_FS_Iterator *it, const PCB_FS_char* filepath
) {
    PCB_Status result = PCB_OK();
    PCB_FS_String *str = &it->current_filepath;
    // const size_t prev_L = str->length;
    PCB_FS_Iterator_Frame *frame;
    PCB_Arena_Mark* mark = PCB_Arena_mark(it->arena);
    if(mark == NULL) return PCB_CERR_NOMEM;

    if(!(it->flags & PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH)) {
        if(!PCB_FS_String_append_cstr(str, filepath))
            PCB__defer_l(PCB_CERR_NOMEM, error_mark);
#if PCB_PLATFORM_WINDOWS
        if(str->data[str->length-1] == '/') str->data[str->length-1] = '\\';
        else
#endif
        if(!PCB_FS_String_setSuffix_char(str, PCB_FS_DIR_DELIM))
            PCB__defer_l(PCB_CERR_NOMEM, error_str);
    }
    //NOTE: UB if `it->stack` is allocated on `it->arena`.
    if(it->stack.length == it->stack.capacity) {
        PCB_Vec_try_reserve(&it->stack, 1, result.code);
        switch(result.code) {
          case PCB_VEC_OK: break;
          case PCB_VEC_OOM: PCB__defer_l(PCB_CERR_NOMEM, error_str);
          case PCB_VEC_IOV: PCB_Unreachable; //unrealistic
          default: PCB_Unreachable;
        }
    }
    PCB_Vec_do_append_unchecked(&it->stack, PCB_ZEROED_T(PCB_FS_Iterator_Frame));

    frame = PCB_Vec_last_unchecked(&it->stack);
    frame->previous.arena_state = mark;
    frame->previous.filepath_length = str->length;
    result = PCB__FS_Iterator_init_frame_handle(it, frame, filepath);
    if(!PCB_ISOK(result)) {
        --it->stack.length;
        goto error_str;
    }
    return result;
error_str:
    // Don't reset. This gives the user a chance to log the error.
    // if(!(it->flags & PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH))
    //     str->data[str->length = prev_L] = '\0';
error_mark:
    PCB_Arena_restore(it->arena, mark);
    return result;
}

static void PCB__FS_Iterator_pop_frame(PCB_FS_Iterator *it) {
    PCB_FS_Iterator_Frame *top = PCB_Vec_last_unchecked(&it->stack);
    PCB_Arena_Mark* m = top->previous.arena_state;
    PCB_FS_String *str = &it->current_filepath;
    PCB_Arena_restore(it->arena, m);
#if PCB_PLATFORM_WINDOWS
    FindClose(top->handle);
#elif PCB_PLATFORM_POSIX
    closedir(top->handle.stream);
#endif
    if(--it->stack.length == 0) {
        PCB_String_reset(str);
        return;
    }
    top = PCB_Vec_last_unchecked(&it->stack);
    if(!(it->flags & PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH))
        str->data[str->length = top->previous.filepath_length] = '\0';
}

static PCB_Status PCB__FS_Iterator_maybe_new_frame(PCB_FS_Iterator *it, bool skip) {
    if(it->ent->info.type != PCB_FILETYPE_DIR) return PCB_OK(false);
    if(it->stack.length == it->maxdepth) return PCB_OK(false);
    if(skip) return PCB_OK(false);
    const PCB_FS_char* name = it->ent->name;
    if(!PCB_FS_strcmp(name, PCB_FS_LIT("."))) return PCB_OK(false);
    if(!PCB_FS_strcmp(name, PCB_FS_LIT(".."))) return PCB_OK(false);
    PCB_FS_Iterator_Frame *top_frame = PCB_Vec_last_unchecked(&it->stack);
    if(!(it->flags & PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH)) {
        PCB_FS_String *path = &it->current_filepath;
        path->data[path->length = top_frame->previous.filepath_length] = '\0';
    }
    //If the newly entered directory is empty (i.e. only "." and ".." exist there)
    //and we are in stream mode, `it->ent` will not be modified.
    //After the new frame is popped, another iteration will see that the file type
    //is a directory and will try to go there, looping forever.
    //We won't return to the current entry anyway, so the user won't see this
    //(unless an error occurs).
    //As you can probably tell, this is a hack.
    it->ent->info.type = PCB_FILETYPE_ERROR;
    PCB_Status result = PCB__FS_Iterator_new_frame(it, name);
    if(!PCB_ISOK(result)) return result;
    return PCB_OK(true);
}

static void PCB__FS_Iterator_pop_frame_streaming(PCB_FS_Iterator *it) {
    PCB__FS_Iterator_pop_frame(it);
    //Invalidate the previous entry. If it was a directory, another `next` would
    //try to go there and, in a good case, fail with TOCTOU.
    it->ent->info.type = PCB_FILETYPE_ERROR;
}

static PCB_Status PCB__FS_Iterator_streaming(PCB_FS_Iterator *it, bool skip) {
    PCB_FS_String *path = &it->current_filepath;
    while(true) {
        if(it->stack.length == 0) return PCB_OK(0);
        PCB_FS_Iterator_Frame *top_frame = PCB_Vec_last_unchecked(&it->stack);
#if PCB_PLATFORM_WINDOWS
        bool load_next = true;
        if(PCB_unlikely(it->flags & PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY)) {
            it->flags ^= PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY;
            load_next = false;
        }
#endif //Windows has this stupid FindFIRST and FindNEXT notion
        //There are no files visible in the filesystem with an empty name.
        //We treat an empty filename as there being no entry.
        if(PCB_likely(it->ent->namelength > 0)) do {
            PCB_Status result = PCB__FS_Iterator_maybe_new_frame(it, skip);
            if(!PCB_ISOK(result)) return result;
            if(!result.code) break;
            top_frame = PCB_Vec_last_unchecked(&it->stack);
#if PCB_PLATFORM_WINDOWS
            if(it->flags & PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY) {
                it->flags ^= PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY;
                load_next = false;
            }
#endif //new_frame may load the 1st entry, if so skip loading it here
        } while(0);
        while(true) {
#if PCB_PLATFORM_POSIX
            struct dirent *dirent = readdir(top_frame->handle.stream);
            if(dirent == NULL) break;
            const char* name = dirent->d_name;
            if(PCB__FS_Iterator_entry_skip(it, name)) continue;
            path->data[path->length = top_frame->previous.filepath_length] = '\0';
            PCB_Status result = PCB__FS_Iterator_store_name(it, it->ent, name);
            if(!PCB_ISOK(result)) return result;
            result = PCB__File_Info_from_dirent(
                &it->ent->info, top_frame->handle.fd, dirent, it->flags
            );
            if(!PCB_ISOK(result)) return result;
#elif PCB_PLATFORM_WINDOWS
            if(load_next) {
                bool ok = FindNextFileW(top_frame->handle, &it->_priv->findData);
                if(!ok) {
                    DWORD e = GetLastError();
                    if(e == ERROR_NO_MORE_FILES) break;
                    return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
                }
                const wchar_t* name = it->_priv->findData.cFileName;
                if(PCB__FS_Iterator_entry_skip(it, name)) continue;
                path->data[path->length = top_frame->previous.filepath_length] = '\0';
                PCB_Status result = PCB__FS_Iterator_store_name(it, it->ent, name);
                if(!PCB_ISOK(result)) return result;
                result = PCB__File_Info_from_dirent(&it->ent->info, &it->_priv->findData, path->data);
                if(!PCB_ISOK(result)) return result;
            }
            load_next = true;
#endif //platforms
            return PCB_OK(1);
        }
        PCB__FS_Iterator_pop_frame_streaming(it);
    }
    PCB_Unreachable;
}

static void PCB__FS_Iterator_pop_frame_preloaded(PCB_FS_Iterator *it) {
    PCB__FS_Iterator_pop_frame(it);
    //Comes from a frame that was just popped, invalidate; otherwise
    //it's an arena use-after-free.
    it->ent = NULL;
}

static bool PCB__FS_Iterator_update_path(
    PCB_FS_Iterator *it, const PCB_FS_char* comp
) {
    if(it->flags & PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH) return true;
    PCB_FS_String *path = &it->current_filepath;
    PCB_FS_Iterator_Frame *top_frame = PCB_Vec_last_unchecked(&it->stack);
    path->data[path->length = top_frame->previous.filepath_length] = '\0';
    return PCB_FS_String_append_cstr(path, comp);
}

static PCB_Status PCB__FS_Iterator_update_array(PCB_FS_Iterator *it) {
    PCB_FS_Iterator_Frame *top_frame = PCB_Vec_last_unchecked(&it->stack);
    if(top_frame->current.array_idx >= top_frame->entry_array.length) {
        PCB__FS_Iterator_pop_frame_preloaded(it); return PCB_OK(0);
    }
    PCB_FS_Iterator_Entry *new_ent = top_frame->entry_array.data[top_frame->current.array_idx];
    if(PCB__FS_Iterator_update_path(it, new_ent->name)) {
        it->ent = new_ent;
        ++top_frame->current.array_idx;
        return PCB_OK(1);
    }
    return PCB_CERR_NOMEM;
}

static PCB_Status PCB__FS_Iterator_update_list(PCB_FS_Iterator *it) {
    PCB_FS_Iterator_Frame *top_frame = PCB_Vec_last_unchecked(&it->stack);
    if(top_frame->current.list_head == NULL) {
        PCB__FS_Iterator_pop_frame_preloaded(it); return PCB_OK(0);
    }
    PCB_FS_Iterator_Entry_List *head = top_frame->current.list_head;
    if(PCB__FS_Iterator_update_path(it, head->ent.name)) {
        it->ent = &head->ent;
        top_frame->current.list_head = head->next;
        return PCB_OK(1);
    }
    return PCB_CERR_NOMEM;
}

static bool PCB__FS_Iterator_sort_top_frame(PCB_FS_Iterator *it) {
    PCB_FS_Iterator_Frame *top_frame = PCB_Vec_last_unchecked(&it->stack);
    PCB_FS_Iterator_Entry_Array *arr = &top_frame->entry_array;
    arr->data = (PCB_FS_Iterator_Entry**)PCB_Arena_alloc(
        it->arena, sizeof(*arr->data)*arr->length
    );
    if(arr->data == NULL) {
        it->flags |= PCB__FS_ITERATOR_FLAG_OOM;
        return false;
    }
    arr->capacity = arr->length;
    PCB_FS_Iterator_Entry_List *head = top_frame->current.list_head;
    size_t i = 0;
    while(head != NULL) {
        arr->data[i++] = &head->ent;
        head = head->next;
    }
    qsort(arr->data, arr->length, sizeof(*arr->data), it->comp);
    top_frame->current.array_idx = 0;
    return true;
}

static PCB_Status PCB__FS_Iterator_preloaded(PCB_FS_Iterator *it, bool skip) {
#if PCB_PLATFORM_WINDOWS
    if(PCB_unlikely(it->flags & PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY)) {
        it->flags ^= PCB__FS_ITERATOR_FLAG_WINDOWS_FIRST_ENTRY;
    }
#endif
    if(PCB_unlikely(it->flags & PCB__FS_ITERATOR_FLAG_OOM)) {
        if(it->comp != NULL && it->stack.length > 0) {
            PCB_FS_Iterator_Frame *top_frame = PCB_Vec_last_unchecked(&it->stack);
            if(top_frame->entry_list != NULL && top_frame->entry_array.data == NULL) {
                if(!PCB__FS_Iterator_sort_top_frame(it)) return PCB_CERR_NOMEM;
                it->flags ^= PCB__FS_ITERATOR_FLAG_OOM;
            }
        } //otherwise handled inside the loop
    }
    PCB_Status result;
    while(true) {
        if(it->stack.length == 0) return PCB_OK(0);
        size_t top_frame_idx = it->stack.length-1;
        PCB_FS_Iterator_Frame *top_frame = &it->stack.data[top_frame_idx];
        if(top_frame->entry_array.data != NULL || top_frame->entry_list != NULL) do {
            if(it->ent == NULL) break;
            result = PCB__FS_Iterator_maybe_new_frame(it, skip);
            if(!PCB_ISOK(result)) return result;
            if(!result.code) break;
            top_frame = &it->stack.data[top_frame_idx]; //stack may got realloc'd
            if(top_frame->entry_array.data != NULL)
                ++top_frame->current.array_idx;
            else if(top_frame->current.list_head != NULL)
                top_frame->current.list_head = top_frame->current.list_head->next;
            top_frame = PCB_Vec_last_unchecked(&it->stack);
        } while(0);
        if(top_frame->entry_array.data != NULL) {
            result = PCB__FS_Iterator_update_array(it);
            if(result.domain == PCB_STATUS_DOMAIN_SUCCESS && result.code == 0) continue;
            return result;
        } else if(top_frame->entry_list != NULL) {
            result = PCB__FS_Iterator_update_list(it);
            if(result.domain == PCB_STATUS_DOMAIN_SUCCESS && result.code == 0) continue;
            return result;
        }
        //On Windows, `new_frame` may create the first entry due
        //to the FindFIRST/FindNEXT semantic.
        //Some entries may also exist if we OOMed while loading.
        //It can't set `top_frame->entry_list` because it'd be picked up by
        //the code above, but `top_frame->current.list_head` is free to use.
        PCB_FS_Iterator_Entry_List *head = top_frame->current.list_head;
        PCB_FS_Iterator_Entry_List *cur = head;
        if(cur != NULL) {
            //On the happy path, this loop will not run.
            //If OOM happened during loading and the user manages to free up memory,
            //loading can be restarted from the tail.
            while(cur->next != NULL) cur = cur->next;
        }
        while(true) {
            PCB_FS_Iterator_Entry_List *lent;
#if PCB_PLATFORM_WINDOWS
            if(it->flags & PCB__FS_ITERATOR_FLAG_OOM)
                it->flags ^= PCB__FS_ITERATOR_FLAG_OOM;
            else
                if(!FindNextFileW(top_frame->handle, &it->_priv->findData)) break;
            const wchar_t *name = it->_priv->findData.cFileName;
            //NOTE: Current implementation requires keeping track of filepath.
            //This may change in the future.
            PCB_WString *path = &it->current_filepath;
#elif PCB_PLATFORM_POSIX
            struct dirent *dirent = readdir(top_frame->handle.stream);
            if(dirent == NULL) break;
            const char *name = dirent->d_name;
#endif //platforms
            if(PCB__FS_Iterator_entry_skip(it, name)) continue;
#if PCB_PLATFORM_WINDOWS
            if(!PCB_WString_append_cstr(path, name)) goto oom;
#endif
            lent = PCB_FS_Iterator_Entry_List_new(it->arena, name);
            if(lent == NULL) {
#if PCB_PLATFORM_WINDOWS
                path->data[path->length = top_frame->previous.filepath_length] = '\0';
#endif
                goto oom;
            }
            if(cur == NULL) {
                head = lent;
                top_frame->current.list_head = lent;
            } else {
                cur->next = lent;
            }
            cur = lent;
            top_frame->entry_array.length += 1; //cache for list length
            //Returning an error here is not really possible - how would we restart?
#if PCB_PLATFORM_WINDOWS
            (void)PCB__File_Info_from_dirent(&lent->ent.info, &it->_priv->findData, path->data);
            path->data[path->length = top_frame->previous.filepath_length] = '\0';
#elif PCB_PLATFORM_POSIX
            (void)PCB__File_Info_from_dirent(&lent->ent.info, top_frame->handle.fd, dirent, it->flags);
#endif //platforms
            continue;
        oom:
            it->flags |= PCB__FS_ITERATOR_FLAG_OOM;
            return PCB_CERR_NOMEM;
        }
#if PCB_PLATFORM_WINDOWS
        DWORD e = GetLastError();
        if(e != ERROR_NO_MORE_FILES) return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
#endif
        if(head == NULL) { PCB__FS_Iterator_pop_frame(it); continue; } //no entries
        top_frame->entry_list = head;
        if(it->comp == NULL) continue;
        if(!PCB__FS_Iterator_sort_top_frame(it)) return PCB_CERR_NOMEM;
    }
}
#endif //only available there

PCB_Status PCB_FS_Iterator_init(
    PCB_FS_Iterator *it, const PCB_FS_char *topdir,
    PCB_FS_Iterator_Flags flags, size_t maxdepth
) {
#if PCB_PLATFORM_WINDOWS || PCB_PLATFORM_POSIX
    PCB_Status result = PCB_OK();
    PCB_CHECK_SELF(it, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_NULL(topdir, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_WINDOWS
    if(flags & PCB_FS_ITERATOR_FLAG_NO_CURRENT_FILEPATH)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
#endif //TODO: Possible on Windows via NtCreateFile + NtQueryDirectoryFile.
    if(flags & PCB_FS_ITERATOR_FLAG_POSTORDER)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
    PCB_FS_StringView topdir_sv = PCB_FS_StringView_from_cstr(topdir);
    if(topdir_sv.length == 0)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);

    bool user_provided_arena = it->arena != NULL;
    if(user_provided_arena) { //User provided arena
        PCB_Arena_ref(it->arena);
    } else {
        it->arena = PCB_Arena_init((size_t)1 << 21);
        if(it->arena == NULL) PCB__defer_l(PCB_CERR_NOMEM, oom);
    }
    it->mark = PCB_Arena_mark(it->arena);
    if(it->mark == NULL)
        PCB__defer_l(PCB_CERR_NOMEM, error_arena);
    it->_priv = (PCB_FS_Iterator_Internal*)PCB_Arena_zalloc(it->arena, sizeof(*it->_priv));
    if(it->_priv == NULL) PCB__defer_l(PCB_CERR_NOMEM, error_mark);
    //With non-zero max depth there is no reason to allocate `it->stack`
    //on the heap - preallocate it on the arena.
    if(maxdepth != 0) {
        it->stack.data = (PCB_FS_Iterator_Frame*)PCB_Arena_alloc(
            it->arena, maxdepth*sizeof(*it->stack.data)
        );
        if(it->stack.data == NULL) PCB__defer_l(PCB_CERR_NOMEM, error_mark);
        it->stack.capacity = maxdepth;
    }
    //Stream mode doesn't require allocating entries per directory. Preallocate it.
    if(!(flags & PCB_FS_ITERATOR_FLAG_PRELOAD)) {
        it->ent = (PCB_FS_Iterator_Entry*)PCB_Arena_zalloc(
            it->arena,
            offsetof(PCB_FS_Iterator_Entry, name) + PCB__FS_IT_MAX_SUPPORTED_COMPONENT_BYTES
        );
        if(it->ent == NULL) PCB__defer_l(PCB_CERR_NOMEM, error_mark);
    }
    it->flags = flags;
    it->maxdepth = maxdepth;
    result = PCB__FS_Iterator_new_frame(it, topdir);
    if(!PCB_ISOK(result)) goto error_str;
    return result;
error_str:
    PCB_FS_String_destroy(&it->current_filepath);
    it->flags = 0;
    it->maxdepth = 0;
error_mark:
    PCB_Arena_restore(it->arena, it->mark);
    it->mark = NULL;
error_arena:
    PCB_Arena_unref(it->arena);
    if(!user_provided_arena) it->arena = NULL;
oom:
    return result;
#else
    (void)it; (void)topdir; (void)flags; (void)maxdepth;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

PCB_Status PCB_FS_Iterator_next(PCB_FS_Iterator *it, bool skip) {
#if PCB_PLATFORM_WINDOWS || PCB_PLATFORM_POSIX
    PCB_CHECK_SELF(it, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    if(it->flags & PCB_FS_ITERATOR_FLAG_PRELOAD)
        return PCB__FS_Iterator_preloaded(it, skip);
    return PCB__FS_Iterator_streaming(it, skip);
#else
    (void)it; (void)skip;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

size_t PCB_FS_Iterator_depth(const PCB_FS_Iterator *it) {
    PCB_CHECK_SELF(it, 0);
    return it->stack.length;
}

void PCB_FS_Iterator_reset(PCB_FS_Iterator *it) {
    PCB_CHECK_SELF(it,);
    for(size_t i = it->stack.length; i > 0; i--) {
        PCB_FS_Iterator_Frame *frame = &it->stack.data[i-1];
#if PCB_PLATFORM_WINDOWS
        FindClose(frame->handle);
#elif PCB_PLATFORM_POSIX
        closedir(frame->handle.stream); //closes `frame->handle.fd` internally
#else
        (void)frame;
#endif //platforms
    }
    if(it->stack.length > 0) {
        PCB_Arena_restore(it->arena, it->stack.data[0].previous.arena_state);
        it->stack.length = 0;
    }
    PCB_String_reset(&it->current_filepath);
}

PCB_Status PCB_FS_Iterator_reinit(
    PCB_FS_Iterator *it,
    const PCB_FS_char *topdir
) {
#if PCB_PLATFORM_WINDOWS || PCB_PLATFORM_POSIX
    PCB_CHECK_SELF(it, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_NULL(topdir, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_FS_StringView topdir_sv = PCB_FS_StringView_from_cstr(topdir);
    if(topdir_sv.length == 0)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    return PCB__FS_Iterator_new_frame(it, topdir);
#else
    (void)it; (void)topdir;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

void PCB_FS_Iterator_destroy(PCB_FS_Iterator *it) {
    if(it == NULL) return;
    for(size_t i = it->stack.length; i > 0; i--) {
        PCB_FS_Iterator_Frame *frame = &it->stack.data[i-1];
#if PCB_PLATFORM_WINDOWS
        FindClose(frame->handle);
#elif PCB_PLATFORM_POSIX
        closedir(frame->handle.stream); //closes `frame->handle.fd` internally
#else
        (void)frame;
#endif //platforms
    }
    PCB_FS_String_destroy(&it->current_filepath);
    it->ent = NULL; //was allocated in `it->arena`
    if(it->maxdepth == 0) {
        PCB_Vec_destroy(&it->stack);
    } else {
        it->stack.data = NULL;
        it->stack.length = it->stack.capacity = 0;
    }
    it->flags = 0;
    it->maxdepth = 0;
    PCB_Arena_restore(it->arena, it->mark);
    it->mark = NULL;
    PCB_Arena_unref(it->arena);
    it->arena = NULL;
}
#endif //PCB_IMPLEMENTATION_FS



//Section 3.3: Input/output utilities
#ifdef PCB_IMPLEMENTATION_IO
PCB_File PCB_IO_get_stdin(void) {
    PCB_File f = PCB_File_init();
#if PCB_PLATFORM_WINDOWS
    f.handle = GetStdHandle(STD_INPUT_HANDLE);
#elif PCB_PLATFORM_POSIX
    f.handle = STDIN_FILENO;
#endif //platforms
    return f;
}

PCB_File PCB_IO_get_stdout(void) {
    PCB_File f = PCB_File_init();
#if PCB_PLATFORM_WINDOWS
    f.handle = GetStdHandle(STD_OUTPUT_HANDLE);
#elif PCB_PLATFORM_POSIX
    f.handle = STDOUT_FILENO;
#endif //platforms
    return f;
}

PCB_File PCB_IO_get_stderr(void) {
    PCB_File f = PCB_File_init();
#if PCB_PLATFORM_WINDOWS
    f.handle = GetStdHandle(STD_ERROR_HANDLE);
#elif PCB_PLATFORM_POSIX
    f.handle = STDERR_FILENO;
#endif //platforms
    return f;
}

PCB_Status PCB_IO_pipe_new(PCB_Pipe *p, bool noninheritable) {
#if PCB_PLATFORM_WINDOWS
    //NOTE: We may in the future reimplement this to use NtCreateNamedPipeFile.
    //This may be confusing at first because we're creating an anonymous pipe here.
    //Well, there's no such thing in the NT kernel.
    //Wine uses "\??\pipe\Win32.Pipes.<PID>.<counter>" path to create such pipes
    //and, as of commit 0bbf48a2648, it's not thread safe because the counter
    //is not modified atomically and the call doesn't fail if the pipe already exists.
    //I'm not sure, however, if taking responsibility for such low level thing
    //is a good move, hence this comment exists.
    //@sa https://learn.microsoft.com/en-us/windows/win32/devnotes/nt-create-named-pipe-file
    SECURITY_ATTRIBUTES sa;
    sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = !noninheritable;
    return CreatePipe(&p->read_end.handle, &p->write_end.handle, &sa, 0)
        ? PCB_OK() : PCB_STATUS_NATIVE_SYSTEM_API();
#elif PCB_PLATFORM_POSIX
    int fds[2];
#ifdef _GNU_SOURCE
    if(pipe2(fds, (noninheritable ? O_CLOEXEC : 0)) < 0)
        return PCB_STATUS_NATIVE_SYSTEM_API();
#else
    //TODO: SUSv5 standardized pipe2.
    if(pipe(fds) < 0) return PCB_STATUS_NATIVE_SYSTEM_API();
    if(noninheritable) {
        for(int i = 0; i < 2; i++) {
            if(fcntl(fds[0], F_SETFD, FD_CLOEXEC) == 0) continue;
            int e = errno;
            PCB_File fs[2] = { {fds[0]}, {fds[1]} };
            PCB_File_close(fs[0]); PCB_File_close(fs[1]);
            errno = e;
            return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
        }
    }
#endif //_GNU_SOURCE
    p->read_end.handle  = fds[0];
    p->write_end.handle = fds[1];
    return PCB_OK();
#else
    (void)p;
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}
#endif //PCB_IMPLEMENTATION_IO



//Section 3.4: Strings, string views, vectors of strings...
#ifdef PCB_IMPLEMENTATION_STRING
size_t PCB_strlen_char8 (const PCB_char8   *str) { const PCB_char8*  s = str; while(*s) {++s;} return (size_t)(s - str); }
size_t PCB_strlen_char16(const PCB_char16  *str) { const PCB_char16* s = str; while(*s) {++s;} return (size_t)(s - str); }
size_t PCB_strlen_char32(const PCB_char32  *str) { const PCB_char32* s = str; while(*s) {++s;} return (size_t)(s - str); }

size_t PCB_strnlen_char8 (const PCB_char8  *str, size_t n) { const PCB_char8  *s = str; while(n > 0 && *s) {--n; ++s;} return (size_t)(s - str); }
size_t PCB_strnlen_char16(const PCB_char16 *str, size_t n) { const PCB_char16 *s = str; while(n > 0 && *s) {--n; ++s;} return (size_t)(s - str); }
size_t PCB_strnlen_char32(const PCB_char32 *str, size_t n) { const PCB_char32 *s = str; while(n > 0 && *s) {--n; ++s;} return (size_t)(s - str); }

int PCB_strcmp_char8 (const PCB_char8*   s1, const PCB_char8*  s2) {
    while(*s1 && *s1 == *s2) { ++s1; ++s2; }
    return (*s1 > *s2) - (*s1 < *s2);
}
int PCB_strcmp_char16(const PCB_char16*  s1, const PCB_char16* s2) {
    while(*s1 && *s1 == *s2) { ++s1; ++s2; }
    return (*s1 > *s2) - (*s1 < *s2);
}
int PCB_strcmp_char32(const PCB_char32*  s1, const PCB_char32* s2) {
    while(*s1 && *s1 == *s2) { ++s1; ++s2; }
    return (*s1 > *s2) - (*s1 < *s2);
}

int PCB_strncmp_char8(const PCB_char8*   s1, const PCB_char8*  s2, size_t n) {
    while(n > 0 && *s1 && *s1 == *s2) { ++s1; ++s2; --n; }
    return n == 0 ? 0 : ((*s1 > *s2) - (*s1 < *s2));
}
int PCB_strncmp_char16(const PCB_char16* s1, const PCB_char16* s2, size_t n) {
    while(n > 0 && *s1 && *s1 == *s2) { ++s1; ++s2; --n; }
    return n == 0 ? 0 : ((*s1 > *s2) - (*s1 < *s2));
}
int PCB_strncmp_char32(const PCB_char32* s1, const PCB_char32* s2, size_t n) {
    while(n > 0 && *s1 && *s1 == *s2) { ++s1; ++s2; --n; }
    return n == 0 ? 0 : ((*s1 > *s2) - (*s1 < *s2));
}

#define PCB__strlen_char(str) PCB_strlen(str)
#define PCB__strlen_wchar_t(str) PCB_wcslen(str)

//`PCB__strlen_##charType` with `PCB_char(8|16|32)` expand to these identifiers.
#define PCB__strlen_PCB_char8  PCB_strlen_char8
#define PCB__strlen_PCB_char16 PCB_strlen_char16
#define PCB__strlen_PCB_char32 PCB_strlen_char32

//poor man's C++ templates
#define PCB__Str_destroy(Type) \
void Type##_destroy(Type* PCB_restrict str) { \
    PCB_CHECK_SELF(str,); \
    PCB_Vec_destroy(str); \
}
PCB__Str_destroy(PCB_String)    //PCB_String_destroy()
PCB__Str_destroy(PCB_WString)   //PCB_WString_destroy()
PCB__Str_destroy(PCB_U8String)  //PCB_U8String_destroy()
PCB__Str_destroy(PCB_U16String) //PCB_U16String_destroy()
PCB__Str_destroy(PCB_U32String) //PCB_U32String_destroy()
#undef PCB__Str_destroy

#define PCB__Str_reserve(Type, charType) \
bool Type##_reserve(Type* PCB_restrict str, const size_t howMany) { \
    PCB_CHECK_SELF(str, false); \
    const size_t newSize = str->length + howMany + 1; /*'\0'*/ \
    if(newSize <= str->capacity) return true; \
    if(newSize > (SIZE_MAX)/2 / sizeof(*str->data)) return false; \
    size_t newCapacity = str->capacity == 0 ? PCB_VEC_INITIAL_CAPACITY : str->capacity; \
    while(newSize > newCapacity) newCapacity *= 2; \
    if(newCapacity > (SIZE_MAX/2) / sizeof(*str->data)) return false; \
    charType* newData = (charType*)PCB_realloc(str->data, newCapacity * sizeof(*str->data)); \
    if(newData == NULL) return false; \
    str->data = newData; str->capacity = newCapacity; \
    return true; \
}
PCB__Str_reserve(PCB_String,    char)       //PCB_String_reserve()
PCB__Str_reserve(PCB_WString,   wchar_t)    //PCB_WString_reserve()
PCB__Str_reserve(PCB_U8String,  PCB_char8)  //PCB_U8String_reserve()
PCB__Str_reserve(PCB_U16String, PCB_char16) //PCB_U16String_reserve()
PCB__Str_reserve(PCB_U32String, PCB_char32) //PCB_U32String_reserve()
#undef PCB__Str_reserve

#define PCB__Str_reserve_to(Type, charType) \
bool Type##_reserve_to(Type* PCB_restrict str, const size_t cap) { \
    PCB_CHECK_SELF(str, false); \
    if(cap <= str->capacity) return true; \
    if(cap > (SIZE_MAX)/2 / sizeof(*str->data)) return false; \
    size_t newCapacity = str->capacity == 0 ? PCB_VEC_INITIAL_CAPACITY : str->capacity; \
    while(cap > newCapacity) newCapacity *= 2; \
    if(newCapacity > (SIZE_MAX/2) / sizeof(*str->data)) return false; \
    charType* newData = (charType*)PCB_realloc(str->data, newCapacity * sizeof(*str->data)); \
    if(newData == NULL) return false; \
    str->data = newData; str->capacity = newCapacity; \
    return true; \
}
PCB__Str_reserve_to(PCB_String,    char)        //PCB_String_reserve_to()
PCB__Str_reserve_to(PCB_WString,   wchar_t)     //PCB_WString_reserve_to()
PCB__Str_reserve_to(PCB_U8String,  PCB_char8)   //PCB_U8String_reserve_to()
PCB__Str_reserve_to(PCB_U16String, PCB_char16)  //PCB_U16String_reserve_to()
PCB__Str_reserve_to(PCB_U32String, PCB_char32)  //PCB_U32String_reserve_to()

#define PCB__Str_resize(Type) \
bool Type##_resize(Type* PCB_restrict str, const size_t targetLength) { \
    PCB_CHECK_SELF(str, false); \
    if(targetLength == str->length) return true; \
    else if(targetLength < str->length) { \
        str->data[str->length = targetLength] = '\0'; \
        return true; \
    } \
    return Type##_reserve_to(str, targetLength - str->length); \
}
PCB__Str_resize(PCB_String)    //PCB_String_resize()
PCB__Str_resize(PCB_WString)   //PCB_WString_resize()
PCB__Str_resize(PCB_U8String)  //PCB_U8String_resize()
PCB__Str_resize(PCB_U16String) //PCB_U16String_resize()
PCB__Str_resize(PCB_U32String) //PCB_U32String_resize()
#undef PCB__Str_resize

#define PCB__Str_append(Type) \
bool Type##_append(Type* str, const Type* other) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK_NULL(other, false); \
    if(PCB_String_isEmpty(other)) return true; \
    if(!Type##_reserve(str, other->length)) return false; \
    PCB_memcpy( \
        str->data + str->length, \
        other->data, \
        other->length * sizeof(*str->data) \
    ); \
    str->data[str->length += other->length] = '\0'; \
    return true; \
}
PCB__Str_append(PCB_String)    //PCB_String_append()
PCB__Str_append(PCB_WString)   //PCB_WString_append()
PCB__Str_append(PCB_U8String)  //PCB_U8String_append()
PCB__Str_append(PCB_U16String) //PCB_U16String_append()
PCB__Str_append(PCB_U32String) //PCB_U32String_append()
#undef PCB__Str_append

#define PCB__Str_append_sv(Type, svType, charType) \
bool Type##_append_sv(Type* PCB_restrict str, svType sv) { \
    PCB_CHECK_SELF(str, false); \
    if(PCB_String_isEmpty(&sv)) return true; \
    const charType* PCB_maybe_restrict data = sv.data; \
    PCB_CHECK((uintptr_t)str->data <= (uintptr_t)data && \
              (uintptr_t)data <= (uintptr_t)(str->data + str->length), false); \
    if(!Type##_reserve(str, sv.length)) return false; \
    PCB_memcpy(str->data + str->length, data, sv.length * sizeof(*str->data)); \
    str->data[str->length += sv.length] = '\0'; \
    return true; \
}
PCB__Str_append_sv(PCB_String,    PCB_StringView,    char)       //PCB_String_append_sv()
PCB__Str_append_sv(PCB_WString,   PCB_WStringView,   wchar_t)    //PCB_WString_append_sv()
PCB__Str_append_sv(PCB_U8String,  PCB_U8StringView,  PCB_char8)  //PCB_U8String_append_sv()
PCB__Str_append_sv(PCB_U16String, PCB_U16StringView, PCB_char16) //PCB_U16String_append_sv()
PCB__Str_append_sv(PCB_U32String, PCB_U32StringView, PCB_char32) //PCB_U32String_append_sv()
#undef PCB__Str_append_sv

#define PCB__Str_append_cstr(Type, charType) \
bool Type##_append_cstr( \
    Type* PCB_restrict str, const charType* PCB_maybe_restrict cstr \
) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK_NULL(cstr, false); \
    PCB_CHECK((uintptr_t)str->data <= (uintptr_t)cstr && \
              (uintptr_t)cstr <= (uintptr_t)(str->data + str->length), false); \
    size_t len = PCB__strlen_##charType(cstr); \
    if(len == 0) return true; \
    if(!Type##_reserve(str, len)) return false; \
    PCB_memcpy(str->data + str->length, cstr, (len + 1) * sizeof(*str->data)); \
    str->length += len; \
    return true; \
}
PCB__Str_append_cstr(PCB_String,    char)       //PCB_String_append_cstr()
PCB__Str_append_cstr(PCB_WString,   wchar_t)    //PCB_WString_append_cstr()
PCB__Str_append_cstr(PCB_U8String,  PCB_char8)  //PCB_U8String_append_cstr()
PCB__Str_append_cstr(PCB_U16String, PCB_char16) //PCB_U16String_append_cstr()
PCB__Str_append_cstr(PCB_U32String, PCB_char32) //PCB_U32String_append_cstr()
#undef PCB__Str_append_cstr

#define PCB__Str_append_cstrs(Type, svType, charType) \
PCB_ssize_t Type##_append_cstrs( \
    Type* PCB_restrict str, svType cstrs \
) { \
    PCB_CHECK_SELF(str, -1); \
    if(PCB_Vec_isEmpty(&cstrs)) return 0; \
    size_t cstrsLength = 0; \
    PCB_Vec_forEach_it(&cstrs, it, const charType* const) { \
        if(*it == NULL) continue; \
        if((uintptr_t)str->data <= (uintptr_t)*it && \
           (uintptr_t)*it <= (uintptr_t)(str->data + str->length)) continue; \
        cstrsLength += PCB__strlen_##charType(*it); \
        if(cstrsLength + str->length > (SIZE_MAX/2) / sizeof(*str->data)) return -1; \
    } \
    if(cstrsLength == 0) return 0; \
    if(!Type##_reserve(str, cstrsLength)) return -1; \
    charType* cursor = str->data + str->length; \
    PCB_ssize_t appended = 0; \
    PCB_Vec_forEach_it(&cstrs, it, const charType* const) { \
        if(*it == NULL) continue; \
        if((uintptr_t)str->data <= (uintptr_t)*it && \
           (uintptr_t)*it <= (uintptr_t)(str->data + str->length)) continue; \
        size_t l = PCB__strlen_##charType(*it); \
        PCB_memcpy(cursor, *it, l * sizeof(*str->data)); \
        cursor += l; ++appended; \
    } \
    str->data[str->length += cstrsLength] = '\0'; \
    return appended; \
}
PCB__Str_append_cstrs(PCB_String,    PCB_CStringsView,    char)       //PCB_String_append_cstrs()
PCB__Str_append_cstrs(PCB_WString,   PCB_WCStringsView,   wchar_t)    //PCB_WString_append_cstrs()
PCB__Str_append_cstrs(PCB_U8String,  PCB_U8CStringsView,  PCB_char8)  //PCB_U8String_append_cstrs()
PCB__Str_append_cstrs(PCB_U16String, PCB_U16CStringsView, PCB_char16) //PCB_U1String_append_cstrs()
PCB__Str_append_cstrs(PCB_U32String, PCB_U32CStringsView, PCB_char32) //PCB_U32String_append_cstrs()
#undef PCB__Str_append_cstrs

#define PCB__Str_append_cstr_v(Type, charType) \
PCB_ssize_t Type##_append_cstr_v(Type* PCB_restrict str, ...) { \
    PCB_CHECK_SELF(str, -1); \
    va_list args; \
    size_t argsLength = 0; \
    va_start(args, str); \
    PCB_VA_forEach_until(args, const charType*, NULL, arg) { \
        if((uintptr_t)str->data <= (uintptr_t)arg && \
           (uintptr_t)arg <= (uintptr_t)(str->data + str->length)) continue; \
        argsLength += PCB__strlen_##charType(arg); \
        if(argsLength + str->length > SIZE_MAX/2/sizeof(*str->data)) return -1; \
    } \
    va_end(args); \
    if(argsLength == 0) return 0; \
\
    if(!Type##_reserve(str, argsLength)) return -1; \
\
    PCB_ssize_t appended = 0; \
    charType* cursor = str->data + str->length; \
    va_start(args, str); \
    PCB_VA_forEach_until(args, const charType*, NULL, arg) { \
        if((uintptr_t)str->data <= (uintptr_t)arg && \
           (uintptr_t)arg <= (uintptr_t)(str->data + str->length)) continue; \
        size_t l = PCB__strlen_##charType(arg); \
        PCB_memcpy(cursor, arg, l*sizeof(*str->data)); \
        cursor += l; ++appended; \
    } \
    va_end(args); \
\
    str->data[str->length += argsLength] = '\0'; \
    return appended; \
}
PCB__Str_append_cstr_v(PCB_String,    char)       //PCB_String_append_cstr_v()
PCB__Str_append_cstr_v(PCB_WString,   wchar_t)    //PCB_WString_append_cstr_v()
PCB__Str_append_cstr_v(PCB_U8String,  PCB_char8)  //PCB_U8String_append_cstr_v()
PCB__Str_append_cstr_v(PCB_U16String, PCB_char16) //PCB_U16String_append_cstr_v()
PCB__Str_append_cstr_v(PCB_U32String, PCB_char32) //PCB_U32String_append_cstr_v()
#undef PCB__Str_append_cstr_v

#define PCB__Str_append_chars(Type, charType) \
bool Type##_append_chars( \
    Type* PCB_restrict str, const charType c, const size_t howManyTimes \
) { \
    PCB_CHECK_SELF(str, false); \
    if(c == '\0') return true; \
    if(!Type##_reserve(str, howManyTimes)) return false; \
    size_t n = howManyTimes; \
    for(charType* cursor = str->data + str->length; n > 0; *cursor++ = c, --n) {} \
    str->data[str->length += howManyTimes] = '\0'; \
    return true; \
}
PCB__Str_append_chars(PCB_String,    char)       //PCB_String_append_chars()
PCB__Str_append_chars(PCB_WString,   wchar_t)    //PCB_WString_append_chars()
PCB__Str_append_chars(PCB_U8String,  PCB_char8)  //PCB_U8String_append_chars()
PCB__Str_append_chars(PCB_U16String, PCB_char16) //PCB_U16String_append_chars()
PCB__Str_append_chars(PCB_U32String, PCB_char32) //PCB_U32String_append_chars()
#undef PCB__Str_append_chars

bool PCB_String_appendf(
    PCB_String* PCB_restrict str, const char* PCB_maybe_restrict fmt, ...
) {
#ifdef PCB_HAS_STDIO_H
    va_list args;
    va_start(args, fmt);
    bool result = PCB_String_appendfv(str, fmt, args);
    va_end(args);
    return result;
#else
    (void)str; (void)fmt;
    return false;
#endif //PCB_HAS_STDIO_H
}

bool PCB_String_appendfv(
    PCB_String* PCB_restrict str, const char* PCB_maybe_restrict fmt, va_list ap
) {
#ifdef PCB_HAS_STDIO_H
    PCB_CHECK_SELF(str, false);
    PCB_CHECK_NULL(fmt, false);
    PCB_CHECK((uintptr_t)str->data <= (uintptr_t)fmt &&
              (uintptr_t)fmt <= (uintptr_t)(str->data + str->length), false);

    va_list args;
    va_copy(args, ap);
    //'\0' is implicitly stored at the end
    const size_t req = (unsigned int)PCB_vsnprintf(NULL, 0, fmt, args);
    va_end(args);
    if(req == 0) return true;
    if(!PCB_String_reserve(str, req)) return false;

    va_copy(args, ap); //                      '\0'
    PCB_vsnprintf(str->data + str->length, req + 1, fmt, args);
    va_end(args);
    str->length += req;
    return true;
#else
    (void)str; (void)fmt; (void)ap;
    return false;
#endif //PCB_HAS_STDIO_H
}

#define PCB__Str_append_codepoint(Type, bits) \
bool Type##_append_codepoint(Type* PCB_restrict str, uint32_t codepoint) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(!PCB_IsValidUnicode(codepoint), false); \
    uint8_t l = PCB_GetUTF##bits##Length_unchecked(codepoint); \
    if(!Type##_reserve(str, l)) return false; \
    PCB_StoreUTF##bits##Codepoint((PCB_char##bits*)str->data + str->length, codepoint); \
    str->data[str->length += l] = '\0'; \
    return true; \
}
PCB__Str_append_codepoint(PCB_String,     8) //PCB_String_append_codepoint()
PCB__Str_append_codepoint(PCB_U8String,   8) //PCB_U8String_append_codepoint()
PCB__Str_append_codepoint(PCB_U16String, 16) //PCB_U16String_append_codepoint()
PCB__Str_append_codepoint(PCB_U32String, 32) //PCB_U32String_append_codepoint()
#undef PCB__Str_append_codepoint

bool PCB_WString_append_codepoint(PCB_WString* PCB_restrict str, uint32_t codepoint) {
    PCB_CHECK_SELF(str, false);
    PCB_CHECK(!PCB_IsValidUnicode(codepoint), false);
#if PCB_PLATFORM_WINDOWS
    uint8_t l = PCB_GetUTF16Length_unchecked(codepoint);
    if(!PCB_WString_reserve(str, l)) return false;
    PCB_StoreUTF16Codepoint((PCB_char16*)str->data + str->length, codepoint);
    str->data[str->length += l] = '\0';
#else
    PCB_static_assert(sizeof(wchar_t) == sizeof(codepoint),);
    if(!PCB_WString_reserve(str, 1)) return false;
    str->data[  str->length] = (wchar_t)codepoint;
    str->data[++str->length] = '\0';
#endif //Windows being defective...
    return true;
}

PCB_ssize_t PCB_String_append_codepoints(
    PCB_String* PCB_restrict str, PCB_U32StringView codepoints
) {
    PCB_CHECK_SELF(str, -1);
    if(PCB_String_isEmpty(&codepoints)) return 0;
    size_t neededLen = 0;
    PCB_Vec_forEach_it(&codepoints, c, const PCB_char32) {
        neededLen += (size_t)PCB_GetUTF8Length(*c);
        if(neededLen + str->length > SIZE_MAX/2) return -1;
    }
    if(neededLen == 0) return 0;
    if(!PCB_String_reserve(str, neededLen)) return -1;

    PCB_char8* cursor = (PCB_char8*)str->data + str->length;
    PCB_ssize_t appended = 0;
    PCB_Vec_forEach_it(&codepoints, c, const PCB_char32) {
        if(!PCB_IsValidUnicode(*c)) continue;
        cursor = PCB_StoreUTF8Codepoint(cursor, *c);
        ++appended;
    }
    str->data[str->length += neededLen] = '\0';
    return appended;
}

#define PCB__Str_insert(Type) \
bool Type##_insert( \
    Type* PCB_maybe_restrict str, const Type* PCB_maybe_restrict other, \
    size_t position \
) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(position > str->length, false); \
    if(PCB_String_isEmpty(other)) return true; /* the latter should be impossible */ \
    PCB_CHECK(str == other || str->data == other->data, false); /* <--- */ \
\
    if(!Type##_reserve(str, other->length)) return false; \
    PCB_memmove( \
        str->data + position + other->length, \
        str->data + position, \
        (str->length - position)*sizeof(*str->data) \
    ); \
    PCB_memcpy(str->data + position, other->data, other->length*sizeof(*str->data)); \
    str->data[str->length += other->length] = '\0'; \
    return true; \
}
PCB__Str_insert(PCB_String)    //PCB_String_insert()
PCB__Str_insert(PCB_WString)   //PCB_WString_insert()
PCB__Str_insert(PCB_U8String)  //PCB_U8String_insert()
PCB__Str_insert(PCB_U16String) //PCB_U16String_insert()
PCB__Str_insert(PCB_U32String) //PCB_U32String_insert()
#undef PCB__Str_insert

#define PCB__Str_insert_sv(Type, svType, charType) \
bool Type##_insert_sv(Type* PCB_restrict str, svType sv, size_t position) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(position > str->length, false); \
    if(PCB_String_isEmpty(&sv)) return true; \
    const charType* PCB_maybe_restrict data = sv.data; \
    PCB_CHECK((uintptr_t)str->data <= (uintptr_t)data && \
              (uintptr_t)data <= (uintptr_t)(str->data + str->length), false); \
\
    if(!Type##_reserve(str, sv.length)) return false; \
    PCB_memmove( \
        str->data + position + sv.length, \
        str->data + position, \
        (str->length - position)*sizeof(*str->data) \
    ); \
    PCB_memcpy(str->data + position, data, sv.length*sizeof(*str->data)); \
    str->data[str->length += sv.length] = '\0'; \
    return true; \
}
PCB__Str_insert_sv(PCB_String,    PCB_StringView,    char)       //PCB_String_insert_sv()
PCB__Str_insert_sv(PCB_WString,   PCB_WStringView,   wchar_t)    //PCB_WString_insert_sv()
PCB__Str_insert_sv(PCB_U8String,  PCB_U8StringView,  PCB_char8)  //PCB_U8String_insert_sv()
PCB__Str_insert_sv(PCB_U16String, PCB_U16StringView, PCB_char16) //PCB_U16String_insert_sv()
PCB__Str_insert_sv(PCB_U32String, PCB_U32StringView, PCB_char32) //PCB_U32String_insert_sv()
#undef PCB__Str_insert_sv

#define PCB__Str_insert_cstr(Type, charType) \
bool Type##_insert_cstr( \
    Type* PCB_restrict str, const charType* PCB_maybe_restrict cstr, \
    size_t position \
) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK_NULL(cstr, false); \
    PCB_CHECK(position > str->length, false); \
    PCB_CHECK((uintptr_t)str->data <= (uintptr_t)cstr && \
              (uintptr_t)cstr <= (uintptr_t)(str->data + str->length), false); \
\
    size_t len = PCB__strlen_##charType(cstr); \
    if(len == 0) return true; \
    if(!Type##_reserve(str, len)) return false; \
    PCB_memmove( \
        str->data + position + len, \
        str->data + position, \
        (str->length - position)*sizeof(*str->data) \
    ); \
    PCB_memcpy(str->data + position, cstr, len*sizeof(*str->data)); \
    str->data[str->length += len] = '\0'; \
    return true; \
}
PCB__Str_insert_cstr(PCB_String,    char)       //PCB_String_insert_cstr()
PCB__Str_insert_cstr(PCB_WString,   wchar_t)    //PCB_WString_insert_cstr()
PCB__Str_insert_cstr(PCB_U8String,  PCB_char8)  //PCB_U8String_insert_cstr()
PCB__Str_insert_cstr(PCB_U16String, PCB_char16) //PCB_U16String_insert_cstr()
PCB__Str_insert_cstr(PCB_U32String, PCB_char32) //PCB_U32String_insert_cstr()
#undef PCB__Str_insert_cstr

#define PCB__Str_insert_cstrs(Type, svType, charType) \
PCB_ssize_t Type##_insert_cstrs( \
    Type* PCB_restrict str, svType cstrs, size_t position \
) { \
    PCB_CHECK_SELF(str, -1); \
    PCB_CHECK(position > str->length, -1); \
    if(PCB_Vec_isEmpty(&cstrs)) return 0; \
\
    size_t cstrsLength = 0; \
    PCB_Vec_forEach_it(&cstrs, it, const charType* const) { \
        if(*it == NULL) continue; \
        if((uintptr_t)str->data <= (uintptr_t)*it && \
           (uintptr_t)*it <= (uintptr_t)(str->data + str->length)) continue; \
        cstrsLength += PCB__strlen_##charType(*it); \
        if(cstrsLength + str->length > (SIZE_MAX/2) / sizeof(*str->data)) return -1; \
    } \
    if(cstrsLength == 0) return 0; \
\
    if(!Type##_reserve(str, cstrsLength)) return -1; \
    PCB_memmove( \
        str->data + position + cstrsLength, \
        str->data + position, \
        (str->length - position)*sizeof(*str->data) \
    ); \
\
    charType* cursor = str->data + position; \
    PCB_ssize_t appended = 0; \
    PCB_Vec_forEach_it(&cstrs, it, const charType* const) { \
        if(*it == NULL) continue; \
        if((uintptr_t)str->data <= (uintptr_t)*it && \
           (uintptr_t)*it <= (uintptr_t)(str->data + str->length)) continue; \
        size_t l = PCB__strlen_##charType(*it); \
        PCB_memcpy(cursor, *it, l * sizeof(*str->data)); \
        cursor += l; ++appended; \
    } \
    str->data[str->length += cstrsLength] = '\0'; \
    return appended; \
}
PCB__Str_insert_cstrs(PCB_String,    PCB_CStringsView,    char)       //PCB_String_insert_cstrs()
PCB__Str_insert_cstrs(PCB_WString,   PCB_WCStringsView,   wchar_t)    //PCB_WString_insert_cstrs()
PCB__Str_insert_cstrs(PCB_U8String,  PCB_U8CStringsView,  PCB_char8)  //PCB_U8String_insert_cstrs()
PCB__Str_insert_cstrs(PCB_U16String, PCB_U16CStringsView, PCB_char16) //PCB_U16String_insert_cstrs()
PCB__Str_insert_cstrs(PCB_U32String, PCB_U32CStringsView, PCB_char32) //PCB_U32String_insert_cstrs()
#undef PCB__Str_insert_cstrs

#define PCB__Str_insert_cstr_v(Type, charType) \
PCB_ssize_t Type##_insert_cstr_v( \
    Type* PCB_restrict str, size_t position, ... \
) { \
    PCB_CHECK_SELF(str, -1); \
    va_list args; \
    size_t argsLength = 0; \
    va_start(args, position); \
    PCB_VA_forEach_until(args, const charType*, NULL, arg) { \
        if((uintptr_t)str->data <= (uintptr_t)arg && \
           (uintptr_t)arg <= (uintptr_t)(str->data + str->length)) continue; \
        argsLength += PCB__strlen_##charType(arg); \
        if(argsLength + str->length > SIZE_MAX/2/sizeof(*str->data)) return -1; \
    } \
    va_end(args); \
    if(argsLength == 0) return 0; \
\
    if(!Type##_reserve(str, argsLength)) return -1; \
    PCB_memmove( \
        str->data + position + argsLength, \
        str->data + position, \
        (str->length - position)*sizeof(*str->data) \
    ); \
\
    PCB_ssize_t inserted = 0; \
    charType* cursor = str->data + position; \
    va_start(args, position); \
    PCB_VA_forEach_until(args, const charType*, NULL, arg) { \
        if((uintptr_t)str->data <= (uintptr_t)arg && \
           (uintptr_t)arg <= (uintptr_t)(str->data + str->length)) continue; \
        size_t l = PCB__strlen_##charType(arg); \
        PCB_memcpy(cursor, arg, l*sizeof(*str->data)); \
        cursor += l; ++inserted; \
    } \
    va_end(args); \
    str->data[str->length += argsLength] = '\0'; \
    return inserted; \
}
PCB__Str_insert_cstr_v(PCB_String,    char)       //PCB_String_insert_cstr_v()
PCB__Str_insert_cstr_v(PCB_WString,   wchar_t)    //PCB_WString_insert_cstr_v()
PCB__Str_insert_cstr_v(PCB_U8String,  PCB_char8)  //PCB_U8String_insert_cstr_v()
PCB__Str_insert_cstr_v(PCB_U16String, PCB_char16) //PCB_U16String_insert_cstr_v()
PCB__Str_insert_cstr_v(PCB_U32String, PCB_char32) //PCB_U32String_insert_cstr_v()
#undef PCB__Str_insert_cstr_v

#define PCB__Str_insert_chars(Type, charType) \
bool Type##_insert_chars( \
    Type* PCB_restrict str, const charType c, \
    size_t howManyTimes, size_t position \
) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(position > str->length, false); PCB_CHECK(c == '\0', false); \
    if(howManyTimes == 0) return true; \
    if(!Type##_reserve(str, howManyTimes)) return false; \
    PCB_memmove( \
        str->data + position + howManyTimes, \
        str->data + position, \
        (str->length - position)*sizeof(*str->data) \
    ); \
    size_t n = howManyTimes; \
    for(charType* cursor = str->data + position; n > 0; *cursor++ = c, --n) {} \
    str->data[str->length += howManyTimes] = '\0'; \
    return true; \
}
PCB__Str_insert_chars(PCB_String,    char)       //PCB_String_insert_chars()
PCB__Str_insert_chars(PCB_WString,   wchar_t)    //PCB_WString_insert_chars()
PCB__Str_insert_chars(PCB_U8String,  PCB_char8)  //PCB_U8String_insert_chars()
PCB__Str_insert_chars(PCB_U16String, PCB_char16) //PCB_U16String_insert_chars()
PCB__Str_insert_chars(PCB_U32String, PCB_char32) //PCB_U32String_insert_chars()
#undef PCB__Str_insert_chars

bool PCB_String_insertf(
    PCB_String* PCB_restrict str, const char* PCB_maybe_restrict fmt,
    size_t position, ...
) {
#ifdef PCB_HAS_STDIO_H
    va_list args;
    va_start(args, position);
    bool result = PCB_String_insertfv(str, fmt, position, args);
    va_end(args);
    return result;
#else
    (void)str; (void)fmt; (void)position;
    return false;
#endif //PCB_HAS_STDIO_H
}

bool PCB_String_insertfv(
    PCB_String* PCB_restrict str, const char* PCB_maybe_restrict fmt,
    size_t position, va_list ap
) {
#ifdef PCB_HAS_STDIO_H
    PCB_CHECK_SELF(str, false);
    PCB_CHECK(position > str->length, false);
    PCB_CHECK((uintptr_t)str->data <= (uintptr_t)fmt &&
              (uintptr_t)fmt <= (uintptr_t)(str->data + str->length), false);

    va_list args;
    va_copy(args, ap);
    const size_t req = (unsigned int)PCB_vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    if(req == 0) return true;
    if(!PCB_String_reserve(str, req)) return false;
    //PCB_vsnprintf will override the last character with '\0', so we need to save it
    char overridden = str->data[position]; //"aaaxbb"
    PCB_memmove(
        str->data + position + req,
        str->data + position,
        str->length - position
    ); //"aaa---xbb"

    va_copy(args, ap);
    PCB_vsnprintf(str->data + position, req + 1, fmt, args); //"aaaccc0bb"
    va_end(args);

    str->data[position + req] = overridden; //"aaacccxbb"
    str->data[str->length += req] = '\0';
    return true;
#else
    (void)str; (void)fmt; (void)position; (void)ap;
    return false;
#endif //PCB_HAS_STDIO_H
}

#define PCB__Str_insert_codepoint(Type, bits) \
bool Type##_insert_codepoint( \
    Type* PCB_restrict str, uint32_t codepoint, size_t position \
) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(position > str->length, false); \
    PCB_CHECK(!PCB_IsValidUnicode(codepoint), false); \
    uint8_t l = PCB_GetUTF##bits##Length_unchecked(codepoint); \
\
    if(!Type##_reserve(str, l)) return false; \
    PCB_memmove( \
        str->data + position + l, \
        str->data + position, \
        (str->length - position)*sizeof(*str->data) \
    ); \
\
    PCB_StoreUTF##bits##Codepoint((PCB_char##bits*)str->data + position, codepoint); \
    str->data[str->length += l] = '\0'; \
    return true; \
}
PCB__Str_insert_codepoint(PCB_String,     8) //PCB_String_insert_codepoint()
PCB__Str_insert_codepoint(PCB_U8String,   8) //PCB_U8String_insert_codepoint()
PCB__Str_insert_codepoint(PCB_U16String, 16) //PCB_U16String_insert_codepoint()
PCB__Str_insert_codepoint(PCB_U32String, 32) //PCB_U32String_insert_codepoint()
#undef PCB__Str_insert_codepoint

bool PCB_WString_insert_codepoint(
    PCB_WString* PCB_restrict str, uint32_t codepoint, size_t position
) {
    PCB_CHECK_SELF(str, false);
    PCB_CHECK(position > str->length, false);
    PCB_CHECK(!PCB_IsValidUnicode(codepoint), false);
#if PCB_PLATFORM_WINDOWS
    uint8_t l = PCB_GetUTF16Length_unchecked(codepoint);
#else
    uint8_t l = PCB_GetUTF32Length_unchecked(codepoint);
#endif //Windows being defective...

    if(!PCB_WString_reserve(str, l)) return false;
    PCB_memmove(
        str->data + position + l,
        str->data + position,
        (str->length - position)*sizeof(*str->data)
    );

#if PCB_PLATFORM_WINDOWS
    PCB_StoreUTF16Codepoint((PCB_char16*)str->data + position, codepoint);
#else
    PCB_StoreUTF32Codepoint((PCB_char32*)str->data + position, codepoint);
#endif //Windows being defective...
    str->data[str->length += l] = '\0';
    return true;
}

PCB_ssize_t PCB_String_insert_codepoints(
    PCB_String* PCB_restrict str, PCB_U32StringView codepoints, size_t position
) {
    PCB_CHECK_SELF(str, -1);
    PCB_CHECK(position > str->length, -1);
    if(PCB_Vec_isEmpty(&codepoints)) return 0;
    size_t neededLen = 0;
    PCB_Vec_forEach_it(&codepoints, c, const PCB_char32) {
        neededLen += (size_t)PCB_GetUTF8Length(*c);
        if(neededLen + str->length > SIZE_MAX/2) return -1;
    }
    if(neededLen == 0) return 0;
    if(!PCB_String_reserve(str, neededLen)) return 0;
    PCB_memmove(str->data + position + neededLen, str->data + position, str->length - position);

    PCB_char8* cursor = (PCB_char8*)str->data + str->length;
    PCB_ssize_t inserted = 0;
    PCB_Vec_forEach_it(&codepoints, c, const PCB_char32) {
        if(!PCB_IsValidUnicode(*c)) continue;
        cursor = PCB_StoreUTF8Codepoint(cursor, *c);
        ++inserted;
    }
    str->data[str->length += neededLen] = '\0';
    return inserted;
}

#define PCB__Str_replace_range(Type, svType, charType) \
bool Type##_replace_range( \
    Type* PCB_restrict str, size_t start, size_t length, svType other \
) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(start >= str->length, false); \
    PCB_CHECK(start + length > str->length, false); \
    if(PCB_String_isEmpty(&other)) return Type##_remove_range(str, start, length); \
    PCB_CHECK((uintptr_t)str->data <= (uintptr_t)other.data && \
              (uintptr_t)other.data <= (uintptr_t)(str->data + str->length), false); \
    const size_t after = start + length; \
    const size_t bytes_to_move = (str->length - after)*sizeof(*str->data); \
    if(other.length > length) { \
        const size_t diff = other.length - length; \
        if(!Type##_reserve(str, diff)) return false; \
        PCB_memmove(str->data + after + diff, str->data + after, bytes_to_move); \
        PCB_memcpy(str->data + start, other.data, other.length*sizeof(*str->data)); \
        str->data[str->length += diff] = '\0'; \
    } else if(other.length < length) { \
        const size_t diff = length - other.length; \
        PCB_memcpy(str->data + start, other.data, other.length*sizeof(*str->data)); \
        PCB_memmove(str->data + after - diff, str->data + after, bytes_to_move); \
        str->data[str->length -= diff] = '\0'; \
    } else { \
        PCB_memcpy(str->data + start, other.data, length*sizeof(*str->data)); \
    } \
    return true; \
}
PCB__Str_replace_range(PCB_String,    PCB_StringView,    char)       //PCB_String_replace_range()
PCB__Str_replace_range(PCB_WString,   PCB_WStringView,   wchar_t)    //PCB_WString_replace_range()
PCB__Str_replace_range(PCB_U8String,  PCB_U8StringView,  PCB_char8)  //PCB_U8String_replace_range()
PCB__Str_replace_range(PCB_U16String, PCB_U16StringView, PCB_char16) //PCB_U16String_replace_range()
PCB__Str_replace_range(PCB_U32String, PCB_U32StringView, PCB_char32) //PCB_U32String_replace_range()
#undef PCB__Str_replace_range

#define PCB__Str_replace_range_chars(Type, charType) \
bool Type##_replace_range_chars( \
    Type* PCB_restrict str, size_t start, size_t length, charType c \
) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(start >= str->length, false); \
    PCB_CHECK(start + length > str->length, false); \
    PCB_CHECK(c == '\0', false); \
    for(charType* cursor = str->data + start; length > 0; *cursor++ = c, --length) {} \
    return true; \
}
PCB__Str_replace_range_chars(PCB_String,    char)       //PCB_String_replace_range_chars()
PCB__Str_replace_range_chars(PCB_WString,   wchar_t)    //PCB_WString_replace_range_chars()
PCB__Str_replace_range_chars(PCB_U8String,  PCB_char8)  //PCB_U8String_replace_range_chars()
PCB__Str_replace_range_chars(PCB_U16String, PCB_char16) //PCB_U16String_replace_range_chars()
PCB__Str_replace_range_chars(PCB_U32String, PCB_char32) //PCB_U32String_replace_range_chars()
#undef PCB__Str_replace_range_chars

#define PCB__Str_remove_range(Type) \
bool Type##_remove_range(Type* PCB_restrict str, size_t start, size_t length) { \
    PCB_CHECK_SELF(str, false); \
    PCB_CHECK(start >= str->length, false); \
    PCB_CHECK(start + length > str->length, false); \
    if(length == 0) return true; /* would cause a redundant memmove */ \
    PCB_memmove( \
        str->data + start, \
        str->data + start + length, \
        (str->length - (start + length) + 1 /*'\0'*/)*sizeof(*str->data) \
    ); \
    str->length -= length; return true; \
}
PCB__Str_remove_range(PCB_String)    //PCB_String_remove_range()
PCB__Str_remove_range(PCB_WString)   //PCB_WString_remove_range()
PCB__Str_remove_range(PCB_U8String)  //PCB_U8String_remove_range()
PCB__Str_remove_range(PCB_U16String) //PCB_U16String_remove_range()
PCB__Str_remove_range(PCB_U32String) //PCB_U32String_remove_range()
#undef PCB__Str_remove_range

#define PCB__Str_setSuffix_char(Type, charType) \
bool Type##_setSuffix_char(Type* PCB_restrict str, const charType c) { \
    PCB_CHECK_SELF(str, false); \
    if(str->capacity == 0 && !Type##_reserve(str, 1)) return false; \
    if(str->length == 0) { \
        str->data[0] = c; str->data[++str->length] = '\0'; \
        return true; \
    } \
    if(str->data[str->length - 1] != c) { \
        if(!Type##_reserve(str, 1)) return false; \
        str->data[str->length] = c; str->data[++str->length] = '\0'; \
    } \
    return true; \
}
PCB__Str_setSuffix_char(PCB_String,    char)       //PCB_String_setSuffix_char()
PCB__Str_setSuffix_char(PCB_WString,   wchar_t)    //PCB_WString_setSuffix_char()
PCB__Str_setSuffix_char(PCB_U8String,  PCB_char8)  //PCB_U8String_setSuffix_char()
PCB__Str_setSuffix_char(PCB_U16String, PCB_char16) //PCB_U16String_setSuffix_char()
PCB__Str_setSuffix_char(PCB_U32String, PCB_char32) //PCB_U32String_setSuffix_char()
#undef PCB__Str_setSuffix_char

#define PCB__Str_truncate_until_char(Type, charType) \
bool Type##_truncate_until_char(Type* PCB_restrict str, const charType c) { \
    PCB_CHECK_SELF(str, false); \
    if(PCB_String_isEmpty(str)) return true; \
    if(str->data[str->length - 1] == c) return true; \
    const charType* cursor = str->data + str->length - 1; \
    while(cursor != str->data && *cursor != c) { --cursor; } \
    if(cursor == str->data) { \
        if(*cursor != c) return false; \
        str->data[str->length = 1] = '\0'; \
        return true; \
    } \
    const size_t newLength = (size_t)(cursor + 1 - str->data); \
    str->data[str->length = newLength] = '\0'; \
    return true; \
}
PCB__Str_truncate_until_char(PCB_String,    char)       //PCB_String_truncate_until_char()
PCB__Str_truncate_until_char(PCB_WString,   wchar_t)    //PCB_WString_truncate_until_char()
PCB__Str_truncate_until_char(PCB_U8String,  PCB_char8)  //PCB_U8String_truncate_until_char()
PCB__Str_truncate_until_char(PCB_U16String, PCB_char16) //PCB_U16String_truncate_until_char()
PCB__Str_truncate_until_char(PCB_U32String, PCB_char32) //PCB_U32String_truncate_until_char()
#undef PCB__Str_truncate_until_char

#define PCB__Str_clone(Type) \
Type Type##_clone(const Type* PCB_restrict str) { \
    Type s = PCB_ZEROED; Type##_append(&s, str); return s; \
}
PCB__Str_clone(PCB_String)    //PCB_String_clone()
PCB__Str_clone(PCB_WString)   //PCB_WString_clone()
PCB__Str_clone(PCB_U8String)  //PCB_U8String_clone()
PCB__Str_clone(PCB_U16String) //PCB_U16String_clone()
PCB__Str_clone(PCB_U32String) //PCB_U32String_clone()
#undef PCB__Str_clone

int PCB_String_compare(const PCB_String* a, const PCB_String* b) {
    PCB_CHECK_SELF(a, 0); PCB_CHECK_SELF(b, 0);
    // if(a->data == NULL && b->data == NULL) return 0;
    // else if(a->data == NULL) return 1;
    // else if(b->data == NULL) return -1;
    if(a->data == NULL) return b->data != NULL;
    else if(b->data == NULL) return -1;
    return a->length == b->length
        ? PCB_memcmp(a->data, b->data, a->length)
        : PCB_strcmp(a->data, b->data);
}

int PCB_String_compare_ci(const PCB_String* a, const PCB_String* b) {
    PCB_CHECK_SELF(a, 0); PCB_CHECK_SELF(b, 0);
    if(a->data == NULL) return b->data != NULL;
    else if(b->data == NULL) return -1;
    return PCB_strncasecmp(a->data, b->data, a->length);
}

int PCB_String_compare_cstr(
    const PCB_String* PCB_restrict a, const char* PCB_restrict b
) {
    PCB_CHECK_SELF(a, 0); PCB_CHECK_SELF(b, 0);
    if(a->data == NULL) return 1;
    // if(a->data == NULL) return b != NULL;
    // else if(b == NULL) return -1;
    return PCB_strcmp(a->data, b);
}

int PCB_String_compare_cstr_ci(
    const PCB_String* PCB_restrict a, const char* PCB_restrict b
) {
    PCB_CHECK_SELF(a, 0); PCB_CHECK_SELF(b, 0);
    if(a->data == NULL) return 1;
    // if(a->data == NULL) return b != NULL;
    // else if(b == NULL) return -1;
    return PCB_strncasecmp(a->data, b, a->length);
}

#define PCB__Str_eq(Type) \
bool Type##_eq(const Type* a, const Type* b) { \
    PCB_CHECK_SELF(a, false); PCB_CHECK_SELF(b, false); \
    if(a->data == NULL || b->data == NULL) return false; \
    if(a->length != b->length) return false; \
    return PCB_memcmp(a->data, b->data, a->length*sizeof(*a->data)) == 0; \
}
PCB__Str_eq(PCB_String)    //PCB_String_eq()
PCB__Str_eq(PCB_WString)   //PCB_WString_eq()
PCB__Str_eq(PCB_U8String)  //PCB_U8String_eq()
PCB__Str_eq(PCB_U16String) //PCB_U16String_eq()
PCB__Str_eq(PCB_U32String) //PCB_U32String_eq()
#undef PCB__Str_eq

#define PCB__Str_startsWith(Type, svType) \
bool Type##_startsWith(const Type* str, const Type* other) { \
    PCB_CHECK_NULL(other, false); \
    if(str == other) return true; \
    return svType##_startsWith(PCB_View_Vec_A_T(str, svType), PCB_View_Vec_A_T(other, svType)); \
}
PCB__Str_startsWith(PCB_String,    PCB_StringView)    //PCB_String_startsWith()
PCB__Str_startsWith(PCB_WString,   PCB_WStringView)   //PCB_WString_startsWith()
PCB__Str_startsWith(PCB_U8String,  PCB_U8StringView)  //PCB_U8String_startsWith()
PCB__Str_startsWith(PCB_U16String, PCB_U16StringView) //PCB_U16String_startsWith()
PCB__Str_startsWith(PCB_U32String, PCB_U32StringView) //PCB_U32String_startsWith()
#undef PCB__Str_startsWith

#define PCB__Str_startsWith_cstr(Type, charType) \
bool Type##_startsWith_cstr( \
    const Type* PCB_restrict str, const charType* PCB_restrict other \
) { \
    PCB_CHECK_SELF(str, false); \
    return Type##View_startsWith_cstr(PCB_View_Vec_A_T(str, Type##View), other); \
}
PCB__Str_startsWith_cstr(PCB_String,    char)       //PCB_String_startsWith_cstr()
PCB__Str_startsWith_cstr(PCB_WString,   wchar_t)    //PCB_WString_startsWith_cstr()
PCB__Str_startsWith_cstr(PCB_U8String,  PCB_char8)  //PCB_U8String_startsWith_cstr()
PCB__Str_startsWith_cstr(PCB_U16String, PCB_char16) //PCB_U16String_startsWith_cstr()
PCB__Str_startsWith_cstr(PCB_U32String, PCB_char32) //PCB_U32String_startsWith_cstr()
#undef PCB__Str_startsWith_cstr

#define PCB__Str_endsWith(Type, svType) \
bool Type##_endsWith(const Type* str, const Type* other) { \
    PCB_CHECK_NULL(other, false); \
    if(str == other) return true; \
    return svType##_endsWith(PCB_View_Vec_A_T(str, svType), PCB_View_Vec_A_T(other, svType)); \
}
PCB__Str_endsWith(PCB_String,    PCB_StringView)    //PCB_String_endsWith()
PCB__Str_endsWith(PCB_WString,   PCB_WStringView)   //PCB_WString_endsWith()
PCB__Str_endsWith(PCB_U8String,  PCB_U8StringView)  //PCB_U8String_endsWith()
PCB__Str_endsWith(PCB_U16String, PCB_U16StringView) //PCB_U16String_endsWith()
PCB__Str_endsWith(PCB_U32String, PCB_U32StringView) //PCB_U32String_endsWith()
#undef PCB__Str_endsWith

#define PCB__Str_endsWith_cstr(Type, charType) \
bool Type##_endsWith_cstr( \
    const Type* PCB_restrict str, const charType* PCB_restrict other \
) { \
    PCB_CHECK_SELF(str, false); \
    return Type##View_endsWith_cstr(PCB_View_Vec_A_T(str, Type##View), other); \
}
PCB__Str_endsWith_cstr(PCB_String,    char)       //PCB_String_endsWith_cstr()
PCB__Str_endsWith_cstr(PCB_WString,   wchar_t)    //PCB_WString_endsWith_cstr()
PCB__Str_endsWith_cstr(PCB_U8String,  PCB_char8)  //PCB_U8String_endsWith_cstr()
PCB__Str_endsWith_cstr(PCB_U16String, PCB_char16) //PCB_U16String_endsWith_cstr()
PCB__Str_endsWith_cstr(PCB_U32String, PCB_char32) //PCB_U32String_endsWith_cstr()
#undef PCB__Str_endsWith_cstr

#define PCB__Str_startsWith_sv(Type, svType) \
bool Type##_startsWith_sv( \
    const Type* PCB_restrict str, svType other \
) { \
    PCB_CHECK_SELF(str, false); \
    return svType##_startsWith(PCB_View_Vec_A_T(str, svType), other); \
}
PCB__Str_startsWith_sv(PCB_String,    PCB_StringView)    //PCB_String_startsWith_sv()
PCB__Str_startsWith_sv(PCB_WString,   PCB_WStringView)   //PCB_WString_startsWith_sv()
PCB__Str_startsWith_sv(PCB_U8String,  PCB_U8StringView)  //PCB_U8String_startsWith_sv()
PCB__Str_startsWith_sv(PCB_U16String, PCB_U16StringView) //PCB_U16String_startsWith_sv()
PCB__Str_startsWith_sv(PCB_U32String, PCB_U32StringView) //PCB_U32String_startsWith_sv()
#undef PCB__Str_startsWith_sv

#define PCB__Str_endsWith_sv(Type, svType) \
bool Type##_endsWith_sv( \
    const Type* PCB_restrict str, svType other \
) { \
    PCB_CHECK_SELF(str, false); \
    return svType##_endsWith(PCB_View_Vec_A_T(str, svType), other); \
}
PCB__Str_endsWith_sv(PCB_String,    PCB_StringView)    //PCB_String_endsWith_sv()
PCB__Str_endsWith_sv(PCB_WString,   PCB_WStringView)   //PCB_WString_endsWith_sv()
PCB__Str_endsWith_sv(PCB_U8String,  PCB_U8StringView)  //PCB_U8String_endsWith_sv()
PCB__Str_endsWith_sv(PCB_U16String, PCB_U16StringView) //PCB_U16String_endsWith_sv()
PCB__Str_endsWith_sv(PCB_U32String, PCB_U32StringView) //PCB_U32String_endsWith_sv()
#undef PCB__Str_endsWith_sv

void PCB_String_toUpperCase(PCB_String* PCB_restrict str) {
    PCB_CHECK_SELF(str,);
    for(size_t i = 0; i < str->length; i++) {
        if(str->data[i] >= 'a' && str->data[i] <= 'z') {
            str->data[i] -= 'a' - 'A';
        }
    }
}

void PCB_String_toLowerCase(PCB_String* PCB_restrict str) {
    PCB_CHECK_SELF(str,);
    for(size_t i = 0; i < str->length; i++) {
        if(str->data[i] >= 'A' && str->data[i] <= 'Z') {
            str->data[i] += 'a' - 'A';
        }
    }
}

PCB_String PCB_String_toUpperCase_copy(const PCB_String* PCB_restrict str) {
    PCB_CHECK_SELF(str, PCB_ZEROED_T(PCB_String));
    PCB_String copy = PCB_String_clone(str);
    PCB_String_toUpperCase(&copy);
    return copy;
}

PCB_String PCB_String_toLowerCase_copy(const PCB_String* PCB_restrict str) {
    PCB_CHECK_SELF(str, PCB_ZEROED_T(PCB_String));
    PCB_String copy = PCB_String_clone(str);
    PCB_String_toLowerCase(&copy);
    return copy;
}

#define PCB__Str_pop(Type, charType) \
charType Type##_pop(Type* PCB_restrict str) { \
    PCB_CHECK_SELF(str, 0x15); /*NAK, as if "Why are you passing NULL here? I'm disappointed."*/ \
    if(str->length == 0) return '\0'; \
    charType c = str->data[str->length - 1]; \
    str->data[--str->length] = '\0'; \
    return c; \
}
PCB__Str_pop(PCB_String,    char)       //PCB_String_pop()
PCB__Str_pop(PCB_WString,   wchar_t)    //PCB_WString_pop()
PCB__Str_pop(PCB_U8String,  PCB_char8)  //PCB_U8String_pop()
PCB__Str_pop(PCB_U16String, PCB_char16) //PCB_U16String_pop()
PCB__Str_pop(PCB_U32String, PCB_char32) //PCB_U32String_pop()
#undef PCB__Str_pop

#define PCB__Str_pop_many(Type, charType) \
size_t Type##_pop_many( \
    Type* PCB_restrict str, size_t howMany, charType* PCB_restrict out \
) { \
    PCB_CHECK_SELF(str, 0); \
    if(howMany == 0) return 0; \
    if(PCB_String_isEmpty(str)) return 0; \
    if(howMany > str->length) howMany = str->length; \
    if(out != NULL) { \
        PCB_CHECK((uintptr_t)str->data <= (uintptr_t)out && \
                  (uintptr_t)out <= (uintptr_t)(str->data + str->length), 0); \
        PCB_memcpy(out, str->data + str->length - howMany, howMany*sizeof(*str->data)); \
    } \
    str->data[str->length -= howMany] = '\0'; \
    return howMany; \
}
PCB__Str_pop_many(PCB_String,    char)       //PCB_String_pop_many()
PCB__Str_pop_many(PCB_WString,   wchar_t)    //PCB_WString_pop_many()
PCB__Str_pop_many(PCB_U8String,  PCB_char8)  //PCB_U8String_pop_many()
PCB__Str_pop_many(PCB_U16String, PCB_char16) //PCB_U16String_pop_many()
PCB__Str_pop_many(PCB_U32String, PCB_char32) //PCB_U32String_pop_many()
#undef PCB__Str_pop_many

size_t PCB_String_removeSuffix(PCB_String* str, const PCB_String* other) {
    PCB_CHECK_SELF(str, 0);
    PCB_CHECK_NULL(other, 0);
    if(PCB_String_endsWith(str, other))
        str->data[str->length -= other->length] = '\0';
    return str->length;
}

void PCB_String_trim_left(PCB_String* PCB_restrict str) {
    PCB_CHECK_SELF(str,);
    if(PCB_String_isEmpty(str)) return;
    const char* cursor = str->data;
    while(PCB_isspace(*cursor)) ++cursor;
    size_t firstNonWsp = (size_t)(cursor - str->data);
    if(firstNonWsp == 0) return; //redundant memmove
    PCB_memmove(
        str->data,
        str->data + firstNonWsp,
        str->length - firstNonWsp + 1 //'\0'
    );
    str->length -= firstNonWsp;
}

void PCB_String_trim_right(PCB_String* PCB_restrict str) {
    PCB_CHECK_SELF(str,);
    if(PCB_String_isEmpty(str)) return;
    const char* cursor = str->data + str->length - 1;
    while((cursor - str->data) >= 0 && PCB_isspace(*cursor)) --cursor;
    size_t newLen = (size_t)(cursor + 1 - str->data);
    str->data[str->length = newLen] = '\0';
}

PCB_String PCB_String_from_StringView(PCB_StringView sv) {
    PCB_String s = PCB_ZEROED;
    PCB_String_append_sv(&s, sv); //it this fails, `s` will stil be zeroed
    return s;
}

PCB_String PCB_String_from_CStrings(
    const PCB_CStrings* PCB_restrict cstrs,
    const char* PCB_restrict delimiter
) {
    PCB_String str = PCB_ZEROED;
    PCB_CHECK_NULL(cstrs, str);
    PCB_CHECK_NULL(delimiter, str);
    if(PCB_Vec_isEmpty(cstrs)) return str;

    size_t totalLength = 0;
    for(size_t i = 0; i < cstrs->length; totalLength += PCB_strlen(cstrs->data[i++]));
    //delimiter isn't placed at the end                   v    '\0'
    totalLength += PCB_strlen(delimiter) * (cstrs->length - 1) + 1;
    size_t capacity = PCB_VEC_INITIAL_CAPACITY;
    while(capacity <= totalLength) capacity *= 2;

    str.data = (char*)PCB_realloc(NULL, capacity);
    if(str.data == NULL) return str;
    str.length = totalLength - 1; //we don't count the '\0'
    str.capacity = capacity;

    char* cursor = str.data;
    for(size_t i = 0; i < cstrs->length - 1; i++) {
        const char* current = cstrs->data[i];
        for(; *current; *cursor++ = *current++);  //this is cursed...
        for(current = delimiter; *current; *cursor++ = *current++);
    }

    for(const char* current = cstrs->data[cstrs->length - 1]; *current; *cursor++ = *current++);
    *cursor = '\0';
    return str;
}

#define PCB__SV_startsWith(svType) \
bool svType##_startsWith(svType sv, svType other) { \
    if(PCB_String_isEmpty(&sv) || PCB_String_isEmpty(&other)) return false; \
    if(other.length > sv.length) return false; \
    return !PCB_memcmp(sv.data, other.data, other.length*sizeof(*other.data)); \
}
PCB__SV_startsWith(PCB_StringView)    //PCB_StringView_startsWith()
PCB__SV_startsWith(PCB_WStringView)   //PCB_WStringView_startsWith()
PCB__SV_startsWith(PCB_U8StringView)  //PCB_U8StringView_startsWith()
PCB__SV_startsWith(PCB_U16StringView) //PCB_U16StringView_startsWith()
PCB__SV_startsWith(PCB_U32StringView) //PCB_U32StringView_startsWith()

#define PCB__SV_startsWith_cstr(svType, charType) \
bool svType##_startsWith_cstr( \
    const svType sv, const charType* PCB_restrict other \
) { \
    PCB_CHECK_NULL(other, false); \
\
    if(PCB_String_isEmpty(&sv)) return false; \
    const size_t len = PCB__strlen_##charType(other); \
    if(len > sv.length) return false; \
    return !PCB_memcmp(sv.data, other, len*sizeof(*other)); \
}
PCB__SV_startsWith_cstr(PCB_StringView, char)          //PCB_StringView_startsWith_cstr()
PCB__SV_startsWith_cstr(PCB_WStringView, wchar_t)      //PCB_WStringView_startsWith_cstr()
PCB__SV_startsWith_cstr(PCB_U8StringView, PCB_char8)   //PCB_U8StringView_startsWith_cstr()
PCB__SV_startsWith_cstr(PCB_U16StringView, PCB_char16) //PCB_U16StringView_startsWith_cstr()
PCB__SV_startsWith_cstr(PCB_U32StringView, PCB_char32) //PCB_U32StringView_startsWith_cstr()

#define PCB__SV_endsWith(svType) \
bool svType##_endsWith(svType sv, svType other) { \
    if(PCB_String_isEmpty(&sv) || PCB_String_isEmpty(&other)) return false; \
    if(other.length > sv.length) return false; \
    return !PCB_memcmp( \
        sv.data + sv.length - other.length, \
        other.data, other.length*sizeof(*other.data) \
    ); \
}
PCB__SV_endsWith(PCB_StringView)    //PCB_StringView_endsWith()
PCB__SV_endsWith(PCB_WStringView)   //PCB_WStringView_endsWith()
PCB__SV_endsWith(PCB_U8StringView)  //PCB_U8StringView_endsWith()
PCB__SV_endsWith(PCB_U16StringView) //PCB_U16StringView_endsWith()
PCB__SV_endsWith(PCB_U32StringView) //PCB_U32StringView_endsWith()

#define PCB__SV_endsWith_cstr(svType, charType) \
bool svType##_endsWith_cstr( \
    const svType sv, const charType* PCB_restrict other \
) { \
    PCB_CHECK_NULL(other, false); \
\
    if(PCB_String_isEmpty(&sv)) return false; \
    const size_t len = PCB__strlen_##charType(other); \
    if(len > sv.length) return false; \
    return !PCB_memcmp(sv.data + sv.length - len, other, len*sizeof(*other)); \
}
PCB__SV_endsWith_cstr(PCB_StringView, char)          //PCB_StringView_endsWith_cstr()
PCB__SV_endsWith_cstr(PCB_WStringView, wchar_t)      //PCB_WStringView_endsWith_cstr()
PCB__SV_endsWith_cstr(PCB_U8StringView, PCB_char8)   //PCB_U8StringView_endsWith_cstr()
PCB__SV_endsWith_cstr(PCB_U16StringView, PCB_char16) //PCB_U16StringView_endsWith_cstr()
PCB__SV_endsWith_cstr(PCB_U32StringView, PCB_char32) //PCB_U32StringView_endsWith_cstr()

PCB_StringView PCB_StringView_trim_left(PCB_StringView sv) {
    if(PCB_String_isEmpty(&sv)) return PCB_ZEROED_T(PCB_StringView);
    while(sv.length > 0 && PCB_isspace(*sv.data)) { ++sv.data; --sv.length; }
    return sv;
}

PCB_StringView PCB_StringView_trim_right(PCB_StringView sv) {
    if(PCB_String_isEmpty(&sv)) return PCB_ZEROED_T(PCB_StringView);
    while(sv.length > 0 && PCB_isspace(sv.data[sv.length-1])) { --sv.length; }
    return sv;
}

#if (PCB_COMPILER_GCC >= 40407 || PCB_COMPILER_CLANG >= 40000) || defined(PCB_HAS_SSE4_2)
#define PCB__HAS_VECTOR_SV
#endif //the last is an override for MSVC because, for some reason,
       //it doesn't define a macro for SSE4.2, but does for AVX and others

#ifdef PCB__HAS_VECTOR_SV
#if PCB_ARCH_x86_64 || PCB_ARCH_x86
//load leading bytes of `sv` to xmm, pad with zeros
static __m128i PCB__StringView_xmmz(PCB_StringView sv) PCB_Target_ISA("sse4.2");
//load leading bytes of `sv` to xmm, pad with repetitions from `sv`
static __m128i PCB__StringView_xmmr(PCB_StringView sv) PCB_Target_ISA("sse4.2");

static __m128i PCB__StringView_xmmz(PCB_StringView sv) {
    if(PCB_likely(sv.length >= 16)) return _mm_loadu_si128((const __m128i*)sv.data);
    uint8_t bytes[16] = PCB_ZEROED;
    for(size_t i = 0; i < sv.length; i++) bytes[i] = (uint8_t)sv.data[i];
    return _mm_loadu_si128((const __m128i*)bytes);
}

static __m128i PCB__StringView_xmmr(PCB_StringView sv) {
    if(PCB_likely(sv.length >= 16)) return _mm_loadu_si128((const __m128i*)sv.data);
    uint8_t bytes[16]; size_t i = 0;
    for(; i < sv.length; i++) bytes[i] = (uint8_t)sv.data[i];
    for(; i < 16;        i++) bytes[i] = (uint8_t)sv.data[0];
    return _mm_loadu_si128((const __m128i*)bytes);
}

//https://www.strchr.com/strcmp_and_strlen_using_sse_4.2 may help
//in understanding the pcmpXstrX instruction.

PCB_StringView PCB_StringView_substr_n_sse(
    PCB_StringView sv, const PCB_StringView sub, size_t n
) {
    PCB_CHECK(n == 0, PCB_ZEROED_T(PCB_StringView));
    if(PCB_String_isEmpty(&sv))  return PCB_ZEROED_T(PCB_StringView);
    if(PCB_String_isEmpty(&sub)) return PCB_ZEROED_T(PCB_StringView);
    if(sub.length > sv.length)   return PCB_ZEROED_T(PCB_StringView);
    if(sub.length <= 16) {
        //Here we are trying to find `sub` by finding either a partial
        //or full match. In the former `sv` is realigned to check for a full match.
        //This path is noticeably faster because `sub` is loaded once,
        //which eliminates cache misses when L1/L2 get full of stuff from `sv`.
        const __m128i needle = PCB__StringView_xmmz(sub);
        while(sv.length > 16) {
            const unsigned int i = (unsigned int)_mm_cmpistri(
                needle, _mm_loadu_si128((const __m128i*)sv.data),
                (2) | (3 << 2) //Intel's Software Optimization manual, Section 4.1, imm8
            );
            //Not found. This is a hot branch.
            if(PCB_likely(i == 16)) {
                sv.data += 16; sv.length -= 16;
                continue;
            }
            if(i + sub.length > 16) { //partial match
                sv.data += i; sv.length -= i;
            } else {
                if(--n == 0) return PCB_StringView_from_parts(sv.data + i, sv.length - i);
                sv.data += i + sub.length; sv.length -= i + sub.length;
            }
        }
        while(true) {
            const unsigned int i = (unsigned int)_mm_cmpestri(
                needle,                   (int)(unsigned int)sub.length,
                PCB__StringView_xmmz(sv), (int)(unsigned int)sv.length,
                (2) | (3 << 2)
            );
            if(i + sub.length > 16) { //partial match or not found
                return PCB_ZEROED_T(PCB_StringView);
            } else {
                if(--n == 0) return PCB_StringView_from_parts(sv.data + i, sv.length - i);
                sv.data += i + sub.length; sv.length -= i + sub.length;
            }
        }
        PCB_Unreachable;
    }
    //Here we are trying to find `sub` by:
    //(1) finding a partial match for its first 16 bytes,
    //(2) skipping the offset,
    //(3) finding full matches until `s` is empty.
    //If after (2) there isn't a full match then there's no match and we
    //forward `sv` by 16 bytes.
    //This path would be faster if pcmpIstri was used, but I'm too lazy to rewrite this again.
    PCB_StringView s = sub, in = sv;
    while(true) {
        size_t L = s.length <= 16 ? s.length : 16;
        const unsigned int i = (unsigned int)_mm_cmpestri(
            PCB__StringView_xmmz(s),  (int)(unsigned int)L,
            PCB__StringView_xmmz(in), (int)(unsigned int)in.length,
            (2) | (3 << 2)
        );
        if(PCB_likely(i == 16)) goto not_found;
        if(i != 0) { //partial match
            if(in.length == sv.length) { //skip so we'll get full matches
                in.data += i; in.length -= i;
                continue;
            } else goto not_found;
        }
        if(s.length > 16) { //continue matching
            if(in.length <= 16) return PCB_ZEROED_T(PCB_StringView);
             s.data += 16;  s.length -= 16;
            in.data += 16; in.length -= 16;
            continue;
        }
        if(--n == 0) {
            //offset by the partial match at the start, if any
            const unsigned int j = (unsigned int)_mm_cmpestri(
                _mm_loadu_si128((const __m128i*)sub.data), (int)(unsigned int)sub.length,
                _mm_loadu_si128((const __m128i*) sv.data), (int)(unsigned int)sv.length,
                (2) | (3 << 2)
            );
            return PCB_StringView_from_parts(sv.data + j, sv.length - j);
        }
        in.data += s.length; in.length -= s.length;
        sv = in; s = sub; continue;
    not_found:
        if(sv.length < sub.length) return PCB_ZEROED_T(PCB_StringView);
        sv.data += 16; sv.length -= 16;
        in = sv; s = sub;
    }
    PCB_Unreachable;
}

//Originally it seemed like using more registers is beneficial, so this was
//made to use as many as feasible. After some testing it turned out that
//the compiler puts `bytes` into the stack, negating such gains.
//Notably, a variant with 1 register IS much faster.
//I'm too lazy to refactor this back into a normal function, so it'll stay for now.
#define PCB__StringView_findCharFrom_n_sse(regs) \
static PCB_StringView PCB__StringView_findCharFrom_n_sse_##regs(PCB_StringView sv, const PCB_StringView set, size_t n) PCB_Target_ISA("sse4.2"); \
static PCB_StringView PCB__StringView_findCharFrom_n_sse_##regs(PCB_StringView sv, const PCB_StringView set, size_t n) { \
    __m128i bytes[regs]; \
    PCB_StringView s = set; \
    for(size_t reg = 0; reg < regs; reg++) { \
        bytes[reg] = PCB__StringView_xmmr(s); \
        s.data += 16; s.length -= 16; \
    } \
    while(true) { \
        const __m128i in = PCB__StringView_xmmz(sv); \
        unsigned int i = 17; \
        for(size_t reg = 0; reg < regs; reg++) { \
            const unsigned int j = (unsigned int)_mm_cmpestri( \
                bytes[reg], (int)(unsigned int)(set.length-reg*16), \
                in,         (int)(unsigned int)sv.length, \
                (2) | (0 << 2) \
            ); \
            if(j < i) i = j; \
        } \
        if(i == 16) { /*not found*/ \
            if(sv.length <= 16) return PCB_ZEROED_T(PCB_StringView); \
            sv.data += 16; sv.length -= 16; \
        } else { \
            sv.data += i; sv.length -= i; \
            if(--n == 0) return sv; \
            sv.data += 1; sv.length -= 1; \
        } \
    } \
    PCB_Unreachable; \
}
PCB__StringView_findCharFrom_n_sse( 1)
#undef PCB__StringView_findCharFrom_n_sse

PCB_StringView PCB_StringView_findCharFrom_n_sse(
    PCB_StringView sv, const PCB_StringView accept, size_t n
) {
    PCB_CHECK(n == 0, PCB_ZEROED_T(PCB_StringView));
    if(PCB_String_isEmpty(&sv))     return PCB_ZEROED_T(PCB_StringView);
    if(PCB_String_isEmpty(&accept)) return PCB_ZEROED_T(PCB_StringView);
    switch((accept.length-1)/16) {
      case 0:  return PCB__StringView_findCharFrom_n_sse_1( sv, accept, n);
      default: break; //fallback to this slower implementation
    }
    PCB_StringView s = accept;
    while(true) {
        const __m128i in = PCB__StringView_xmmz(sv);
        unsigned int i = 17;
        while(s.length > 0) {
            const unsigned int j = (unsigned int)_mm_cmpestri(
                PCB__StringView_xmmr(s),  (int)(unsigned int)s.length,
                in,                       (int)(unsigned int)sv.length,
                (2) | (0 << 2)
            );
            if(j < i) i = j;
            if(s.length > 16) { s.data += 16; s.length -= 16; }
            else { s.length = 0; }
        }
        if(i == 16) { //not found
            if(sv.length <= 16) return PCB_ZEROED_T(PCB_StringView);
            sv.data += 16; sv.length -= 16;
        } else {
            sv.data += i; sv.length -= i;
            if(--n == 0) return sv;
            sv.data += 1; sv.length -= 1;
        }
        s = accept;
    }
    PCB_Unreachable;
}

PCB_StringView PCB_StringView_findCharNotFrom_n_sse(
    PCB_StringView sv, const PCB_StringView reject, size_t n
) {
    PCB_CHECK(n == 0, PCB_ZEROED_T(PCB_StringView));
    if(PCB_String_isEmpty(&sv))     return PCB_ZEROED_T(PCB_StringView);
    if(PCB_String_isEmpty(&reject)) return PCB_ZEROED_T(PCB_StringView);
    PCB_StringView s = reject;
    while(true) { \
        const __m128i in = PCB__StringView_xmmz(sv); \
        __m128i m = PCB_ZEROED; \
        while(s.length > 0) { \
            m = _mm_or_si128(m, _mm_cmpestrm( \
                PCB__StringView_xmmr(s), (int)(unsigned int)s.length,
                in,                      (int)(unsigned int)sv.length,
                (2) | (0 << 2) | (1 << 6)
            ));
            if(s.length <= 16) s.length = 0;
            else { s.data += 16; s.length -= 16; }
        }
        unsigned int presence = (unsigned int)_mm_movemask_epi8(m);
        if(presence == 0xFFFF) { /* All bytes from `set` found in `in` */
            if(sv.length <= 16) return PCB_ZEROED_T(PCB_StringView);
            sv.data += 16; sv.length -= 16;
        } else if(presence == 0) { /* No bytes from `set` found in `in` */
            if(n > 16) {
                if(sv.length > 16) { sv.data += 16; sv.length -= 16; n -= 16; }
                else return PCB_ZEROED_T(PCB_StringView);
            } else if(sv.length >= n) {
                return PCB_CLITERAL(PCB_StringView){sv.data+n-1,sv.length-n+1};
            } else return PCB_ZEROED_T(PCB_StringView);
        } else while(presence > 0) {
            //TODO: would probably be better to use popcnt here.
            if(!(presence & 1) && --n == 0) return sv;
            sv.data += 1; sv.length -= 1;
            if(sv.length == 0) return PCB_ZEROED_T(PCB_StringView);
            presence >>= 1;
        }
        s = reject;
    }
    PCB_Unreachable;
}
#endif //PCB_ARCH_x86_64 || PCB_ARCH_x86
#endif //PCB__HAS_VECTOR_SV

PCB_StringView PCB_StringView_substr_n_basic(
    PCB_StringView sv, const PCB_StringView sub, size_t n
) {
    PCB_CHECK(n == 0, PCB_ZEROED_T(PCB_StringView));
    if(PCB_String_isEmpty(&sv))  return PCB_ZEROED_T(PCB_StringView);
    if(PCB_String_isEmpty(&sub)) return PCB_ZEROED_T(PCB_StringView);
    if(sub.length > sv.length)   return PCB_ZEROED_T(PCB_StringView);
    PCB_StringView s = sub;
    while(n > 0) {
        while(sv.length > 0 && sv.data[0] != s.data[0]) {
            sv.data++; sv.length--;
        }
        if(sv.length == 0) return PCB_ZEROED_T(PCB_StringView);
        while(s.length > 0 && sv.length > 0 && sv.data[0] == s.data[0]) {
            sv.data++; sv.length--;
            s.data++;  s.length--;
        }
        if(s.length == 0) n -= 1;
        else if(sv.length == 0) return PCB_ZEROED_T(PCB_StringView);
        s = sub; //search again
    }
    sv.data -= sub.length;
    sv.length += sub.length;
    return sv;
}

PCB_StringView PCB_StringView_substr_n(
    PCB_StringView sv, PCB_StringView sub, size_t n
) {
#ifdef PCB__HAS_VECTOR_SV
#if PCB_ARCH_x86_64 || PCB_ARCH_x86
    if(PCB_cpuid_has_sse4_2(PCB__cpuid.processor_info_and_features))
        return PCB_StringView_substr_n_sse(sv, sub, n);
#endif //x86(_64)
#endif //PCB__HAS_VECTOR_SV
    return PCB_StringView_substr_n_basic(sv, sub, n);
}

//this one is harder to vectorize, will do it another time
PCB_StringView PCB_StringView_rsubstr_n(
    PCB_StringView sv, const PCB_StringView sub, size_t n
) {
    PCB_CHECK(n == 0, PCB_ZEROED_T(PCB_StringView));
    if(PCB_String_isEmpty(&sv))  return PCB_ZEROED_T(PCB_StringView);
    if(PCB_String_isEmpty(&sub)) return PCB_ZEROED_T(PCB_StringView);
    if(sub.length > sv.length)   return PCB_ZEROED_T(PCB_StringView);
    PCB_StringView s = sub;
    const size_t initial = sv.length;
    while(n > 0) {
        while(sv.length > 0 && sv.data[sv.length-1] != s.data[s.length-1]) {
            --sv.length;
        }
        if(sv.length == 0) return PCB_ZEROED_T(PCB_StringView);
        while(s.length > 0 && sv.length > 0 && sv.data[sv.length-1] == s.data[s.length-1]) {
            --sv.length; --s.length;
        }
        if(s.length == 0) n -= 1;
        else if(sv.length == 0) return PCB_ZEROED_T(PCB_StringView);
        s = sub;
    }
    sv.data += sv.length;
    sv.length = initial - sv.length;
    return sv;
}

PCB_StringViews PCB_StringView_split(
    PCB_StringView sv,
    PCB_StringView delim
) {
    PCB_StringViews views = PCB_ZEROED;
    PCB_CHECK(PCB_String_isEmpty(&delim), views);

    PCB_StringView cur = PCB_StringView_substr(sv, delim);
    while(!PCB_String_isEmpty(&cur)) {
        size_t slice_len = (size_t)(cur.data - sv.data);
        PCB_Vec_append(&views, PCB_StringView_from_parts(sv.data, slice_len));
        sv.length -= slice_len + delim.length;
        sv.data   += slice_len + delim.length;
        cur = PCB_StringView_substr(sv, delim);
    }
    if(sv.length > 0) PCB_Vec_append(&views, sv);
    return views;
}

PCB_Strings PCB_StringView_split_copy(
    PCB_StringView sv, PCB_StringView delim
) {
    PCB_Strings strs = PCB_ZEROED;
    PCB_CHECK(PCB_String_isEmpty(&delim), strs);

    PCB_StringView cur = PCB_StringView_substr(sv, delim);
    PCB_String str;
    while(!PCB_String_isEmpty(&cur)) {
        str = PCB_ZEROED_T(PCB_String);
        size_t slice_len = (size_t)(cur.data - sv.data);
        PCB_String_append_sv(&str, PCB_StringView_from_parts(sv.data, slice_len));
        PCB_Vec_append(&strs, str);
        sv.length -= slice_len + delim.length;
        sv.data   += slice_len + delim.length;
        cur = PCB_StringView_substr(sv, delim);
    }
    if(sv.length > 0) {
        str = PCB_ZEROED_T(PCB_String);
        PCB_String_append_sv(&str, sv);
        PCB_Vec_append(&strs, str);
    }
    return strs;
}

PCB_StringViews PCB_StringView_split_whitespace(PCB_StringView sv) {
    if(PCB_String_isEmpty(&sv)) return PCB_ZEROED_T(PCB_StringViews);
    PCB_StringViews views = PCB_ZEROED;
    const char*     cur = NULL;
    while(true) {
        while(sv.length > 0 &&  PCB_isspace(sv.data[0])) { sv.data++; sv.length--; }
        if(sv.length == 0) break;
        cur = sv.data;
        while(sv.length > 0 && !PCB_isspace(sv.data[0])) { sv.data++; sv.length--; }
        PCB_Vec_append(
            &views,
            (PCB_CLITERAL(PCB_StringView){cur, (size_t)(sv.data - cur)})
        );
    }
    return views;
}

PCB_Strings PCB_StringView_split_whitespace_copy(PCB_StringView sv) {
    if(PCB_String_isEmpty(&sv)) return PCB_ZEROED_T(PCB_Strings);
    PCB_Strings strs = PCB_ZEROED;
    const char* cur  = NULL;
    PCB_String str;
    while(true) {
        str = PCB_ZEROED_T(PCB_String);
        while(sv.length > 0 &&  PCB_isspace(sv.data[0])) { sv.data++; sv.length--; }
        if(sv.length == 0) break;
        cur = sv.data;
        while(sv.length > 0 && !PCB_isspace(sv.data[0])) { sv.data++; sv.length--; }
        PCB_String_append_sv(&str, PCB_CLITERAL(PCB_StringView){ cur, (size_t)(sv.data - cur) });
        PCB_Vec_append(&strs, str);
    }
    return strs;
}

#define PCB__SV_findCharFrom_n_basic(svType) \
svType svType##_findCharFrom_n_basic( \
    svType sv, svType accept, size_t n \
) { \
    PCB_CHECK(n == 0, PCB_ZEROED_T(svType)); \
    if(PCB_String_isEmpty(&sv))     return PCB_ZEROED_T(svType); \
    if(PCB_String_isEmpty(&accept)) return PCB_ZEROED_T(svType); \
    svType cur = sv; \
    while(true) { \
        for(size_t i = 0; i < accept.length; i++) { \
            if(*cur.data == accept.data[i]) { \
                n--; break; \
            } \
        } \
        if(n == 0) break; \
        else { \
            cur.data++; cur.length--; \
            if(cur.length == 0) return PCB_ZEROED_T(svType); \
        } \
    } \
    return cur; \
}
PCB__SV_findCharFrom_n_basic(PCB_StringView)    //PCB_StringView_findCharFrom_n_basic()
PCB__SV_findCharFrom_n_basic(PCB_WStringView)   //PCB_WStringView_findCharFrom_n_basic()
PCB__SV_findCharFrom_n_basic(PCB_U8StringView)  //PCB_U8StringView_findCharFrom_n_basic()
PCB__SV_findCharFrom_n_basic(PCB_U16StringView) //PCB_U16StringView_findCharFrom_n_basic()
PCB__SV_findCharFrom_n_basic(PCB_U32StringView) //PCB_U32StringView_findCharFrom_n_basic()
#undef PCB__SV_findCharFrom_n_basic

PCB_StringView PCB_StringView_findCharFrom_n(
    PCB_StringView sv, PCB_StringView accept, size_t n
) {
#ifdef PCB__HAS_VECTOR_SV
#if PCB_ARCH_x86_64 || PCB_ARCH_x86
    if(PCB_cpuid_has_sse4_2(PCB__cpuid.processor_info_and_features))
        return PCB_StringView_findCharFrom_n_sse(sv, accept, n);
#endif //x86(_64)
#endif //PCB__HAS_VECTOR_SV
    return PCB_StringView_findCharFrom_n_basic(sv, accept, n);
}

PCB_WStringView PCB_WStringView_findCharFrom_n(
    PCB_WStringView sv, PCB_WStringView accept, size_t n
) { return PCB_WStringView_findCharFrom_n_basic(sv, accept, n); }

PCB_U8StringView PCB_U8StringView_findCharFrom_n(
    PCB_U8StringView sv, PCB_U8StringView accept, size_t n
) { return PCB_U8StringView_findCharFrom_n_basic(sv, accept, n); }

PCB_U16StringView PCB_U16StringView_findCharFrom_n(
    PCB_U16StringView sv, PCB_U16StringView accept, size_t n
) { return PCB_U16StringView_findCharFrom_n_basic(sv, accept, n); }

PCB_U32StringView PCB_U32StringView_findCharFrom_n(
    PCB_U32StringView sv, PCB_U32StringView accept, size_t n
) { return PCB_U32StringView_findCharFrom_n_basic(sv, accept, n); }

PCB_StringView PCB_StringView_findCharNotFrom_n_basic(
    PCB_StringView sv, PCB_StringView reject, size_t n
) {
    PCB_CHECK(n == 0, PCB_ZEROED_T(PCB_StringView));
    if(PCB_String_isEmpty(&sv))     return PCB_ZEROED_T(PCB_StringView);
    if(PCB_String_isEmpty(&reject)) return PCB_ZEROED_T(PCB_StringView);
    PCB_StringView cur = sv;
    while(true) {
        bool anyOfReject = false;
        for(size_t i = 0; i < reject.length; i++) {
            if(*cur.data == reject.data[i]) {
                anyOfReject = true; break;
            }
        }
        if(!anyOfReject) { --n; }
        if(n == 0) break;
        else {
            cur.data++; cur.length--;
            if(cur.length == 0) return PCB_ZEROED_T(PCB_StringView);
        }
    }
    return cur;
}

PCB_StringView PCB_StringView_findCharNotFrom_n(
    PCB_StringView sv, PCB_StringView reject, size_t n
) {
#ifdef PCB__HAS_VECTOR_SV
#if PCB_ARCH_x86_64 || PCB_ARCH_x86
    if(!PCB_cpuid_has_sse4_2(PCB__cpuid.processor_info_and_features))
        goto basic;

    //Experimentally found that, for such inputs, the vectorized version actually
    //performs worse. Tested on Ryzen 5 6600H under gcc 15.2.1 -O2 -mtune=generic
    //by counting occurences of chars in the Intel Software Optimization Manual
    //converted to txt via pdftotext.
    //Also seems to hold on a Ryzen 5600X.
    //Interestingly, `findCharFrom` doesn't exhibit such characteristics.
    if(reject.length == 1) goto basic; //never slower, sometimes much faster
    //actually faster
    if(reject.length <= 8 && n <= 5) goto basic;
    if(reject.length*n < 28) goto basic;
    return PCB_StringView_findCharNotFrom_n_sse(sv, reject, n);
basic:
#endif //x86(_64)
#endif //PCB__HAS_VECTOR_SV
    return PCB_StringView_findCharNotFrom_n_basic(sv, reject, n);
}

PCB_StringView PCB_StringView_skipPast(PCB_StringView sv, PCB_StringView s) {
    if(PCB_String_isEmpty(&sv)) return PCB_ZEROED_T(PCB_StringView);
    if(PCB_String_isEmpty(&s))  return PCB_ZEROED_T(PCB_StringView);
    while(s.length > 0 && sv.length > 0) {
        if(*sv.data != *s.data) return PCB_ZEROED_T(PCB_StringView);
        ++sv.data; --sv.length;
        ++s.data;  --s.length;
    }
    if(s.length == 0) return sv;
    return PCB_ZEROED_T(PCB_StringView);
}

//PCB_CodepointLengthFromFirstCharacter_UTF8
//Pay close attention to return values before use.
static unsigned int PCB__CPLFFC_UTF8(unsigned int ch) {
//NOTE: `ch` is NOT a Unicode codepoint, it is a zero-extended 1st byte of
//the input string
#if defined(PCB_UTF8_FULL_RANGE) && !defined(PCB_UNICODE_CONFORMANT)
    if(PCB_unlikely(ch > 0xFD)) return 7; //1111111-, invalid
#else
    if(PCB_unlikely(ch > 0xF4)) return 5; //111110xx (>U+10FFFF), 1111110x
#endif //PCB_UTF8_FULL_RANGE
    if(PCB_unlikely(ch == 0xC0 || ch == 0xC1)) return 8;
    if(ch <= 0x7F) return 1; /* ASCII */
    if(ch <= 0xBF) return 0; /* 10xxxxxx, continuation byte, invalid input */
    if(ch <= 0xDF) return 2; /* 110xxxxx */
    if(ch <= 0xEF) return 3; /* 1110xxxx */
#if defined(PCB_UTF8_FULL_RANGE) && !defined(PCB_UNICODE_CONFORMANT)
    if(ch <= 0xF7) return 4; /* 11110xxx */
    if(ch <= 0xFB) return 5; /* 111110xx */
    if(ch <= 0xFD) return 6; /* 1111110x */
#else
    if(ch <= 0xF4) return 4; /* 11110xxx (<=U+10FFFF)*/
#endif
    PCB_Unreachable;
}

uint8_t PCB_StringView_GetCodepointLength(PCB_StringView sv, size_t index) {
    PCB_CHECK(PCB_String_isEmpty(&sv), 0);
    PCB_CHECK(index >= sv.length, 0);
    return PCB_StringView_GetCodepointLength_unchecked(sv, index);
}

uint8_t PCB_StringView_GetCodepointLength_unchecked(
    PCB_StringView sv, size_t index
) {
    uint8_t len = (uint8_t)PCB__CPLFFC_UTF8((unsigned char)sv.data[index]);
    if(len == 0) return 0;
#if defined(PCB_UTF8_FULL_RANGE) && !defined(PCB_UNICODE_CONFORMANT)
    if(len >= 7) return 0;
#else
    if(len >= 5) return 0;
#endif
    return len;
}

#ifndef PCB_UNICODE_CONFORMANT
static const int32_t PCB__MINIMAL_CODEPOINT_UTF8[] = {
    0, 0x80, 0x800, 0x10000,
#ifdef PCB_UTF8_FULL_RANGE
    0x200000, 0x4000000,
#endif //PCB_UTF8_FULL_RANGE
};
#endif //!PCB_UNICODE_CONFORMANT

#define PCB__SV_GetCodepoint(prefix) \
PCB_Codepoint PCB_##prefix##StringView_GetCodepoint(PCB_##prefix##StringView sv, size_t index) { \
    PCB_CHECK(PCB_String_isEmpty(&sv), (PCB_CLITERAL(PCB_Codepoint){ -16, 0 })); \
    PCB_CHECK(index >= sv.length, (PCB_CLITERAL(PCB_Codepoint){ -17, 0 })); \
    PCB_CHECK( \
        (uintptr_t)sv.data > (uintptr_t)-1 - sv.length*sizeof(*sv.data), \
        (PCB_CLITERAL(PCB_Codepoint){ -18, 0 }) \
    ); \
    return PCB_##prefix##StringView_GetCodepoint_unchecked(sv, index); \
}
PCB__SV_GetCodepoint()    //PCB_StringView_GetCodepoint()
PCB__SV_GetCodepoint(W)   //PCB_WStringView_GetCodepoint()
PCB__SV_GetCodepoint(U8)  //PCB_U8StringView_GetCodepoint()
PCB__SV_GetCodepoint(U16) //PCB_U16StringView_GetCodepoint()
PCB__SV_GetCodepoint(U32) //PCB_U32StringView_GetCodepoint()
#undef PCB__SV_GetCodepoint

PCB_Codepoint PCB_StringView_GetCodepoint_unchecked(PCB_StringView sv, size_t index) {
#define PCB__ISCONT(byte) ((byte & 0xC0) == 0x80)
#define PCB__CP_ERR(code, bytesToSkip) PCB_CLITERAL(PCB_Codepoint){ code, bytesToSkip }
    const unsigned char* cursor = (const unsigned char*)(sv.data + index);
    const unsigned char* const end = (const unsigned char*)(sv.data + sv.length);
    unsigned int len = PCB__CPLFFC_UTF8(*cursor);
    switch(len) {
      case 0: return PCB__CP_ERR(-1, 1);
      case 1: break;
      case 2: //fallthrough
      case 3: //fallthrough
      case 4: break;
      case 5: //fallthrough
      case 6:
#if defined(PCB_UTF8_FULL_RANGE) && !defined(PCB_UNICODE_CONFORMANT)
        break;
#else
        return PCB__CP_ERR(-3, 1);
#endif
      case 7: return PCB__CP_ERR(-3, 1);
      case 8: return PCB__CP_ERR(-6, 1);
      default: PCB_Unreachable;
    }

    if((uintptr_t)cursor > (uintptr_t)-1 - len) return PCB__CP_ERR(-18, 0);
#ifndef PCB_UNICODE_CONFORMANT
    if(cursor + len > end) return PCB__CP_ERR(-2, 1);
#endif //!PCB_UNICODE_CONFORMANT
    if(len == 1) return PCB_CLITERAL(PCB_Codepoint){ *cursor, 1 }; //ASCII

    const uint32_t mask = (1u << (8u - len)) - 1;
    uint32_t codepoint = (uint32_t)*cursor & mask;

#ifdef PCB_UNICODE_CONFORMANT
    if(cursor + 1 == end) return PCB__CP_ERR(-2, 1);
    //https://www.unicode.org/versions/Unicode6.0.0/ch03.pdf, table 3-7
    switch(cursor[0]) {
      case 0xE0: if(cursor[1] < 0xA0) { return PCB__CP_ERR(-3, 1); } break;
      case 0xED: if(cursor[1] > 0x9F) { return PCB__CP_ERR(-3, 1); } break;
      case 0xF0: if(cursor[1] < 0x90) { return PCB__CP_ERR(-3, 1); } break;
      case 0xF4: if(cursor[1] > 0x8F) { return PCB__CP_ERR(-3, 1); } break;
      default: break;
    }
    ++cursor;

    switch(len) {
      case 4:
        if(!PCB__ISCONT(*cursor)) return PCB__CP_ERR(-4, 1);
        codepoint = (codepoint << 6) + (*cursor++ & 0x3F);
        //fallthrough
      case 3:
        if(!PCB__ISCONT(*cursor)) return PCB__CP_ERR(-4, len - 2u);
        if(cursor == end)         return PCB__CP_ERR(-2, len - 2u);
        codepoint = (codepoint << 6) + (*cursor++ & 0x3F);
        //fallthrough
      case 2:
        if(!PCB__ISCONT(*cursor)) return PCB__CP_ERR(-4, len - 1u);
        if(cursor == end)         return PCB__CP_ERR(-2, len - 1u);
        codepoint = (codepoint << 6) + (*cursor & 0x3F);
        return PCB_CLITERAL(PCB_Codepoint){ (int32_t)codepoint, len };
      default: PCB_Unreachable;
    }
#else
    ++cursor;
    for(uint8_t l = len - 1; l > 0; ++cursor, --l) {
        if(!PCB__ISCONT(*cursor)) return PCB__CP_ERR(-4, (uint32_t)(len - l));
        codepoint = (codepoint << 6) + (*cursor & 0x3F);
    }
    if(0xD800 <= codepoint && codepoint <= 0xDFFF)
        return PCB__CP_ERR(-5, len); //surrogates
    if((int32_t)codepoint < PCB__MINIMAL_CODEPOINT_UTF8[len - 1])
        return PCB__CP_ERR(-3, len);
#ifndef PCB_UTF8_FULL_RANGE
    if(codepoint > 0x10FFFF) return PCB__CP_ERR(-3, len);
#endif //!PCB_UTF8_FULL_RANGE
    return PCB_CLITERAL(PCB_Codepoint){ (int32_t)codepoint, len };
#endif //PCB_UNICODE_CONFORMANT
#undef PCB__ISCONT
#undef PCB__CP_ERR
}

PCB_Codepoint PCB_WStringView_GetCodepoint_unchecked(PCB_WStringView sv, size_t index) {
#if PCB_PLATFORM_WINDOWS
    PCB_U16StringView usv = {(const PCB_char16*)sv.data, sv.length};
    return PCB_U16StringView_GetCodepoint_unchecked(usv, index);
#else
    PCB_U32StringView usv = {(const PCB_char32*)sv.data, sv.length};
    return PCB_U32StringView_GetCodepoint_unchecked(usv, index);
#endif //Windows being defective...
}

PCB_Codepoint PCB_U8StringView_GetCodepoint_unchecked(PCB_U8StringView usv, size_t index) {
    PCB_StringView sv = {(const char*)usv.data, usv.length};
    return PCB_StringView_GetCodepoint_unchecked(sv, index);
}

PCB_Codepoint PCB_U16StringView_GetCodepoint_unchecked(PCB_U16StringView sv, size_t index) {
#define PCB__CP_ERR(code, toskip) PCB_CLITERAL(PCB_Codepoint){code, toskip}
    const PCB_char16* cursor    = sv.data + index;
    const PCB_char16* const end = sv.data + sv.length;
    if(*cursor <= 0xD7FF || *cursor >= 0xE000)
        return PCB_CLITERAL(PCB_Codepoint){*cursor, 1};
    if(*cursor >= 0xDC00 && *cursor <= 0xDFFF) return PCB__CP_ERR(-1, 1);
    if(cursor+1 == end) return PCB__CP_ERR(-2, 1);

    PCB_char16 high = *cursor++;
    PCB_char16 low  = *cursor;
    if(!(low >= 0xDC00 && low <= 0xDFFF)) return PCB__CP_ERR(-3, 1);
    high -= 0xD800; low -= 0xDC00;
    return PCB_CLITERAL(PCB_Codepoint){((high << 10) | (low)) + 0x10000, 2};
#undef PCB__CP_ERR
}

PCB_Codepoint PCB_U32StringView_GetCodepoint_unchecked(PCB_U32StringView sv, size_t index) {
    return PCB_CLITERAL(PCB_Codepoint){(int32_t)sv.data[index], 1};
}

bool PCB_IsValidUnicode(uint32_t codepoint) {
    if(0xD800 <= codepoint && codepoint <= 0xDFFF) return false; //surrogates

    //https://www.unicode.org/versions/corrigendum9.html
    // if(0xFDD0 <= codepoint && codepoint <= 0xFDEF) return false; //reserved
    // const uint32_t ls2b = codepoint & 0xFFFF;
    // if(ls2b == 0xFFFE || ls2b == 0xFFFF) return false; //also reserved

    //well, this is awkward now that we support UTF-16...
#if !(defined(PCB_UTF8_FULL_RANGE) && !defined(PCB_UNICODE_CONFORMANT))
    if(codepoint > (uint32_t)0x10FFFF) return false;
#else
    if(codepoint > (uint32_t)0x7FFFFFFF) return false;
#endif //!PCB_UTF8_FULL_RANGE
    return true;
}

uint8_t PCB_GetUTF8Length_unchecked(uint32_t codepoint) {
    if(codepoint <= (uint32_t)0x000007F) return 1;
    if(codepoint <= (uint32_t)0x00007FF) return 2;
    if(codepoint <= (uint32_t)0x000FFFF) return 3;
#if defined(PCB_UTF8_FULL_RANGE) && !defined(PCB_UNICODE_CONFORMANT)
    if(codepoint <= (uint32_t)0x01FFFFF) return 4;
    if(codepoint <= (uint32_t)0x3FFFFFF) return 5;
    return 6;
#else
    return 4;
#endif //PCB_UTF8_FULL_RANGE
}

uint8_t PCB_GetUTF16Length_unchecked(uint32_t codepoint) {
    return codepoint <= (uint32_t)0xFFFF ? 1 : 2;
}

uint8_t PCB_GetUTF8Length(uint32_t codepoint) {
    if(!PCB_IsValidUnicode(codepoint)) return 0;
    return PCB_GetUTF8Length_unchecked(codepoint);
}

uint8_t PCB_GetUTF16Length(uint32_t codepoint) {
    if(!PCB_IsValidUnicode(codepoint)) return 0;
    return PCB_GetUTF16Length_unchecked(codepoint);
}

uint8_t PCB_GetUTF32Length_unchecked(uint32_t _) { (void)_; return 1; }

uint8_t PCB_GetUTF32Length(uint32_t codepoint) {
    if(!PCB_IsValidUnicode(codepoint)) return 0;
    return PCB_GetUTF32Length_unchecked(codepoint);
}

//modified from https://gist.github.com/tylerneylon/9773800
PCB_char8* PCB_StoreUTF8Codepoint(PCB_char8* buf, uint32_t codepoint) {
    if(codepoint <= 0x7F) {
        *buf = (PCB_char8)(uint8_t)(codepoint & 0x7F);
        return buf + 1;
    }
    PCB_char8 c[6] = PCB_ZEROED; int i = 0; uint8_t first_max = 0x1F;
    while(codepoint > first_max) {
        c[i++] = (PCB_char8)((uint8_t)(codepoint & 0x3F) | 0x80);
        codepoint >>= 6; first_max >>= 1;
    }
    c[i++] = (PCB_char8)((uint8_t)(codepoint & first_max) | (~first_max << 2));
    while(i > 0) *buf++ = c[--i];
    return buf;
}

PCB_char16* PCB_StoreUTF16Codepoint(PCB_char16* buf, uint32_t codepoint) {
    if(codepoint < 0x10000) {
        *buf = (PCB_char16)codepoint;
        return buf + 1;
    }
    codepoint -= 0x10000;
    PCB_char16 high = 0xD800 + (PCB_char16)(codepoint / 0x400),
               low  = 0xDC00 + (PCB_char16)(codepoint % 0x400);
    buf[0] = high;
    buf[1] = low;
    return buf + 2;
}
#undef PCB__strlen_char
#undef PCB__strlen_wchar_t
#undef PCB__strlen_PCB_char8
#undef PCB__strlen_PCB_char16
#undef PCB__strlen_PCB_char32

static int PCB__CStrings_reserve(PCB_CStrings *cstrs, size_t n) { int res; PCB_Vec_try_reserve(cstrs, n, res); return res; }
static int PCB__FS_CStrings_reserve(PCB_FS_CStrings *cstrs, size_t n) { int res; PCB_Vec_try_reserve(cstrs, n, res); return res; }

int PCB_CStrings_append(PCB_CStrings *cstrs, const char* cstr) {
    PCB_CHECK_NULL(cstrs, -1);
    int res = PCB__CStrings_reserve(cstrs, 1);
    if(res != PCB_VEC_OK) return res;
    PCB_Vec_do_append_unchecked(cstrs, cstr);
    return res;
}

int PCB_FS_CStrings_append(PCB_FS_CStrings *cstrs, const PCB_FS_char* cstr) {
    PCB_CHECK_NULL(cstrs, -1);
    int res = PCB__FS_CStrings_reserve(cstrs, 1);
    if(res != PCB_VEC_OK) return res;
    PCB_Vec_do_append_unchecked(cstrs, cstr);
    return res;
}

int PCB_FS_CStrings_append_multiple(
    PCB_FS_CStrings *cstrs, const PCB_FS_char *const *data, size_t n
) {
    PCB_CHECK_NULL(cstrs, -1);
    PCB_CHECK_NULL(data,  -1);
    int res = PCB__FS_CStrings_reserve(cstrs, n);
    if(res != PCB_VEC_OK) return res;
    PCB_Vec_do_append_multiple(cstrs, data, n);
    return res;
}

int PCB_CStrings_append_variadic(PCB_CStrings *cstrs, ...) {
    PCB_CHECK_NULL(cstrs, -1);
    va_list args;
    int res;
    size_t n_start = cstrs->length;
    va_start(args, cstrs);
    PCB_VA_forEach_until(args, const char*, NULL, arg) {
        if((res = PCB_CStrings_append(cstrs, arg))) goto error;
    }
    return res;
error:
    cstrs->length = n_start;
    return res;
}

int PCB_CStrings_append_multiple(
    PCB_CStrings *cstrs, const char *const *data, size_t n
) {
    PCB_CHECK_NULL(cstrs, -1);
    PCB_CHECK_NULL(data,  -1);
    int res = PCB__CStrings_reserve(cstrs, n);
    if(res != PCB_VEC_OK) return res;
    PCB_Vec_do_append_multiple(cstrs, data, n);
    return res;
}

int PCB_CStringPairs_append(PCB_CStringPairs *pairs, PCB_CStringPair pair) {
    int res;
    PCB_Vec_try_append(pairs, pair, res);
    return res;
}
#endif //PCB_IMPLEMENTATION_STRING

#if (!defined(PCB_NO_INLINE_EXPORTS) || (defined(PCB_NO_INLINE_EXPORTS) && defined(PCB_IMPLEMENTATION_STRING))) && !defined(PCB_NO_DECLARATIONS)
#if PCB_COMPILER_CLANG
PCB_PushDiagnostics()
PCB_IgnoreDiagnostic("-Wunused-function")
#endif //Shut up, Clang!
#define PCB__strlen_char(str) PCB_strlen(str)
#define PCB__strlen_wchar_t(str) PCB_wcslen(str)

//`PCB__strlen_##charType` with `PCB_char(8|16|32)` expand to these identifiers.
#define PCB__strlen_PCB_char8  PCB_strlen_char8
#define PCB__strlen_PCB_char16 PCB_strlen_char16
#define PCB__strlen_PCB_char32 PCB_strlen_char32

PCB_maybe_inline void PCB_String_trim(PCB_String* PCB_restrict str) {
    PCB_String_trim_left (str);
    PCB_String_trim_right(str);
}

PCB_maybe_inline PCB_StringView PCB_StringView_from_String(
    const PCB_String* PCB_restrict str
) {
    PCB_CHECK_SELF(str, PCB_ZEROED_T(PCB_StringView));
    return PCB_View_Vec_A_T(str, PCB_StringView);
}

#define PCB__SV_from_cstr(Type, charType) \
PCB_maybe_inline Type Type##_from_cstr( \
    const charType* PCB_restrict str \
) { \
    PCB_CHECK_NULL(str, PCB_ZEROED_T(Type)); \
    return PCB_CLITERAL(Type){ str, PCB__strlen_##charType(str) }; \
}
PCB__SV_from_cstr(PCB_StringView,    char)       //PCB_StringView_from_cstr()
PCB__SV_from_cstr(PCB_WStringView,   wchar_t)    //PCB_WStringView_from_cstr()
PCB__SV_from_cstr(PCB_U8StringView,  PCB_char8)  //PCB_U8StringView_from_cstr()
PCB__SV_from_cstr(PCB_U16StringView, PCB_char16) //PCB_U16StringView_from_cstr()
PCB__SV_from_cstr(PCB_U32StringView, PCB_char32) //PCB_U32StringView_from_cstr()
#undef PCB__SV_from_cstr

#define PCB__SV_from_parts(Type, charType) \
PCB_maybe_inline Type Type##_from_parts( \
    const charType* PCB_restrict ptr, size_t length \
) { \
    PCB_CHECK_NULL(ptr, PCB_ZEROED_T(Type)); \
    return PCB_View_raw_T(ptr, length, Type); \
}
PCB__SV_from_parts(PCB_StringView,    char)       //PCB_StringView_from_parts()
PCB__SV_from_parts(PCB_WStringView,   wchar_t)    //PCB_WStringView_from_parts()
PCB__SV_from_parts(PCB_U8StringView,  PCB_char8)  //PCB_U8StringView_from_parts()
PCB__SV_from_parts(PCB_U16StringView, PCB_char16) //PCB_U16StringView_from_parts()
PCB__SV_from_parts(PCB_U32StringView, PCB_char32) //PCB_U32StringView_from_parts()
#undef PCB__SV_from_parts

PCB_maybe_inline PCB_StringView PCB_StringView_shift(PCB_StringView sv) {
    if(PCB_String_isEmpty(&sv)) return sv;
    return PCB_StringView_from_parts(sv.data + 1, sv.length - 1);
}

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_cstr(
    PCB_StringView sv, const char* s
) { return PCB_StringView_skipPast(sv, PCB_StringView_from_cstr(s)); }


PCB_maybe_inline bool PCB_String_replace_range_cstr(
    PCB_String* PCB_restrict str,
    size_t start, size_t length,
    const char* PCB_restrict cstr
) { return PCB_String_replace_range(str, start, length, PCB_StringView_from_cstr(cstr)); }


PCB_maybe_inline PCB_StringView PCB_StringView_substr(
    PCB_StringView sv, PCB_StringView sub
) { return PCB_StringView_substr_n(sv, sub, 1); }

PCB_maybe_inline PCB_StringView PCB_StringView_subcstr(
    PCB_StringView sv, const char* sub
) { return PCB_StringView_substr(sv, PCB_StringView_from_cstr(sub)); }

PCB_maybe_inline PCB_StringView PCB_StringView_subcstr_n(
    PCB_StringView sv, const char* sub, size_t n
) { return PCB_StringView_substr_n(sv, PCB_StringView_from_cstr(sub), n); }

PCB_maybe_inline PCB_StringView PCB_String_substr(
    const PCB_String* str, const PCB_String* sub
) { return PCB_StringView_substr(PCB_StringView_from_String(str), PCB_StringView_from_String(sub)); }

PCB_maybe_inline PCB_StringView PCB_String_subcstr(
    const PCB_String* str, const char* sub
) { return PCB_StringView_subcstr(PCB_StringView_from_String(str), sub); }

PCB_maybe_inline PCB_StringView PCB_String_substr_n(
    const PCB_String* str, const PCB_String* sub, size_t n
) { return PCB_StringView_substr_n(PCB_StringView_from_String(str), PCB_StringView_from_String(sub), n); }

PCB_maybe_inline PCB_StringView PCB_String_subcstr_n(
    const PCB_String* str, const char* sub, size_t n
) { return PCB_StringView_subcstr_n(PCB_StringView_from_String(str), sub, n); }


PCB_maybe_inline PCB_StringView PCB_StringView_rsubstr(
    PCB_StringView sv, PCB_StringView sub
) { return PCB_StringView_rsubstr_n(sv, sub, 1); }

PCB_maybe_inline PCB_StringView PCB_StringView_rsubcstr(
    PCB_StringView sv, const char* sub
) { return PCB_StringView_rsubstr(sv, PCB_StringView_from_cstr(sub)); }

PCB_maybe_inline PCB_StringView PCB_StringView_rsubcstr_n(
    PCB_StringView sv, const char* sub, size_t n
) { return PCB_StringView_rsubstr_n(sv, PCB_StringView_from_cstr(sub), n); }

PCB_maybe_inline PCB_StringView PCB_String_rsubstr(
    const PCB_String* str, const PCB_String* sub
) { return PCB_StringView_rsubstr(PCB_StringView_from_String(str), PCB_StringView_from_String(sub)); }

PCB_maybe_inline PCB_StringView PCB_String_rsubcstr(
    const PCB_String* str, const char* sub
) { return PCB_StringView_rsubcstr(PCB_StringView_from_String(str), sub); }

PCB_maybe_inline PCB_StringView PCB_String_rsubstr_n(
    const PCB_String* str, const PCB_String* sub, size_t n
) { return PCB_StringView_rsubstr_n(PCB_StringView_from_String(str), PCB_StringView_from_String(sub), n); }

PCB_maybe_inline PCB_StringView PCB_String_rsubcstr_n(
    const PCB_String* str, const char* sub, size_t n
) { return PCB_StringView_rsubcstr_n(PCB_StringView_from_String(str), sub, n); }


/*-----------------split, no copy-----------------*/

PCB_maybe_inline PCB_StringViews PCB_StringView_split_cstr(
    PCB_StringView sv, const char* delim
) {
    return PCB_StringView_split(sv, PCB_StringView_from_cstr(delim));
}

PCB_maybe_inline PCB_StringViews PCB_StringView_split_char(
    PCB_StringView sv, const char delim
) {
    char c[2] = { delim, '\0' };
    return PCB_StringView_split(sv, PCB_StringView_from_cstr(c));
}

PCB_maybe_inline PCB_StringViews PCB_String_split(
    const PCB_String* str, const PCB_String* delim
) {
    return PCB_StringView_split(
        PCB_StringView_from_String(str), PCB_StringView_from_String(delim)
    );
}

PCB_maybe_inline PCB_StringViews PCB_String_split_cstr(
    const PCB_String* str, const char* delim
) {
    return PCB_StringView_split(
        PCB_StringView_from_String(str), PCB_StringView_from_cstr(delim)
    );
}

PCB_maybe_inline PCB_StringViews PCB_String_split_char(
    const PCB_String* str, const char delim
) {
    char c[2] = { delim, '\0' };
    return PCB_StringView_split(
        PCB_StringView_from_String(str), PCB_StringView_from_cstr(c)
    );
}

PCB_maybe_inline PCB_StringViews PCB_String_split_whitespace(
    const PCB_String* str
) {
    return PCB_StringView_split_whitespace(PCB_StringView_from_String(str));
}

/*-----------------split, do copy-----------------*/

PCB_maybe_inline PCB_Strings PCB_StringView_split_cstr_copy(
    PCB_StringView sv, const char* delim
) {
    return PCB_StringView_split_copy(sv, PCB_StringView_from_cstr(delim));
}

PCB_maybe_inline PCB_Strings PCB_StringView_split_char_copy(
    PCB_StringView sv, const char delim
) {
    char c[2] = { delim, '\0' };
    return PCB_StringView_split_copy(sv, PCB_StringView_from_cstr(c));
}

PCB_maybe_inline PCB_Strings PCB_String_split_copy(
    const PCB_String* str, const PCB_String* delim
) {
    return PCB_StringView_split_copy(
        PCB_StringView_from_String(str),
        PCB_StringView_from_String(delim)
    );
}

PCB_maybe_inline PCB_Strings PCB_String_split_cstr_copy(
    const PCB_String* str, const char* delim
) {
    return PCB_StringView_split_copy(
        PCB_StringView_from_String(str), PCB_StringView_from_cstr(delim)
    );
}

PCB_maybe_inline PCB_Strings PCB_String_split_char_copy(
    const PCB_String* str, const char delim
) {
    char c[2] = { delim, '\0' };
    return PCB_StringView_split_copy(
        PCB_StringView_from_String(str), PCB_StringView_from_cstr(c)
    );
}

PCB_maybe_inline PCB_Strings PCB_String_split_whitespace_copy(
    const PCB_String* str
) {
    return PCB_StringView_split_whitespace_copy(PCB_StringView_from_String(str));
}

/* Similarly for `PCB_StringView_findCharFrom_n`. */

PCB_maybe_inline PCB_StringView PCB_StringView_findCharFrom(
    PCB_StringView sv, PCB_StringView accept
) {
    return PCB_StringView_findCharFrom_n(sv, accept, 1);
}

PCB_maybe_inline PCB_StringView PCB_StringView_findCharFrom_cstr(
    PCB_StringView sv, const char* accept
) {
    return PCB_StringView_findCharFrom_n(
        sv, PCB_StringView_from_cstr(accept), 1
    );
}

PCB_maybe_inline PCB_StringView PCB_StringView_findCharFrom_cstr_n(
    PCB_StringView sv, const char* accept, size_t n
) {
    return PCB_StringView_findCharFrom_n(
        sv, PCB_StringView_from_cstr(accept), n
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharFrom(
    const PCB_String* str, const PCB_String* accept
) {
    return PCB_StringView_findCharFrom_n(
        PCB_StringView_from_String(str), PCB_StringView_from_String(accept), 1
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharFrom_n(
    const PCB_String* str, const PCB_String* accept, size_t n
) {
    return PCB_StringView_findCharFrom_n(
        PCB_StringView_from_String(str), PCB_StringView_from_String(accept), n
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharFrom_cstr(
    const PCB_String* str, const char* accept
) {
    return PCB_StringView_findCharFrom_n(
        PCB_StringView_from_String(str), PCB_StringView_from_cstr(accept), 1
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharFrom_cstr_n(
    const PCB_String* str, const char* accept, size_t n
) {
    return PCB_StringView_findCharFrom_cstr_n(
        PCB_StringView_from_String(str), accept, n
    );
}

/* Similarly for `PCB_StringView_findCharNotFrom_n`. */

PCB_maybe_inline PCB_StringView PCB_StringView_findCharNotFrom(
    PCB_StringView sv, PCB_StringView accept
) {
    return PCB_StringView_findCharNotFrom_n(sv, accept, 1);
}

PCB_maybe_inline PCB_StringView PCB_StringView_findCharNotFrom_cstr(
    PCB_StringView sv, const char* accept
) {
    return PCB_StringView_findCharNotFrom_n(
        sv, PCB_StringView_from_cstr(accept), 1
    );
}

PCB_maybe_inline PCB_StringView PCB_StringView_findCharNotFrom_cstr_n(
    PCB_StringView sv, const char* accept, size_t n
) {
    return PCB_StringView_findCharNotFrom_n(
        sv, PCB_StringView_from_cstr(accept), n
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharNotFrom(
    const PCB_String* str, const PCB_String* accept
) {
    return PCB_StringView_findCharNotFrom_n(
        PCB_StringView_from_String(str), PCB_StringView_from_String(accept), 1
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharNotFrom_n(
    const PCB_String* str, const PCB_String* accept, size_t n
) {
    return PCB_StringView_findCharNotFrom_n(
        PCB_StringView_from_String(str), PCB_StringView_from_String(accept), n
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharNotFrom_cstr(
    const PCB_String* str, const char* accept
) {
    return PCB_StringView_findCharNotFrom_n(
        PCB_StringView_from_String(str), PCB_StringView_from_cstr(accept), 1
    );
}

PCB_maybe_inline PCB_StringView PCB_String_findCharNotFrom_cstr_n(
    const PCB_String* str, const char* accept, size_t n
) {
    return PCB_StringView_findCharNotFrom_cstr_n(
        PCB_StringView_from_String(str), accept, n
    );
}


PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_sub_n(
    PCB_StringView sv, PCB_StringView sub, size_t n
) {
    PCB_StringView s = PCB_StringView_substr_n(sv, sub, n);
    if(PCB_String_isEmpty(&s)) return s;
    return PCB_StringView_from_parts(s.data + sub.length, s.length - sub.length);
}

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_sub(
    PCB_StringView sv, PCB_StringView sub
) { return PCB_StringView_skipPast_sub_n(sv, sub, 1); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_subcstr(
    PCB_StringView sv, const char* sub
) { return PCB_StringView_skipPast_sub_n(sv, PCB_StringView_from_cstr(sub), 1); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_subcstr_n(
    PCB_StringView sv, const char* sub, size_t n
) { return PCB_StringView_skipPast_sub_n(sv, PCB_StringView_from_cstr(sub), n); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharFrom(
    PCB_StringView sv, PCB_StringView accept
) { return PCB_StringView_shift(PCB_StringView_findCharFrom(sv, accept)); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharFrom_n(
    PCB_StringView sv, PCB_StringView accept, size_t n
) { return PCB_StringView_shift(PCB_StringView_findCharFrom_n(sv, accept, n)); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharFrom_cstr(
    PCB_StringView sv, const char* accept
) { return PCB_StringView_shift(PCB_StringView_findCharFrom_cstr(sv, accept)); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharFrom_cstr_n(
    PCB_StringView sv, const char* accept, size_t n
) { return PCB_StringView_shift(PCB_StringView_findCharFrom_cstr_n(sv, accept, n)); }


PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharNotFrom(
    PCB_StringView sv, PCB_StringView accept
) { return PCB_StringView_findCharNotFrom(sv, accept); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharNotFrom_n(
    PCB_StringView sv, PCB_StringView accept, size_t n
) { return PCB_StringView_findCharNotFrom_n(sv, accept, n); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharNotFrom_cstr(
    PCB_StringView sv, const char* accept
) { return PCB_StringView_findCharNotFrom_cstr(sv, accept); }

PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_anyCharNotFrom_cstr_n(
    PCB_StringView sv, const char* accept, size_t n
) { return PCB_StringView_findCharNotFrom_cstr_n(sv, accept, n); }


PCB_maybe_inline PCB_StringView PCB_StringView_skipPast_whitespace(
    PCB_StringView sv
) { return PCB_StringView_skipPast_anyCharFrom_cstr(sv, " \t\n\r\v\f"); }

PCB_maybe_inline PCB_StringView PCB_StringView_trim(PCB_StringView sv) {
    return PCB_StringView_trim_right(PCB_StringView_trim_left(sv));
}
#undef PCB__strlen_char
#undef PCB__strlen_wchar_t
#undef PCB__strlen_PCB_char8
#undef PCB__strlen_PCB_char16
#undef PCB__strlen_PCB_char32
#if PCB_COMPILER_CLANG
PCB_PopDiagnostics()
#endif
#endif //PCB_IMPLEMENTATION_STRING (inline)

//Section 3.5: Platform-independent (sort of) process functions.
#ifdef PCB_IMPLEMENTATION_PROCESS
#if PCB_PLATFORM_WINDOWS
static const PCB_FS_char* PCB__ShellCommand_arg2FS(
    PCB_ShellCommand *cmd, const char *arg
) {
    if(cmd->_mark == NULL) { //First use of `cmd->arena` - initialize lazily.
        if(cmd->arena == NULL) {
            cmd->arena = PCB_Arena_init((size_t)1 << 16);
            if(cmd->arena == NULL) return NULL;
        } else {
            PCB_Arena_ref(cmd->arena);
        }
        cmd->_mark = PCB_Arena_mark(cmd->arena);
        if(cmd->_mark == NULL) {
            PCB_Arena_unref(cmd->arena);
            return NULL;
        }
    }
    size_t wlen = 1; //'\0'
    PCB_Codepoint cp;
    PCB_StringView arg_sv = PCB_StringView_from_cstr(arg), sv = arg_sv;
    for(; sv.length > 0; sv.data += cp.length, sv.length -= cp.length) {
        cp = PCB_StringView_GetCodepoint_unchecked(sv, 0);
        if(cp.code < 0) cp.code = 0xFFFD;
        wlen += PCB_GetUTF16Length_unchecked((uint32_t)cp.code);
    }
    wchar_t *buf = (wchar_t*)PCB_Arena_alloc(cmd->arena, wlen*sizeof(*buf));
    if(buf == NULL) return NULL;
    sv = arg_sv;
    wchar_t *cursor = buf;
    for(; sv.length > 0; sv.data += cp.length, sv.length -= cp.length) {
        cp = PCB_StringView_GetCodepoint_unchecked(sv, 0);
        if(cp.code < 0) cp.code = 0xFFFD;
        cursor = (wchar_t*)PCB_StoreUTF16Codepoint((PCB_char16*)cursor, (uint32_t)cp.code);
    }
    *cursor = '\0';
    return buf;
}
#endif //not needed outside of Windows

int PCB_ShellCommand_append_arg(PCB_ShellCommand *cmd, const char *arg) {
    PCB_CHECK_NULL(cmd, -1);
    int res;
#if PCB_PLATFORM_WINDOWS
    const wchar_t *warg = NULL;
    if(arg == NULL) goto append;
    warg = PCB__ShellCommand_arg2FS(cmd, arg);
    if(warg == NULL) return PCB_VEC_OOM;
append:
    PCB_Vec_try_append(&cmd->argv, warg, res);
#else
    PCB_Vec_try_append(&cmd->argv, arg, res);
#endif
    return res;
}

int PCB_ShellCommand_append_arg_ne(PCB_ShellCommand *cmd, const PCB_FS_char *arg) {
    PCB_CHECK_NULL(cmd, -1);
    int res; PCB_Vec_try_append(&cmd->argv, arg, res); return res;
}

int PCB_ShellCommand_append_args_variadic(PCB_ShellCommand *cmd, ...) {
    PCB_CHECK_NULL(cmd, -1);
    va_list args;
    int res;
    size_t nargs_start = cmd->argv.length;
    va_start(args, cmd);
    PCB_VA_forEach_until(args, const char*, NULL, arg) {
        if((res = PCB_ShellCommand_append_arg(cmd, arg)) != PCB_VEC_OK) {
            cmd->argv.length = nargs_start;
            return res;
        }
    }
    return PCB_VEC_OK;
}

int PCB_ShellCommand_append_args_ne_variadic(PCB_ShellCommand *cmd, ...) {
    PCB_CHECK_NULL(cmd, -1);
    va_list args;
    int res;
    size_t nargs_start = cmd->argv.length;
    va_start(args, cmd);
    PCB_VA_forEach_until(args, const PCB_FS_char*, NULL, arg) {
        if((res = PCB_ShellCommand_append_arg_ne(cmd, arg)) != PCB_VEC_OK) {
            cmd->argv.length = nargs_start;
            return res;
        }
    }
    return PCB_VEC_OK;
}

int PCB_ShellCommand_append_n_args(
    PCB_ShellCommand *cmd, const char *const *args, size_t n
) {
    PCB_CHECK_NULL(cmd,  -1);
    PCB_CHECK_NULL(args, -1);
    int res = -1;
#if PCB_PLATFORM_WINDOWS
    for(size_t i = 0; i < n; i++)
        if((res = PCB_ShellCommand_append_arg(cmd, args[i])) != PCB_VEC_OK)
            return res;
#else
    PCB_Vec_try_append_multiple(&cmd->argv, args, n, res);
#endif
    return res;
}

int PCB_ShellCommand_append_n_args_ne(
    PCB_ShellCommand *cmd, const PCB_FS_char *const *args, size_t n
) {
    PCB_CHECK_NULL(cmd,  -1);
    PCB_CHECK_NULL(args, -1);
    int res; PCB_Vec_try_append_multiple(&cmd->argv, args, n, res); return res;
}

void PCB_ShellCommand_reset(PCB_ShellCommand *cmd) {
    PCB_CHECK_NULL(cmd,);
    PCB_Vec_reset(&cmd->argv);
    cmd->env = PCB_ZEROED_T(PCB_FS_CStringsView);
    cmd->cwd = NULL;
    cmd->redirects = NULL;
    cmd->program_path = NULL;
    if(cmd->arena != NULL && cmd->_mark != NULL)
        PCB_Arena_restore_to(cmd->arena, cmd->_mark);
}

void PCB_ShellCommand_destroy(PCB_ShellCommand *cmd) {
    if(cmd == NULL) return;
    PCB_Vec_destroy(&cmd->argv);
    cmd->env = PCB_ZEROED_T(PCB_FS_CStringsView);
    if(cmd->_mark != NULL) {
        PCB_Arena_restore(cmd->arena, cmd->_mark);
        PCB_Arena_unref(cmd->arena);
        cmd->_mark = NULL;
    }
    cmd->arena = NULL;
}

PCB_Process PCB_Process_self(void) {
    PCB_Process p = PCB_Process_init();
#if PCB_PLATFORM_WINDOWS
    p.handle = GetCurrentProcess();
#elif PCB_PLATFORM_POSIX
    p.handle = getpid();
#if PCB_PLATFORM_LINUX
    if(PCB__Linux_has_pidfd()) p.pidfd = (int)syscall(SYS_pidfd_open, p.handle, 0);
#endif //pidfd
#endif //platforms
    return p;
}

PCB_Process PCB_Process_init(void) {
    PCB_Process p = PCB_ZEROED;
    p.handle = PCB_PROCESS_INVALID_HANDLE;
#if PCB_PLATFORM_LINUX
    p.pidfd = -1;
#endif //pidfd
    return p;
}

bool PCB_Process_isValid(const PCB_Process* p) {
    PCB_CHECK_SELF(p, false);
#if PCB_PLATFORM_WINDOWS
    return p->handle != INVALID_HANDLE_VALUE;
#elif PCB_PLATFORM_POSIX
    return p->handle > 0;
#else
    return false;
#endif //platforms
}

bool PCB_Process_waitForExit(PCB_Process* p) {
    return PCB_ISOK(PCB_Process_wait(p));
}

PCB_Status PCB_Process_wait(PCB_Process* p) {
    PCB_CHECK_SELF(p, false);
#if PCB_PLATFORM_WINDOWS
    DWORD val = WaitForSingleObject(p->handle, INFINITE);
    if(val == WAIT_FAILED) {
        return PCB_STATUS_NATIVE_SYSTEM_API();
    } //WAIT_TIMEOUT is impossible since INFINITE is provided as wait time
    return PCB_OK();
#elif PCB_PLATFORM_POSIX
    pid_t id = -1;
wait:
    id = waitpid(p->handle, &p->status, 0);
    if(id == -1) {
        int e = errno;
        switch(e) {
          case EINTR: goto wait;
          case ECHILD: return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
          default: return PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)e);
        }
    }
    PCB_assert(id != 0);
    return PCB_OK();
#endif //platforms
}

PCB_Status PCB_Process_checkExit(PCB_Process* p) {
    PCB_CHECK_SELF(p, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_WINDOWS
    switch(WaitForSingleObject(p->handle, 0)) {
      case WAIT_FAILED:   return PCB_STATUS_NATIVE_SYSTEM_API();
      case WAIT_TIMEOUT:  return PCB_OK(false);
      case WAIT_OBJECT_0: return PCB_OK(true);
      default: PCB_Unreachable;
    }
#elif PCB_PLATFORM_POSIX
    pid_t id = waitpid(p->handle, &p->status, WNOHANG);
    if(id == -1) return PCB_STATUS_NATIVE_SYSTEM_API();
    if(id == 0) return PCB_OK(false); //no child changed state
    if(WIFEXITED(p->status) || WIFSIGNALED(p->status)) {
        return PCB_OK(true);
    }
    return PCB_OK(false);
#endif //platforms
}

PCB_Status PCB_Process_getExitCode(const PCB_Process *p) {
    PCB_CHECK_SELF(p, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
#if PCB_PLATFORM_WINDOWS
    DWORD exitCode;
    if(!GetExitCodeProcess(p->handle, &exitCode))
        return PCB_STATUS_NATIVE_SYSTEM_API();
    bool abnormalExit =
        exitCode == STATUS_ACCESS_VIOLATION ||
        exitCode == STATUS_HEAP_CORRUPTION;
    if(abnormalExit) {
        const char* cause = NULL;
        switch(exitCode) {
          case STATUS_ACCESS_VIOLATION: cause = "Memory access violation"; break;
          case STATUS_HEAP_CORRUPTION:  cause = "Heap corruption"; break;
          default: PCB_Unreachable;
        }
        PCB_log(
            PCB_LOGLEVEL_ERROR, "Process %u exited abnormally: %s",
            (uint32_t)GetProcessId(p->handle), cause
        );
    }
    return PCB_OK(exitCode);
#elif PCB_PLATFORM_POSIX
    if(WIFEXITED(p->status)) return PCB_OK((unsigned int)WEXITSTATUS(p->status));
    if(WIFSIGNALED(p->status)) {
        unsigned int signal = WTERMSIG(p->status);
        const char* cause = NULL;
        switch(signal) {
          case SIGABRT: cause = "Aborted"; break;
          case SIGBUS:  cause = "Bus error"; break;
          case SIGFPE:  cause = "Floating point exception"; break;
          case SIGILL:  cause = "Illegal instruction"; break;
          case SIGKILL: cause = "Killed"; break;
          case SIGPIPE: cause = "Broken pipe"; break;
          case SIGSEGV: cause = "Segmentation fault"; break;
          case SIGQUIT: cause = "Quit"; break;
          case SIGSYS:  cause = "Bad system call"; break;
          case SIGTRAP: cause = "Trace/breakpoint trap"; break;
          default: break; //the rest may or may not be considered "normal"
        }
        if(cause != NULL) PCB_log(
            PCB_LOGLEVEL_ERROR, "Process %u exited abnormally: %s",
            (uint32_t)p->handle, cause
        );
        return PCB_OK(signal + 256);
    }
    return PCB_OK((uint32_t)-1);
#else
    return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
#endif //platforms
}

void PCB_Process_destroy(PCB_Process* p) {
    if(p == NULL) return;
#if PCB_PLATFORM_WINDOWS
    CloseHandle(p->handle);
#elif PCB_PLATFORM_POSIX
    p->status = 0;
#if PCB_PLATFORM_LINUX
    if(p->pidfd >= 0) { close(p->pidfd); p->pidfd = -1; }
#endif //pidfd
#endif //platforms
    p->handle = PCB_PROCESS_INVALID_HANDLE;
}

int PCB_Processes_waitForAny(PCB_Processes* ps) {
    PCB_CHECK_SELF(ps, (PCB_ClearError(), errno = EFAULT, -1) );
    if(ps->length == 0) return -1;
    PCB_Vec_enumerate(ps, i, v, it, const PCB_Process) {
        if(!PCB_Process_isValid(it.v)) return -(int)it.i - 2;
    }
#if PCB_PLATFORM_WINDOWS
    PCB_static_assert(sizeof(PCB_Process) == sizeof(HANDLE), "New member field, cannot cast to HANDLE*");
    const HANDLE* handles = (const HANDLE*)ps->data;
    if(ps->length <= MAXIMUM_WAIT_OBJECTS) {
        DWORD status = WaitForMultipleObjects(
            (DWORD)ps->length, handles, FALSE, INFINITE
        );
        if(status == WAIT_FAILED) return -1;
        return (int)(status - WAIT_OBJECT_0);
    }
    while(true) {
        for(size_t i = 0; i < ps->length; i += MAXIMUM_WAIT_OBJECTS) {
            DWORD n = (DWORD)(ps->length - i);
            if(n > MAXIMUM_WAIT_OBJECTS) n = MAXIMUM_WAIT_OBJECTS;
            DWORD status = WaitForMultipleObjects(n, handles + i, FALSE, 0);
            switch(status) {
              case WAIT_FAILED:  return -1;
              case WAIT_TIMEOUT: continue;
              default: break;
            }
            //WAIT_ABANDONED should not be possible as it applies to mutexes.
            return (int)(status - WAIT_OBJECT_0 + i);
        }
        if(ps->poll_us == 0) Sleep(0);
        else Sleep((DWORD)(ps->poll_us/1000 + (ps->poll_us%1000 != 0)));
    }
    PCB_Unreachable;
#elif PCB_PLATFORM_POSIX
#if PCB_PLATFORM_LINUX
    if(PCB__Linux_has_pidfd()) do {
        struct pollfd *polls = (struct pollfd*)PCB_temp_alloc(ps->length*sizeof(*polls));
        if(polls == NULL) break; //try checkExit-based polling
        for(size_t i = 0; i < ps->length; i++) {
            polls[i].fd = ps->data[i].pidfd;
            polls[i].events = POLLIN;
        }
        int exited;
    retry:
        exited = -1;
        if(poll(polls, ps->length, -1/*infinite*/) > 0) {
            while(!(polls[++exited].revents & POLLIN)) {}
            //Reap the exited child.
            (void)PCB_Process_wait(&ps->data[exited]);
        } else switch(errno) {
          case EINTR: goto retry;
          default: break;
        }
        PCB_temp_free(polls);
        return exited;
    } while(0);
#endif //pidfd
    while(true) {
        for(size_t i = 0; i < ps->length; i++) {
            PCB_Status st = PCB_Process_checkExit(&ps->data[i]);
            if(!PCB_ISOK(st)) return -1;
            if(st.code) return (int)i;
        }
        struct timespec t;
        if(ps->poll_us > 1000000) {
            t.tv_sec  = (PCB_ssize_t)(ps->poll_us/1000000);
            t.tv_nsec = (int)(ps->poll_us%1000000 * 1000);
        } else {
            t.tv_nsec = (PCB_ssize_t)(ps->poll_us * 1000);
            t.tv_sec  = 0;
            if(t.tv_nsec == 0) t.tv_nsec = 1000000;
        }
        nanosleep(&t, NULL);
    }
    PCB_Unreachable;
#else
    return -1;
#endif //platforms
}

int PCB_Processes_waitForRange(
    PCB_Processes* PCB_restrict ps,
    size_t start,
    size_t end
) {
    PCB_CHECK_SELF(ps, (PCB_ClearError(), errno = EFAULT, -1) );
    PCB_CHECK(end > ps->length || start >= end, (PCB_ClearError(), errno = EINVAL, -1) );
    PCB_Vec_enumerate(ps, i, v, it, const PCB_Process) {
        if(!PCB_Process_isValid(it.v)) return -(int)it.i - 2;
    }
    for(size_t i = start; i < end; i++) {
        PCB_Process* p = &ps->data[i];
        PCB_Status st = PCB_Process_wait(p);
        if(!PCB_ISOK(st)) {
            //this is an annoying way to signal which entry errored out,
            //but the only one without using any additional structures.
            return -(int)i - 2;
        }
    }
    return 0;
}

int PCB_Processes_waitForAll(PCB_Processes* processes) {
    return PCB_Processes_waitForRange(processes, 0, processes->length);
}

#if PCB_PLATFORM_WINDOWS
static bool PCB__envnamecmp(const wchar_t *var, const wchar_t *target, size_t targetlen) {
    const wchar_t *v = var;
    while(*v != '=') {++v;}
    if((size_t)(v - var) != targetlen) return false;
    return _wcsnicmp(var, target, targetlen) == 0;
}

static bool PCB__ShellCommand_setup_var(PCB_WString *env, const wchar_t *var) {
    const wchar_t *varcur = var, *cursor = env->data;
    for(; *varcur && *varcur != '='; ++varcur) {}
    if(*varcur == '\0') { //no '=', remove this variable
        const size_t varnamelen = (size_t)(varcur - var);
        while(*cursor) {
            size_t l = PCB_wcslen(cursor) + 1;
            if(!PCB__envnamecmp(cursor, var, varnamelen)) {
                cursor += l;
            } else {
                PCB_WString_remove_range(env, (size_t)(cursor - env->data), l);
                break;
            }
        } //to-be-removed variables that are not found are simply ignored
    } else { //'=', add or replace this variable
        const size_t varnamelen = (size_t)(varcur - var);
        PCB_WStringView varsv = {var, varnamelen + PCB_wcslen(varcur) + 1};
        while(true) {
            size_t l = PCB_wcslen(cursor) + 1;
            if(!PCB__envnamecmp(cursor, var, varnamelen)) {
                cursor += l;
                if(*cursor) continue;
                return PCB_WString_append_sv(env, varsv); //`var` not found, add it
            }
            return PCB_WString_replace_range(env, (size_t)(cursor - env->data), l, varsv);
        }
    }
    return true;
}

PCB_Unused //Will use when command's argv starts using `FS_char`s (required for CreateProcessW).
static bool PCB__ShellCommand_setup_env(PCB_WString *buf, PCB_FS_CStringsView vars) {
    if(vars.length == 0) return true;
    if(vars.data[vars.length-1] == NULL) {
        //Adds a '\0' at the end, even if `buf` is empty.
        //This ensures that if `vars` only contains NULLs, `buf` will contain
        //a '\0', which is an empty environment.
        if(!PCB_WString_append_chars(buf, 'A'/*any char will suffice*/, 0))
            return false;
    } else {
        wchar_t *env_system = GetEnvironmentStringsW(), *cursor;
        if(env_system == NULL) return false;
        for(cursor = env_system; *cursor;) {
            size_t varsize = PCB_wcslen(cursor) + 1;
            cursor += varsize;
        }
        bool ok = PCB_WString_append_sv(
            buf,
            PCB_WStringView_from_parts(env_system, (size_t)(cursor - env_system + 1))
        );
        FreeEnvironmentStringsW(env_system);
        if(!ok) return ok;
    }
    while(vars.length > 0) {
        const wchar_t *var = PCB_SHIFT_UNCHECKED(vars.length, vars.data);
        if(var == NULL) break;
        if(!PCB__ShellCommand_setup_var(buf, var)) return false;
    }
    return true;
}
#elif PCB_PLATFORM_POSIX
static bool PCB__envnamecmp(const char *var, const char *target, size_t targetlen) {
    const char *v = var;
    while(*v != '=') {++v;}
    if((size_t)(v - var) != targetlen) return false;
    return PCB_memcmp(var, target, targetlen) == 0;
}

static char* const* PCB__ShellCommand_setup_env(
    PCB_FS_CStringsView vars, PCB_RWEBuffer *buf
) {
    extern char **environ;
    char **env, **envp;
    if(vars.length == 0) {
        //exec doesn't tolerate a NULL envp, use the empty one.
        static char *const emptyenv[1] = {NULL};
        if(environ != NULL) return environ;
        return emptyenv;
    }
    if(vars.data[vars.length-1] == NULL)
        return (char* const*)vars.data;

    size_t env_size = 0, env_cap;
    for(envp = environ; *envp; ++envp, ++env_size) {}

    //`buf` was allocated in the temporary arena, which guarantees
    //alignment of at least `sizeof(void*)`.
    while(buf->length%sizeof(void*) != 0) { ++buf->length; }
    if(buf->length + (env_size+1)*sizeof(char*) > buf->capacity) return NULL;

    env = (char**)((char*)buf->data + buf->length);
    buf->length += (env_size+1)*sizeof(char*);
    PCB_memcpy(env, environ, (env_size+1)*sizeof(char*));
    env_cap = env_size;

    while(vars.length > 0) {
        const char *var = PCB_SHIFT_UNCHECKED(vars.length, vars.data), *cursor;
        if(var == NULL) break;
        envp = env;
        for(cursor = var; *cursor && *cursor != '='; ++cursor) {}
        for(; *envp; ++envp)
            if(PCB__envnamecmp(*envp, var, (size_t)(cursor - var)))
                break;

        if(*envp) { //found
            if(*cursor == '\0') { //no '=', remove
                *envp = env[--env_size];
                env[env_size] = NULL;
            } else { //found, replace it
                *envp = (char*)var;
            }
        } else { //not found
            if(*cursor == '\0') continue; //no '=', ignore
            if(env_size == env_cap) {
                if(buf->length + sizeof(char*) > buf->capacity) return NULL;
                buf->length += sizeof(char*);
                ++env_cap;
            }
            env[env_size++] = (char*)var;
            env[env_size] = NULL;
        }
    }
    return env;
}

static const char* PCB__ShellCommand_get_abspath(const char *path, PCB_RWEBuffer *buf) {
    size_t path_bytes = PCB_strlen(path) + 1, cwdlen;
    char *cwd = getcwd((char*)buf->data + buf->length, buf->capacity - buf->length);
    if(cwd == NULL) return NULL;
    cwdlen = PCB_strlen(cwd);
    buf->length += cwdlen;
    if(cwd[cwdlen-1] != '/') {
        cwd[cwdlen++] = '/';
        ++buf->length;
    }
    if(buf->length + path_bytes > buf->capacity) goto nomem;
    buf->length += path_bytes;
    PCB_memcpy(cwd + cwdlen, path, path_bytes);
    //Let the kernel normalize the path.
    return cwd;
nomem:
    errno = ENOMEM;
    return NULL;
}

static const char* PCB__get_PATH(void) {
    extern char **environ;
    for(char **envp = environ; *envp; ++envp)
        if(PCB__envnamecmp(*envp, "PATH", 4)) return *envp + 5;
    return NULL;
}

//NOTE: This function should only run inside the forked child process.
static int PCB__ShellCommand_run_POSIX(PCB_ShellCommand *cmd, PCB_RWEBuffer buf) {
    PCB_StringView file;
    if(cmd->program_path == NULL) file = PCB_StringView_from_cstr(cmd->argv.data[0]);
    else file = PCB_StringView_from_cstr(cmd->program_path);
    int result = ENOENT;
    bool eacces = false;
    bool search_in_PATH = PCB_StringView_findCharFrom_cstr(file, "/").length == 0;

    char *const *envp = PCB__ShellCommand_setup_env(cmd->env, &buf);
    if(envp == NULL) return ENOMEM;
    if(cmd->redirects != NULL) {
        const PCB_Stdio_Handles *r = cmd->redirects;
        PCB_File fs[3] = {r->in, r->out, r->err};
        for(int fd = 0, e; fd <= 2; fd++) {
            if(fs[fd].handle < 0) continue;
        retry:
            if(dup2(fs[fd].handle, fd) < 0) switch(e = errno) {
              case EINTR: goto retry;
              default: return e;
            }
        }
        //Close the now dup2(2)ed file, otherwise it will leak after exec.
        //May be later reimplemented using `close_range` syscall to close
        //everything after stderr as 1 syscall.
        for(int i = 0; i <= 2; i++) if(fs[i].handle >= 2) PCB_File_close(fs[i]);
    }

    if(cmd->cwd != NULL) {
        if(PCB_isAbsolutePath(file.data) || search_in_PATH) {
            if(chdir(cmd->cwd) < 0) return errno;
        } else if(PCB__POSIX_has_fexecve()) {
#if PCB_PLATFORM_LINUX
            int fd = open(file.data, O_PATH | O_CLOEXEC);
#else
            int fd = open(file.data, O_EXEC | O_CLOEXEC);
#endif //Linux doesn't have O_EXEC
            if(fd < 0) return errno;
            if(chdir(cmd->cwd) < 0) return errno;
            //TODO: runtime linking for fexecve
            fexecve(fd, (char* const*)cmd->argv.data, envp);
            return errno;
        } else {
            //This replacement is safe because, if we got here, `search_in_PATH`
            //was false, so `file.length` doesn't need to be updated.
            file.data = PCB__ShellCommand_get_abspath(file.data, &buf);
            if(file.data == NULL) return errno;
            if(chdir(cmd->cwd) < 0) return errno;
        }
    }

    if(!search_in_PATH) {
        execve(file.data, (char* const*)cmd->argv.data, envp);
        return errno;
    }

    const char *PATH = PCB__get_PATH();
    if(PATH == NULL) {
#ifdef __GLIBC__
        size_t n = confstr(_CS_PATH, NULL, 0);
        if(buf.length + n > buf.capacity) return ENOMEM;
        char *dummy = (char*)buf.data + buf.length;
        buf.length += n;
        confstr(_CS_PATH, dummy, n);
        PATH = dummy;
#else
        //Preferrably we'd use `confstr`, but it's not async signal safe
        //under other implementations.
        //Fallback to a sane default used by other libcs anyway.
        PATH = "/bin:/usr/bin";
#endif
    }
    PCB_StringSlice filepath = PCB_ZEROED;
    PCB_StringView path = {PATH, PCB_strlen(PATH)+1};
    const PCB_StringView colon = {":", 2/*include the '\0'*/};
    while(true) {
        size_t path_bytes, comp_len;
        PCB_StringView comp_end = PCB_StringView_findCharFrom(path, colon);
        PCB_assert(comp_end.data != NULL);

        comp_len = (size_t)(comp_end.data - path.data);
        path_bytes = comp_len + 1/*'/'*/ + file.length+1/*'\0'*/;
        if(path_bytes > filepath.length) {
            size_t delta = path_bytes - filepath.length;
            if(buf.length + delta > buf.capacity) return ENOMEM;
            if(filepath.data == NULL) filepath.data = (char*)buf.data + buf.length;
            buf.length += delta;
            filepath.length += delta;
        }
        PCB_memcpy(filepath.data, path.data, comp_len);
        filepath.data[comp_len] = '/';
        //If the component is empty (for example ":/usr/bin:..."), overwrite
        //the just inserted '/'.
        PCB_memcpy(filepath.data + comp_len + (comp_len > 0), file.data, file.length+1);
        path = PCB_StringView_shift(comp_end);

        execve(filepath.data, (char* const*)cmd->argv.data, envp);
        switch(result = errno) {
          case EACCES: eacces = true; //fallthrough
          case ENOENT:
          case ENOTDIR:
            break;
          default:
            return result;
        }
        if(!*comp_end.data) break;
    }
    return eacces ? EACCES : result;
}
#endif //platforms

PCB_Status PCB_ShellCommand_runBg(PCB_ShellCommand *cmd, PCB_Process *p) {
    PCB_CHECK_SELF(cmd, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_NULL(p,   PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));

    *p = PCB_Process_init();
    if(cmd->argv.data == NULL || cmd->argv.length < 1)
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
#if PCB_PLATFORM_WINDOWS
    STARTUPINFOW startupinfo  = PCB_ZEROED; startupinfo.cb = sizeof(startupinfo);
    PROCESS_INFORMATION pInfo = PCB_ZEROED;

    PCB_WString cmdline = PCB_ZEROED, environment_block = PCB_ZEROED;
    PCB_Status st = PCB_ShellCommand_render(cmd, &cmdline);
    if(!PCB_ISOK(st)) {
        PCB_WString_destroy(&cmdline);
        return st;
    }
    if(PCB_String_isEmpty(&cmdline)) {
        PCB_WString_destroy(&cmdline);
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
    }
    if(!PCB__ShellCommand_setup_env(&environment_block, cmd->env)) {
        PCB_WString_destroy(&cmdline);
        return PCB_CERR_NOMEM;
    }
    if(cmd->redirects != NULL) {
        const PCB_Stdio_Handles *r = cmd->redirects;
        HANDLE i = r->in.handle, o = r->out.handle, e = r->err.handle;
        if(i == INVALID_HANDLE_VALUE || i == NULL) i = GetStdHandle(STD_INPUT_HANDLE);
        if(o == INVALID_HANDLE_VALUE || o == NULL) o = GetStdHandle(STD_OUTPUT_HANDLE);
        if(e == INVALID_HANDLE_VALUE || e == NULL) e = GetStdHandle(STD_ERROR_HANDLE);
        startupinfo.hStdInput  = i;
        startupinfo.hStdOutput = o;
        startupinfo.hStdError  = e;
        startupinfo.dwFlags |= STARTF_USESTDHANDLES;
    }

    BOOL success = CreateProcessW(
        cmd->program_path,
        cmdline.data,
        NULL, //Process security attributes
        NULL, //Thread security attributes
        true, //Inherit handles
        CREATE_UNICODE_ENVIRONMENT, //Process creation flags
        environment_block.data,
        cmd->cwd,
        &startupinfo,
        &pInfo
    );
    PCB_WString_destroy(&cmdline);
    PCB_WString_destroy(&environment_block);
    if(!success) {
        DWORD e = GetLastError();
        switch(e) {
          case ERROR_FILE_NOT_FOUND:
            return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
          default:
            return PCB_STATUS(PCB_STATUS_DOMAIN_WINAPI, e);
        }
    }
    CloseHandle(pInfo.hThread);
    p->handle = pInfo.hProcess;
    return PCB_OK();
#elif PCB_PLATFORM_POSIX
    //Forces allocation if the temporary arena is not allocated.
    PCB_Arena* tmp_arena = PCB_temp_get();
    //After a fork, the child cannot safely allocate any memory, in particular
    //from malloc as its state may be corrupted. mmap is also off the table
    //as it's not async signal safe.
    //At the same time, the parent can't safely measure how much memory the
    //child needs as it requires interacting with the environment, which may
    //be concurrently modified.
    //We are therefore left with no choice but to guess.
    PCB_RWEBuffer tmpbuf;
    tmpbuf.length = 0;
    if(tmp_arena != NULL) {
        PCB_Arena_alloc_whole(tmp_arena, &tmpbuf.data, &tmpbuf.capacity);
    } else {
        tmpbuf.data = NULL;
        tmpbuf.capacity = 0;
    }
    //the caller may depend on the lack of null termination afterwards
    bool hadNullLast = true;
    if(cmd->argv.data[cmd->argv.length - 1] != NULL) {
        PCB_ShellCommand_append_arg(cmd, NULL);
        hadNullLast = false;
    }
    PCB_Status result = PCB_OK();
    //checking what error has occured in the child is impossible with fork(2) without some IPC
    int tmpPipe[2] = {-1, -1}, code;
    PCB_ssize_t r = -1;
    if(pipe(tmpPipe) < 0) { //can only fail with fd limit reached
        result = PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)errno);
        goto end;
    }
    if(fcntl(tmpPipe[1], F_SETFD, FD_CLOEXEC) < 0) { //should not happen
        result = PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)errno);
        goto end;
    }
#if PCB_PLATFORM_LINUX
    if(PCB__Linux_has_pidfd()) {
        struct clone_args a = PCB_ZEROED;
        a.flags = CLONE_PIDFD;
        a.pidfd = (__u64)(uintptr_t)&p->pidfd;
        a.exit_signal = SIGCHLD;
        p->handle = (pid_t)syscall(SYS_clone3, &a, sizeof(a));
    } else {
        p->handle = fork();
    }
#else
    p->handle = fork();
#endif //pidfd
    if(p->handle < 0) {
        result = PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)errno);
        goto end;
    } else if(p->handle == 0) {
        close(tmpPipe[0]);
        code = PCB__ShellCommand_run_POSIX(cmd, tmpbuf);
        write(tmpPipe[1], &code, sizeof(code));
        _exit(255);
    }
    close(tmpPipe[1]); tmpPipe[1] = -1;
repeat:
    r = read(tmpPipe[0], &code, sizeof(code));
    if(r < 0) {
        if(errno == EINTR) goto repeat;
        PCB_Unreachable; //at least it should be...
    } else if(r > 0) {
        //Exactly sizeof(int) bytes were written, which should be atomically
        //updated in kernel structures. If not...well...
        PCB_assert(r == sizeof(code));
        errno = code;
        switch(code) {
          case ENOENT: result = PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES); break;
          default:     result = PCB_STATUS(PCB_STATUS_DOMAIN_POSIX, (unsigned int)code); break;
        }
    } //0 means nothing was written and no error has occured
end:
    PCB_Arena_free(tmp_arena, tmpbuf.data);
    if(tmpPipe[1] >= 0) close(tmpPipe[1]);
    if(tmpPipe[0] >= 0) close(tmpPipe[0]);
    if(!PCB_ISOK(result)) {
#if PCB_PLATFORM_LINUX
        if(p->pidfd >= 0) { close(p->pidfd); p->pidfd = -1; }
#endif
        if(p->handle > 0) waitpid(p->handle, NULL, 0); //reap the child on error
        p->handle = -1;
    }
    if(!hadNullLast) --cmd->argv.length;
    return result;
#endif //platform-dependent way of running a shell command
}

PCB_Status PCB_ShellCommand_runAndWait(PCB_ShellCommand *cmd) {
    PCB_Status result;
    PCB_CHECK_SELF(cmd, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    if(cmd->argv.length < 1) return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);

    PCB_Process process;
    result = PCB_ShellCommand_runBg(cmd, &process);
    if(!PCB_ISOK(result)) return result;
    result = PCB_Process_wait(&process);
    if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Failed to wait for shell command to exit");
        return result;
    }
    result = PCB_Process_getExitCode(&process);
    PCB_Process_destroy(&process);
    return result;
}

PCB_Status PCB_ShellCommand_render(
    const PCB_ShellCommand *command, PCB_FS_String *buf
) {
    PCB_CHECK_SELF(command, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_SELF(buf, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    //other whitespace characters are nonsensical inside a shell command...right?
    const PCB_FS_StringView WSP = PCB_FS_SV_LIT(PCB_FS_LIT(" \t\v"));
    const PCB_FS_StringView ESCAPE = PCB_FS_SV_LIT(PCB_FS_LIT("\"\'"));

    PCB_Status result = PCB_CERR_NOMEM;
    size_t start_len = buf->length;
    PCB_FS_CStringsView cv = PCB_View_Vec_A(&command->argv);
    if(PCB_Vec_isEmpty(&cv)) return PCB_OK();
    //a heuristic prediction to minimize reallocs
    if(!PCB_FS_String_reserve(buf, 8 * cv.length)) goto error;
    PCB_Vec_enumerate(&cv, i, v, it, const PCB_FS_char* const) {
        if(*it.v == NULL) {
            //allow multiple NULLs at the end of `command` everywhere for portability
            for(size_t j = it.i+1; j < cv.length; j++) {
                if(cv.data[j] == NULL) continue;
                result = PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT);
                goto error;
            }
            break;
        }
        PCB_FS_StringView arg = PCB_FS_StringView_from_cstr(*it.v);
        PCB_FS_StringView sv = PCB_FS_StringView_findCharFrom_n(arg, WSP, 1);
        bool needs_quotes = !PCB_String_isEmpty(&sv);
        if(needs_quotes)
            if(!PCB_FS_String_append_chars(buf, '"', 1)) goto error;
        while(arg.length > 0) {
            sv = PCB_FS_StringView_findCharFrom_n(arg, ESCAPE, 1);
            if(PCB_String_isEmpty(&sv)) {
                if(!PCB_FS_String_append_sv(buf, arg)) goto error;
                break;
            }
            size_t l = (size_t)(sv.data - arg.data);
            PCB_FS_StringView all_before_escaped_char = {arg.data, l};
            if(!PCB_FS_String_append_sv(buf, all_before_escaped_char)) goto error;
            if(!PCB_FS_String_append_chars(buf, '\\', 1)) goto error;
            sv.length = 1;
            if(!PCB_FS_String_append_sv(buf, sv)) goto error;
            arg.data   += l + 1;
            arg.length -= l + 1;
        }
        if(needs_quotes)
            if(!PCB_FS_String_append_chars(buf, '"', 1)) goto error;

        if(!PCB_FS_String_append_chars(buf, ' ', 1)) goto error;
    }
    PCB_FS_String_pop(buf); //remove trailing ' '
    return PCB_OK();
error:
    PCB_FS_String_resize(buf, start_len);
    return result;
}
#endif //PCB_IMPLEMENTATION_PROCESS



//Section 3.6: other platform-independent stuff
#ifdef PCB_IMPLEMENTATION_ARENA
struct PCB_Arena_Mark {
    size_t length;
    size_t lengths[1];
};

#define PCB__Arena_forEach_node(cur, next)                      \
for(PCB_Arena_Prefix                                            \
        *cur  = (PCB_Arena_Prefix*)arena,                       \
        *next = (PCB_Arena_Prefix*)cur->next;                   \
    cur != NULL;                                                \
    cur  = next,                                                \
    next = next == NULL ? NULL : (PCB_Arena_Prefix*)next->next  \
)

static PCB_ForceInline char* PCB__Arena_start(PCB_Arena_Prefix* a) {
    return (char*)a + sizeof(*a);
}

static PCB_ForceInline void* PCB__Arena_cur(PCB_Arena_Prefix* a) {
    return PCB__Arena_start(a) + a->length*sizeof(void*);
}

static PCB_ForceInline char* PCB__Arena_end(PCB_Arena_Prefix* a) {
    return PCB__Arena_start(a) + a->capacity*sizeof(void*);
}

//Only safe if `a` comes from `PCB__Arena_ptrnode` and neither are NULL.
static PCB_ForceInline size_t PCB__Arena_offsetof(PCB_Arena_Prefix* a, void* ptr) {
    return (size_t)((char*)ptr - PCB__Arena_start(a))/sizeof(void*);
}

//size rounded up to a multiple of pointer size
static inline PCB_ConstFn size_t PCB__Arena_ceil(size_t size) {
    return (size + sizeof(void*) - 1) & ~(sizeof(void*) - 1);
}

static inline size_t PCB__Arena_nodes(PCB_Arena_Prefix* current) {
    PCB_Arena_Prefix* next = (PCB_Arena_Prefix*)current->next;
    size_t i = 1;
    while(next != NULL) {
        ++i;
        current = next;
        next = (PCB_Arena_Prefix*)next->next;
    }
    return i;
}

//node that houses `mark`
static inline PCB_Arena_Prefix* PCB__Arena_marknode(
    PCB_Arena* arena, PCB_Arena_Mark* mark
) {
    const size_t marklen = sizeof(mark->length) + mark->length * sizeof(mark->lengths[0]);
    const uintptr_t m = (uintptr_t)mark;
    PCB__Arena_forEach_node(current, next) {
        const uintptr_t start = (uintptr_t)(void*)PCB__Arena_start(current);
        const uintptr_t end   = (uintptr_t)(void*)PCB__Arena_end(current);
        if(m >= start && m + marklen <= end) return current;
    }
    return NULL;
}

static inline void PCB__Arena_restore(PCB_Arena* arena, PCB_Arena_Mark* mark) {
    PCB_Arena_Prefix* cur  = (PCB_Arena_Prefix*)arena;
    PCB_Arena_Prefix* next = (PCB_Arena_Prefix*)cur->next;
    //NOTE: this code assumes the number of nodes in `arena` cannot be
    //`< mark->length`, which may not hold true if `arena` gains the capability
    //of dropping nodes
    for(size_t i = 0; i < mark->length; i++) {
        next = (PCB_Arena_Prefix*)cur->next;
        //Suppose the following history: ([x] -> buffer placed in node x)
        //alloc_1[2], mark[1], free_1, restore
        //In such case `cur->length` will be smaller than `mark->length`
        //on restore, so assigning old value would leak.
        if(cur->length > mark->lengths[i]) {
            cur->length = mark->lengths[i];
#ifdef __SANITIZE_ADDRESS__
            ASAN_POISON_MEMORY_REGION(
                PCB__Arena_cur(cur),
                (cur->capacity - cur->length)*sizeof(void*)
            );
#endif //ASan
        }
        cur = next;
    }
    //if new nodes were allocated after `mark`'s creation, they should be reset
    if(next != NULL) PCB_Arena_reset((PCB_Arena*)next);
}

static inline bool PCB__Arena_holds(PCB_Arena_Prefix* a, const void* ptr) {
    uintptr_t start = (uintptr_t)(void*)PCB__Arena_start(a);
    uintptr_t end   = (uintptr_t)(void*)PCB__Arena_end(a); // `<= end` or `< end`?
    return (uintptr_t)ptr >= start && (uintptr_t)ptr <= end;
}

static inline PCB_Arena_Prefix* PCB__Arena_ptrnode(PCB_Arena* arena, const void* ptr) {
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    while(a != NULL) {
        if(PCB__Arena_holds(a, ptr)) return a;
        a = (PCB_Arena_Prefix*)a->next;
    }
    return NULL;
}

/**
 * Computes the padding required, given `start`, so that
 * at least `reserve` units are available immediately prior and
 * alignment equal to `alignment` is guaranteed.
 *
 * In terms of arenas, it computes the padding from `start` required for
 * an allocation aligned to at least `alignment*sizeof(void*)` bytes, which reserves
 * `reserve*sizeof(void*)` bytes immediately prior to the allocation for metadata.
 *
 * The result is correct and well-defined even if `start` and `reserve` are 0.
 */
static inline PCB_ConstFn size_t PCB__Arena_pad(
    uintptr_t start, size_t alignment, size_t reserve
) {
    return reserve + alignment - ((size_t)start+reserve-1)%alignment - 1;
}

static PCB_ForceInline size_t PCB__Arena_meta_size(PCB_Arena_Prefix* a) {
#ifdef __SANITIZE_ADDRESS__
    (void)a;
    return sizeof(PCB_Arena_Alloc_Meta)/sizeof(void*);
#else
    return a->flags & PCB_ARENA_FLAG_ALLOC_META
        ? sizeof(PCB_Arena_Alloc_Meta)/sizeof(void*)
        : 0;
#endif //always leave poisoned redzones between allocations under ASan
}

static inline void PCB__Arena_store_meta(
    PCB_Arena_Prefix* a, void* data, size_t size, size_t pad
#ifdef PCB_ARENA_TRACE_LOC
    , const char* file, int line, const char* func
#endif //PCB_ARENA_TRACE_LOC
) {
    PCB_Arena_Alloc_Meta* meta = &a->last;
    if(a->flags & PCB_ARENA_FLAG_ALLOC_META)
        meta = (PCB_Arena_Alloc_Meta*)data;
    meta->size = size;
    meta->pad  = pad;
#ifdef PCB_ARENA_TRACE_LOC
    meta->file = file;
    meta->line = line;
    meta->func = func;
#endif //PCB_ARENA_TRACE_LOC
}

static void* PCB__Arena_realloc_new(
    PCB_Arena* arena, void* ptr, size_t size, PCB_Arena_Alloc_Meta* meta
) {
    void* new_ptr = NULL;
    if(meta->pad & (SIZE_MAX ^ (SIZE_MAX>>1))) { //explicit alignment was requested
        size_t alignment = 1;
        while((!((uintptr_t)ptr & alignment))) alignment <<= 1;
        new_ptr = PCB_Arena_aligned_alloc(arena, size*sizeof(void*), alignment);
    } else {
        new_ptr = PCB_Arena_alloc(arena, size*sizeof(void*));
    }
    if(new_ptr == NULL) return NULL;
    PCB_memcpy(new_ptr, ptr, meta->size*sizeof(void*));
    return new_ptr;
}

static inline void PCB__Arena_do_free(
    PCB_Arena_Prefix* a, size_t length, PCB_Arena_Alloc_Meta* meta
) {
    a->length = length - (meta->pad & ~(SIZE_MAX ^ (SIZE_MAX>>1)));
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(PCB__Arena_cur(a), (a->capacity - a->length) * sizeof(void*));
#endif //ASan
    if(a->flags & PCB_ARENA_FLAG_ALLOC_META) //NOTE: Poisoned by the caller
        a->length -= sizeof(*meta)/sizeof(void*);
    else
        a->last.size = a->last.pad = 0;
}

//TODO: would be better to somehow use ASan for these.
PCB_Noreturn static void PCB__Arena_diagnose_df(const char* func, void* ptr) {
    PCB_log(PCB_LOGLEVEL_FATAL, "%s: double free detected for %p.", func, ptr);
    PCB_abort();
}

PCB_Noreturn static void PCB__Arena_diagnose_uaf(const char* func, void* ptr) {
    PCB_log(PCB_LOGLEVEL_FATAL, "%s: use-after-free detected for %p.", func, ptr);
    PCB_abort();
}

static inline bool PCB__Arena_try_shrink_buf(
    PCB_Arena_Prefix* a, size_t size, PCB_Arena_Alloc_Meta* meta
) {
    if(size > meta->size) return false;
    size_t diff = meta->size - size;
    meta->size -= diff; a->length -= diff;
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(PCB__Arena_cur(a), diff*sizeof(void*));
#endif //ASan
    return true;
}

static inline bool PCB__Arena_try_expand_buf(
    PCB_Arena_Prefix* a, size_t size, PCB_Arena_Alloc_Meta* meta
) {
    size_t diff = size - meta->size;
    if(a->length + diff > a->capacity) return false;
#ifdef __SANITIZE_ADDRESS__
    ASAN_UNPOISON_MEMORY_REGION(PCB__Arena_cur(a), diff*sizeof(void*));
#endif //ASan
    meta->size += diff; a->length += diff;
    return true;
}

PCB_Arena* PCB_Arena_init(size_t size) {
    return PCB_Arena_init_ex(size, 0);
}

PCB_Arena* PCB_Arena_init_ex(size_t size, PCB_Arena_Flags flags) {
    PCB_CHECK(size == 0, NULL);
    size_t capacity = 1;
    while(capacity < size) capacity *= 2;
    capacity += sizeof(PCB_Arena_Prefix);
    void* mem = PCB_realloc(NULL, capacity);
    if(mem == NULL) {
#if PCB_PLATFORM_WINDOWS
        SetLastError(0);
#endif
        return NULL;
    }
    return PCB_Arena_init_in_ex(mem, capacity, flags);
}

PCB_Arena* PCB_Arena_init_in(void* mem, size_t memsize) {
    return PCB_Arena_init_in_ex(mem, memsize, 0);
}

PCB_Arena* PCB_Arena_init_in_ex(void* mem, size_t memsize, PCB_Arena_Flags flags) {
    PCB_CHECK_NULL(mem, NULL);
    if(memsize <= sizeof(PCB_Arena_Prefix)) return NULL;
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)mem;
    a->length    = 0;
    a->capacity  = (memsize - sizeof(*a)) / sizeof(void*);
    a->next      = NULL;
    a->flags     = flags;
    a->last.size = a->last.pad = 0;
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(PCB__Arena_start(a), a->capacity*sizeof(void*));
#endif //ASan
    a->refcount = 1;
    return (PCB_Arena*)a;
}

#ifndef PCB_ARENA_TRACE_LOC
void* PCB_Arena_alloc(PCB_Arena* arena, size_t size) {
#else
void* PCB_Arena_alloc_loc(PCB_Arena* arena, size_t size, const char* file, int line, const char* func) {
#endif //PCB_ARENA_TRACE_LOC
    PCB_CHECK_SELF(arena, NULL);
    size = PCB__Arena_ceil(size);
    if(PCB_unlikely(size == 0)) return NULL;

    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    size /= sizeof(void*);
    const size_t meta = PCB__Arena_meta_size(a);
try_alloc:
    if(PCB_unlikely(a->length + size + meta > a->capacity)) {
        if(PCB_likely(a->next != NULL))  {
            a = (PCB_Arena_Prefix*)a->next;
            goto try_alloc;
        }
        size_t capacity = a->capacity;
        while(capacity < size + meta) capacity *= 2;
        a->next = PCB_Arena_init_ex(capacity*sizeof(void*), a->flags);
        if(a->next == NULL) return NULL;
        a = (PCB_Arena_Prefix*)a->next;
    }
    void* data = PCB__Arena_cur(a);
#ifdef __SANITIZE_ADDRESS__
    ASAN_UNPOISON_MEMORY_REGION(data, (size + meta) * sizeof(void*));
#endif //ASan
#ifndef PCB_ARENA_TRACE_LOC
    PCB__Arena_store_meta(a, data, size, 0);
#else
    PCB__Arena_store_meta(a, data, size, 0, file, line, func);
#endif //PCB_ARENA_TRACE_LOC
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(data, meta*sizeof(void*));
#endif //ASan
    a->length += size + meta;
    return (char*)data + meta*sizeof(void*);
}

#ifndef PCB_ARENA_TRACE_LOC
void* PCB_Arena_zalloc(PCB_Arena* arena, size_t size) {
    void* mem = PCB_Arena_alloc(arena, size);
#else
void* PCB_Arena_zalloc_loc(PCB_Arena* arena, size_t size, const char* file, int line, const char* func) {
    void* mem = PCB_Arena_alloc_loc(arena, size, file, line, func);
#endif //PCB_ARENA_TRACE_LOC
    if(mem != NULL) PCB_memset(mem, 0, size);
    return mem;
}

#ifndef PCB_ARENA_TRACE_LOC
void* PCB_Arena_aligned_alloc(PCB_Arena* arena, size_t size, size_t alignment) {
#else
void* PCB_Arena_aligned_alloc_loc(PCB_Arena* arena, size_t size, size_t alignment, const char* file, int line, const char* func) {
#endif //PCB_ARENA_TRACE_LOC
    PCB_CHECK_SELF(arena, NULL);
    if(alignment == 0) return NULL;
    const bool pow2 = (alignment & (alignment - 1)) == 0;
    if(PCB_unlikely(!pow2)) return NULL;
    if(PCB_unlikely(alignment % sizeof(void*) != 0)) return NULL;
    size = PCB__Arena_ceil(size);
    if(PCB_unlikely(size == 0)) return NULL;

    alignment /= sizeof(void*); //normalize to
    size      /= sizeof(void*); //internal units
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    const size_t meta = PCB__Arena_meta_size(a);
    void* data; size_t pad;
try_alloc:
    data = PCB__Arena_cur(a);
    pad = PCB__Arena_pad((uintptr_t)data / sizeof(void*), alignment, meta);
    if(PCB_unlikely(a->length + size + pad > a->capacity)) {
        if(PCB_likely(a->next != NULL)) {
            a = (PCB_Arena_Prefix*)a->next;
            goto try_alloc;
        }
        size_t capacity = a->capacity;
        while(capacity < size + meta + alignment) capacity *= 2;
        a->next = PCB_Arena_init_ex(capacity*sizeof(void*), a->flags);
        if(a->next == NULL) return NULL;
        a = (PCB_Arena_Prefix*)a->next;
        goto try_alloc;
    }
    data = (char*)data + (pad - meta) * sizeof(void*);
#ifdef __SANITIZE_ADDRESS__
    ASAN_UNPOISON_MEMORY_REGION(data, (size + meta) * sizeof(void*));
#endif //ASan
#ifndef PCB_ARENA_TRACE_LOC
    PCB__Arena_store_meta(a, data, size, (pad - meta) | /*sets MSB*/(SIZE_MAX ^ (SIZE_MAX>>1)));
#else
    PCB__Arena_store_meta(a, data, size, (pad - meta) | /*sets MSB*/(SIZE_MAX ^ (SIZE_MAX>>1)), file, line, func);
#endif //PCB_ARENA_TRACE_LOC
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(data, meta*sizeof(void*));
#endif //ASan
    a->length += size + pad;
    return (char*)data + meta*sizeof(void*);
}

#ifndef PCB_ARENA_TRACE_LOC
void* PCB_Arena_aligned_zalloc(PCB_Arena* arena, size_t size, size_t alignment) {
    void* mem = PCB_Arena_aligned_alloc(arena, size, alignment);
#else
void* PCB_Arena_aligned_zalloc_loc(PCB_Arena* arena, size_t size, size_t alignment, const char* file, int line, const char* func) {
    void* mem = PCB_Arena_aligned_alloc_loc(arena, size, alignment, file, line, func);
#endif //PCB_ARENA_TRACE_LOC
    if(mem != NULL) PCB_memset(mem, 0, size);
    return mem;
}

#ifndef PCB_ARENA_TRACE_LOC
bool PCB_Arena_alloc_whole(PCB_Arena* arena, void** ptr, size_t* size) {
#else
bool PCB_Arena_alloc_whole_loc(PCB_Arena* arena, void** ptr, size_t* size, const char* file, int line, const char* func) {
#endif //PCB_ARENA_TRACE_LOC
    PCB_CHECK_SELF(arena, false);
    PCB_CHECK_NULL(size, false);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;

    *size = 0;
    if(ptr != NULL) *ptr = NULL;
    const size_t meta = PCB__Arena_meta_size(a);
    const size_t end  = a->length + meta;
    if(end > a->capacity) return false;

    size_t s = a->capacity - end;
    *size = s * sizeof(void*);
    if(ptr != NULL && s > 0) {
        void* data = PCB__Arena_cur(a);
#ifdef __SANITIZE_ADDRESS__
        ASAN_UNPOISON_MEMORY_REGION(data, (s + meta) * sizeof(void*));
#endif //ASan
#ifndef PCB_ARENA_TRACE_LOC
        PCB__Arena_store_meta(a, data, s, 0);
#else
        PCB__Arena_store_meta(a, data, s, 0, file, line, func);
#endif //PCB_ARENA_TRACE_LOC
#ifdef __SANITIZE_ADDRESS__
        ASAN_POISON_MEMORY_REGION(data, meta*sizeof(void*));
#endif //ASan
        a->length = a->capacity;
        *ptr = (char*)data + meta*sizeof(void*);
    }
    return true;
}

PCB_Arena* PCB_Arena_next(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, NULL);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    return a->next;
}

size_t PCB_Arena_allocated(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, (size_t)-1);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    return a->length * sizeof(void*);
}

size_t PCB_Arena_allocatable(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, 0);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    return (a->capacity - a->length) * sizeof(void*);
}

size_t PCB_Arena_capacity(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, 0);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    return a->capacity * sizeof(void*);
}

//These are implemented separately because I don't trust the compiler to use tail recursion.
size_t PCB_Arena_allocated_all(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, (size_t)-1);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    size_t allocated = 0;
    do {
        allocated += a->length * sizeof(void*);
        a = (PCB_Arena_Prefix*)a->next;
    } while(a != NULL);
    return allocated;
}

size_t PCB_Arena_allocatable_all(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, 0);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    size_t allocatable = 0;
    do {
        allocatable += (a->capacity - a->length) * sizeof(void*);
        a = (PCB_Arena_Prefix*)a->next;
    } while(a != NULL);
    return allocatable;
}

size_t PCB_Arena_capacity_all(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, 0);
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    size_t capacity = 0;
    do {
        capacity += a->capacity * sizeof(void*);
        a = (PCB_Arena_Prefix*)a->next;
    } while(a != NULL);
    return capacity;
}

PCB_Arena_Flags PCB_Arena_flags(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, 0);
    return ((PCB_Arena_Prefix*)arena)->flags;
}

void PCB_Arena_ref(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena,);
    ++((PCB_Arena_Prefix*)arena)->refcount;
}

void PCB_Arena_unref(PCB_Arena* arena) {
    PCB_Arena_destroy(arena);
}

bool PCB_Arena_enable_allocMeta(PCB_Arena* arena, bool enable) {
    PCB_CHECK_SELF(arena, false);
    PCB__Arena_forEach_node(current, next) {
        if(current->length != 0) return false;
    }
    PCB__Arena_forEach_node(current, next) {
        if(enable)
            current->flags |=  PCB_ARENA_FLAG_ALLOC_META;
        else //how come does ~ change type to SIGNED int?!
            current->flags &= (PCB_Arena_Flags)~PCB_ARENA_FLAG_ALLOC_META;
    }
    return true;
}

bool PCB_Arena_enable_wned(PCB_Arena* arena, bool enable) {
    PCB_CHECK_SELF(arena, false);
    PCB__Arena_forEach_node(current, next) {
        if(enable)
            current->flags |=  PCB_ARENA_FLAG_WARN_NONEMPTY_ON_DESTROY;
        else //how come does ~ change type to SIGNED int?!
            current->flags &= (PCB_Arena_Flags)~PCB_ARENA_FLAG_WARN_NONEMPTY_ON_DESTROY;
    }
    return true;
}

PCB_Arena_Mark* PCB_Arena_mark(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, NULL);

    size_t i = PCB__Arena_nodes((PCB_Arena_Prefix*)arena);
    PCB_Arena_Mark* mark = (PCB_Arena_Mark*)PCB_Arena_alloc(
        arena, sizeof(mark->length) + i * sizeof(mark->lengths[0])
    );
    if(mark == NULL) return NULL;

    mark->length = i; i = 0;
    PCB__Arena_forEach_node(current, next) {
        mark->lengths[i++] = current->length;
    }
    return mark;
}

bool PCB_Arena_restore_to(PCB_Arena* arena, PCB_Arena_Mark* mark) {
    PCB_CHECK_SELF(arena, false);
    PCB_CHECK_NULL(mark, false);

    PCB_Arena_Prefix* marknode = PCB__Arena_marknode(arena, mark);
    if(marknode == NULL) return false; //likely user bug, maybe issue a diagnostic?
    PCB__Arena_restore(arena, mark);
    return true;
}

bool PCB_Arena_restore(PCB_Arena* arena, PCB_Arena_Mark* mark) {
    PCB_CHECK_SELF(arena, false);
    PCB_CHECK_NULL(mark, false);

    const size_t marklen = sizeof(mark->length) + mark->length * sizeof(mark->lengths[0]);
    PCB_Arena_Prefix* marknode = PCB__Arena_marknode(arena, mark);
    if(PCB_unlikely(marknode == NULL)) return false; //likely user bug, maybe issue a diagnostic?
    PCB__Arena_restore(arena, mark);
    //dealloc `mark` since we know it's the last thing that was allocated
    marknode->length -= marklen / sizeof(void*);
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(PCB__Arena_cur(marknode), marklen);
#endif //ASan
    //dealloc metadata before `mark`, if any
    const size_t meta = PCB__Arena_meta_size(marknode);
    marknode->length -= meta;
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(PCB__Arena_cur(marknode), meta*sizeof(void*));
#endif //ASan
    return true;
}

void PCB_Arena_free(PCB_Arena* arena, void* ptr) {
    PCB_CHECK_SELF(arena,);
    if(ptr == NULL) return;
    PCB_Arena_Prefix* a = PCB__Arena_ptrnode(arena, ptr);
    if(PCB_unlikely(a == NULL)) return; //likely user bug, maybe issue a diagnostic?

    size_t length = PCB__Arena_offsetof(a, ptr);
    if(PCB_unlikely(length >= a->length)) { PCB__Arena_diagnose_df(__func__, ptr); return; }
    PCB_Arena_Alloc_Meta* meta = &a->last;
    if(a->flags & PCB_ARENA_FLAG_ALLOC_META) {
        meta = (PCB_Arena_Alloc_Meta*)ptr - 1;
#ifdef __SANITIZE_ADDRESS__
        ASAN_UNPOISON_MEMORY_REGION(meta, sizeof(*meta));
#endif //ASan
    }
    //`ptr` was the last thing allocated, we can actually deallocate it.
    //Otherwise ignored.
    if(PCB_likely(length + meta->size == a->length)) PCB__Arena_do_free(a, length, meta);
#ifdef __SANITIZE_ADDRESS__
    if(a->flags & PCB_ARENA_FLAG_ALLOC_META)
        ASAN_POISON_MEMORY_REGION(meta, sizeof(*meta));
#endif //ASan
}

void* PCB_Arena_realloc(PCB_Arena* arena, void* ptr, size_t size) {
    if(ptr == NULL) return PCB_Arena_alloc(arena, size);
    PCB_CHECK_SELF(arena, NULL);

    size = PCB__Arena_ceil(size);
    if(PCB_unlikely(size == 0)) {
        PCB_log( //https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3621.txt
            PCB_LOGLEVEL_WARN, //recommends issuing a diagnostic.
            "%s called with size 0 and non-null pointer. "
            "ISO C does not standardize behavior of realloc functions for "
            "this combination of inputs. "
            "Will return null without freeing. Don't rely on this behavior.",
            __func__
        ); return NULL;
    }
    PCB_Arena_Prefix* a = PCB__Arena_ptrnode(arena, ptr);
    if(PCB_unlikely(a == NULL)) return NULL; //likely a user bug, maybe issue a diagnostic?

    //We have no way of knowing how much data to copy to a new allocation
    //if it has to be moved. Bail.
    if(!(a->flags & PCB_ARENA_FLAG_ALLOC_META)) return NULL;

    size /= sizeof(void*);
    size_t length = PCB__Arena_offsetof(a, ptr);
    if(PCB_unlikely(length >= a->length)) { PCB__Arena_diagnose_uaf(__func__, ptr); }
    PCB_Arena_Alloc_Meta* meta = (PCB_Arena_Alloc_Meta*)ptr - 1;
#ifdef __SANITIZE_ADDRESS__
    ASAN_UNPOISON_MEMORY_REGION(meta, sizeof(*meta));
#endif //ASan
    void* result;

    if(PCB_unlikely(meta->size == size)) PCB__return_defer(ptr);
    if(PCB_unlikely(length + meta->size != a->length)) { //Not the last thing allocated.
        //We can't shrink without introducing a hole, just leak the difference.
        if(meta->size > size) PCB__return_defer(ptr);
        //"Extend" by allocating new memory.
        //This leaks `ptr`, but nobody sane is going to use a linear
        //allocator with arbitrary lifetimes...right?
        PCB__return_defer(PCB__Arena_realloc_new(arena, ptr, size, meta));
    }
    if(PCB__Arena_try_shrink_buf(a, size, meta)) PCB__return_defer(ptr);
    if(PCB__Arena_try_expand_buf(a, size, meta)) PCB__return_defer(ptr);
    result = PCB__Arena_realloc_new(arena, ptr, size, meta);
    if(result == NULL) goto defer;
    PCB__Arena_do_free(a, length, meta);
defer:
#ifdef __SANITIZE_ADDRESS__
    ASAN_POISON_MEMORY_REGION(meta, sizeof(*meta));
#endif //ASan
    return result;
}

void PCB_Arena_reset(PCB_Arena* arena) {
    PCB_CHECK_SELF(arena, );
    PCB__Arena_forEach_node(current, next) {
        current->length = 0;
#ifdef __SANITIZE_ADDRESS__
        ASAN_POISON_MEMORY_REGION(
            PCB__Arena_start(current),
            current->capacity*sizeof(void*)
        );
#endif //ASan
    }
}

//Without `PCB_NoInline`, the compiler may inline it, complicating
//user debugging when we're compiled with optimizations.
PCB_NoInline void PCB__Arena_diagnose_ned(PCB_Arena* arena) {
    PCB_Arena_Prefix* a = (PCB_Arena_Prefix*)arena;
    PCB_log(
        PCB_LOGLEVEL_WARN,
        PCB_SIZE_FMT " bytes were not deallocated in %p",
        a->length*sizeof(void*), (void*)a
    );
    //No more info available without allocation metadata.
    if(!(a->flags & PCB_ARENA_FLAG_ALLOC_META)) return;
    for(size_t l = 0; l < a->length;) {
        PCB_Arena_Alloc_Meta* m = (PCB_Arena_Alloc_Meta*)(PCB__Arena_start(a) + l*sizeof(void*));
#ifdef __SANITIZE_ADDRESS__
        ASAN_UNPOISON_MEMORY_REGION(m, sizeof(*m));
#endif //ASan
        PCB_log(
            PCB_LOGLEVEL_WARN,
#ifdef PCB_ARENA_TRACE_LOC
            "%s:%d:%s: "
#endif //PCB_ARENA_TRACE_LOC
            PCB_SIZE_FMT " bytes",
#ifdef PCB_ARENA_TRACE_LOC
            m->file, (int)m->line, m->func,
#endif //PCB_ARENA_TRACE_LOC
            m->size*sizeof(void*)
        );
        l += m->size + (m->pad & ~(SIZE_MAX ^ (SIZE_MAX>>1))) + sizeof(*m)/sizeof(void*);
    }
}

void PCB_Arena_destroy(PCB_Arena* arena) {
    if(arena == NULL) return;
    PCB_Arena_Prefix* a    = (PCB_Arena_Prefix*)arena;
    PCB_Arena_Prefix* next = (PCB_Arena_Prefix*)a->next;
    do {
        PCB__logTrace("%s: refcount = %u", __func__, a->refcount);
        if(--a->refcount != 0) return;
        if(a->length != 0 && a->flags & PCB_ARENA_FLAG_WARN_NONEMPTY_ON_DESTROY)
            PCB__Arena_diagnose_ned((PCB_Arena*)a);
        PCB_free(a);
        a = next;
        if(a == NULL) break;
        next = (PCB_Arena_Prefix*)next->next;
    } while(1);
}

#ifdef PCB_HAS_STDIO_H
char* PCB_Arena_asprintf(PCB_Arena* arena, const char* fmt, ...) {
    PCB_CHECK_SELF(arena, NULL);
    PCB_CHECK_NULL(fmt, NULL);

    va_list args;
    va_start(args, fmt);
    char* str = PCB_Arena_vasprintf(arena, fmt, args);
    va_end(args);
    return str;
}

#ifdef PCB_HAS_VA_COPY
char* PCB_Arena_vasprintf(PCB_Arena* arena, const char* fmt, va_list ap) {
    PCB_CHECK_SELF(arena, NULL);
    PCB_CHECK_NULL(fmt, NULL);

    va_list args;
    va_copy(args, ap);
    const size_t req = (unsigned int)PCB_vsnprintf(NULL, 0, fmt, args) + 1;
    va_end(args);

    char* text = (char*)PCB_Arena_alloc(arena, req);
    if(text == NULL) return NULL;
    va_copy(args, ap);
    const size_t printed = (unsigned int)PCB_vsnprintf(text, req, fmt, args);
    PCB_assert(printed + 1 == req);
    va_end(args);
    return text;
}
#else
char* PCB_Arena_vasprintf(PCB_Arena* arena, const char* fmt, va_list ap) {
    (void)arena; (void)fmt; (void)ap;
    return NULL;
}
#endif //PCB_HAS_VA_COPY?
#else
char* PCB_Arena_asprintf(PCB_Arena* arena, const char* fmt, ...) {
    (void)arena; (void)fmt;
    return NULL;
}

char* PCB_Arena_vasprintf(PCB_Arena* arena, const char* fmt, va_list ap) {
    (void)arena; (void)fmt; (void)ap;
    return NULL;
}
#endif //PCB_HAS_STDIO_H?

char* PCB_Arena_strdup(PCB_Arena* arena, const char* str) {
    PCB_CHECK_SELF(arena, NULL);
    PCB_CHECK_NULL(str, NULL);
    size_t len = PCB_strlen(str) + 1; // '\0'
    char* text = (char*)PCB_Arena_alloc(arena, len*sizeof(*text));
    if(text == NULL) return NULL;
    PCB_memcpy(text, str, len*sizeof(*text));
    return text;
}

char* PCB_Arena_strndup(PCB_Arena* arena, const char* str, size_t n) {
    PCB_CHECK_SELF(arena, NULL);
    PCB_CHECK_NULL(str, NULL);
    size_t len = PCB_strnlen(str, n); //            '\0'
    char* text = (char*)PCB_Arena_alloc(arena, (len + 1)*sizeof(*text));
    if(text == NULL) return NULL;
    PCB_memcpy(text, str, len*sizeof(*text));
    text[len] = '\0'; //`str` may not end with '\0'
    return text;
}

wchar_t* PCBCALL PCB_Arena_wcsdup(PCB_Arena* arena, const wchar_t *str) {
    PCB_CHECK_SELF(arena, NULL);
    PCB_CHECK_NULL(str, NULL);
    size_t len = PCB_wcslen(str) + 1; // '\0'
    wchar_t *text = (wchar_t*)PCB_Arena_alloc(arena, len*sizeof(*text));
    if(text == NULL) return NULL;
    PCB_memcpy(text, str, len*sizeof(*text));
    return text;
}

wchar_t* PCB_Arena_wcsndup(PCB_Arena* arena, const wchar_t *str, size_t n) {
    PCB_CHECK_SELF(arena, NULL);
    PCB_CHECK_NULL(str, NULL);
    size_t len = PCB_wcsnlen(str, n); //                  '\0'
    wchar_t *text = (wchar_t*)PCB_Arena_alloc(arena, (len + 1)*sizeof(*text));
    if(text == NULL) return NULL;
    PCB_memcpy(text, str, len*sizeof(*text));
    text[len] = '\0'; //`str` may not end with '\0'
    return text;
}

#ifdef PCB_thread_local
static PCB_thread_local PCB_Arena* PCB__temp_arena = NULL;
#endif //TLS available?

PCB_Arena* PCB_temp_get(void) {
#ifdef PCB_thread_local
    PCB_Arena* a = PCB__temp_arena;
    if(a == NULL) {
        a = PCB_Arena_init_ex(
#ifdef PCB_TEMP_INITIAL_CAPACITY
            PCB_TEMP_INITIAL_CAPACITY,
#else
            (size_t)1 << 21, //2MiB
#endif //PCB_TEMP_INITIAL_CAPACITY?
            PCB_ARENA_FLAG_ALLOC_META | PCB_ARENA_FLAG_WARN_NONEMPTY_ON_DESTROY
        );
        if(a == NULL) {
            //This doesn't break strict aliasing rules.
            const uintptr_t ONE = 1;
            PCB_memcpy(&PCB__temp_arena, &ONE, sizeof(ONE));
            return NULL;
        }
        PCB__temp_arena = a;
        return a;
    }
    else if ((uintptr_t)a == (uintptr_t)1) return NULL;
    else return a;
#else
    return NULL;
#endif //TLS available?
}

#ifndef PCB_ARENA_TRACE_LOC
void* PCB_temp_alloc(size_t size) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_alloc(a, size);
}
void* PCB_temp_zalloc(size_t size) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_zalloc(a, size);
}
void* PCB_temp_aligned_alloc(size_t size, size_t alignment) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_aligned_alloc(a, size, alignment);
}
void* PCB_temp_aligned_zalloc(size_t size, size_t alignment) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_aligned_zalloc(a, size, alignment);
}
#else
void* PCB_temp_alloc_loc(size_t size, const char* file, int line, const char* func) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_alloc_loc(a, size, file, line, func);
}
void* PCB_temp_zalloc_loc(size_t size, const char* file, int line, const char* func) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_zalloc_loc(a, size, file, line, func);
}
void* PCB_temp_aligned_alloc_loc(size_t size, size_t alignment, const char* file, int line, const char* func) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_aligned_alloc_loc(a, size, alignment, file, line, func);
}
void* PCB_temp_aligned_zalloc_loc(size_t size, size_t alignment, const char* file, int line, const char* func) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_aligned_zalloc_loc(a, size, alignment, file, line, func);
}
#endif //PCB_ARENA_TRACE_LOC
size_t PCB_temp_allocated(void) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return (size_t)-1;
    return PCB_Arena_allocated_all(a);
}
size_t PCB_temp_allocatable(void) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return 0;
    return PCB_Arena_allocatable_all(a);
}
size_t PCB_temp_capacity(void) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return 0;
    return PCB_Arena_capacity_all(a);
}
PCB_Arena_Mark* PCB_temp_mark(void) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_mark(a);
}
bool PCB_temp_restore(PCB_Arena_Mark* mark) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return false;
    return PCB_Arena_restore(a, mark);
}
bool PCB_temp_restore_to(PCB_Arena_Mark* mark) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return false;
    return PCB_Arena_restore_to(a, mark);
}
void PCB_temp_free(void* ptr) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return;
    PCB_Arena_free(a, ptr);
}
void* PCB_temp_realloc(void* ptr, size_t size) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_realloc(a, ptr, size);
}
void PCB_temp_reset(void) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return;
    PCB_Arena_reset(a);
}
char* PCB_temp_asprintf(const char* fmt, ...) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    va_list args;
    va_start(args, fmt);
    char* str = PCB_Arena_vasprintf(a, fmt, args);
    va_end(args);
    return str;
}
char* PCB_temp_vasprintf(const char* fmt, va_list args) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_vasprintf(a, fmt, args);
}
char* PCB_temp_strdup(const char* str) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_strdup(a, str);
}
char* PCB_temp_strndup(const char* str, size_t n) {
    PCB_Arena* a = PCB_temp_get(); if(a == NULL) return NULL;
    return PCB_Arena_strndup(a, str, n);
}
#undef PCB__Arena_forEach_node
#endif //PCB_IMPLEMENTATION_ARENA

//uncategorized functions should be put here
#ifdef PCB_IMPLEMENTATION_ANY
size_t PCB_getNumberOfCores(void) {
#if PCB_PLATFORM_WINDOWS
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    return sysinfo.dwNumberOfProcessors;
#elif PCB_PLATFORM_POSIX
    return (size_t)sysconf(_SC_NPROCESSORS_ONLN);
#else
    return 0;
#endif //platform
}

void PCB_eagerly_load_lazily_loaded_pfns_for_thread_safety(void) {
#if PCB_PLATFORM_WINDOWS
    PCB__load_ntdll_pfns();
#else
    //Currently a no-op. In the future we may do runtime linking on other
    //platforms as well.
#endif
}
#endif //PCB_IMPLEMENTATION_ANY

//Section 3.7: build capability
#ifdef PCB_IMPLEMENTATION_BUILD
#if PCB_PLATFORM_WINDOWS
#ifndef PCB_MSVC_ENV_PATH
#define PCB_MSVC_ENV_PATH ""
#endif //PCB_MSVC_ENV_PATH
#ifndef PCB_MSVC_ENV_INCLUDE
#define PCB_MSVC_ENV_INCLUDE ""
#endif //PCB_MSVC_ENV_INCLUDE
#ifndef PCB_MSVC_ENV_LIB
#define PCB_MSVC_ENV_LIB ""
#endif //PCB_MSVC_ENV_LIB
#ifndef PCB_MSVC_ENV_LIBPATH
#define PCB_MSVC_ENV_LIBPATH ""
#endif //PCB_MSVC_ENV_LIBPATH

//Environment variables for MSVC are baked into the library.
static const char PCB__MSVC_ENV_PATH[]    = PCB_MSVC_ENV_PATH;
static const char PCB__MSVC_ENV_INCLUDE[] = PCB_MSVC_ENV_INCLUDE;
static const char PCB__MSVC_ENV_LIB[]     = PCB_MSVC_ENV_LIB;
static const char PCB__MSVC_ENV_LIBPATH[] = PCB_MSVC_ENV_LIBPATH;
static bool PCB__msvc_env_initialized = false;

static PCB_Status PCB__setup_baked_msvc_environment(
    PCB_BuildContext *context, bool defineMacros
) {
    if(PCB__msvc_env_initialized) return PCB_OK();
    const char *const names[] = { "PATH", "INCLUDE", "LIB", "LIBPATH" };
    const char *const macro_keys[] = {
        "PCB_MSVC_ENV_PATH",
        "PCB_MSVC_ENV_INCLUDE",
        "PCB_MSVC_ENV_LIB",
        "PCB_MSVC_ENV_LIBPATH",
    };
    const char *const baked[] = {
        PCB__MSVC_ENV_PATH, PCB__MSVC_ENV_INCLUDE,
        PCB__MSVC_ENV_LIB,  PCB__MSVC_ENV_LIBPATH
    };
    const PCB_StringView old_env[4] = {
        PCB_SV_LIT(PCB__MSVC_ENV_PATH), PCB_SV_LIT(PCB__MSVC_ENV_INCLUDE),
        PCB_SV_LIT(PCB__MSVC_ENV_LIB),  PCB_SV_LIT(PCB__MSVC_ENV_LIBPATH)
    };
    PCB_StringSlice env[4] = PCB_ZEROED;
    PCB_String buf = PCB_ZEROED;
    PCB_Status result = PCB_OK();

    bool PATH_has_cl = true, setAnyMacro = false;
    for(size_t i = 0; i < PCB_ARRAY_LEN(names); i++) {
        errno_t err = _dupenv_s(&env[i].data, &env[i].length, names[i]);
        if(err != 0) PCB__return_defer(PCB_CERR_NOMEM);
    }
    for(size_t i = 0; i < PCB_ARRAY_LEN(names); i++) {
        PCB_StringView sv = {env[i].data, env[i].length};
        char *macro_val;
        if(sv.data == NULL) {
            if(old_env[i].length != 1/*not empty*/) _putenv_s(names[i], baked[i]);
            continue;
        }
        if(i == 0) { //PATH
            PCB_StringView PATH = sv;
            while(true) {
                PCB_Status res = PCB_FS_Exists_PATH("cl.exe", &PATH);
                if(PCB_ISOK(res)) {
                    if(res.code == 0) PATH_has_cl = false;
                    break;
                }
                const char sep[2] = {PCB_FS_PATH_DELIM, '\0'};
                PCB_StringView PATH_next = PCB_StringView_findCharFrom_cstr(PATH, sep);
                if(PCB_String_isEmpty(&PATH_next)) { PATH_has_cl = false; break; }
                PATH_next = PCB_StringView_shift(PATH_next);
                if(PCB_String_isEmpty(&PATH_next)) { PATH_has_cl = false; break; }
                PATH = PATH_next;
            }
        }
        if(!PATH_has_cl) {
            if(old_env[i].length != 1) _putenv_s(names[i], baked[i]);
            sv = old_env[i];
        }
        if(!defineMacros) continue;
        if(PCB_String_isEmpty(&sv)) continue;
        for(; sv.length > 0; ++sv.data, --sv.length) {
            if(!PCB_String_append_chars(&buf, *sv.data, *sv.data == '\\' ? 2 : 1))
                PCB__return_defer(PCB_CERR_NOMEM);
        }
        macro_val = PCB_Arena_asprintf(context->arena, "\"%s\"", buf.data);
        if(macro_val == NULL) PCB__return_defer(PCB_CERR_NOMEM);
        PCB_String_reset(&buf);
        {
            PCB_CStringPair macro = {macro_keys[i], macro_val};
            int res;
            uint8_t force = PCB_BuildContext_flags(context).alwaysBuild;
            PCB_Vec_try_append(&context->preprocessorFlags.defines, macro, res);
            if(res != PCB_VEC_OK) PCB__return_defer(PCB_CERR_NOMEM);
            if(!force) force = PCB_strcmp(sv.data, baked[i]) == 0;
            PCB_BuildContext_flags(context).alwaysBuild = force;
            setAnyMacro = true;
        }
    }
    PCB__msvc_env_initialized = true;
    if(defineMacros && !setAnyMacro) {
        PCB_log(
            PCB_LOGLEVEL_ERROR,
            "Cannot rebuild itself: no MSVC environment. "
            "Rerun the program with appropriate environment variables set, "
            "for example in a VS CMD or after running vcvars64.bat."
        );
        result = PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
    }
defer:
    PCB_String_destroy(&buf);
    for(size_t i = 0; i < PCB_ARRAY_LEN(names); i++) {
        if(env[i].data != NULL) free(env[i].data);
    }
    return result;
}
#endif //can MSVC report an environment other than Windows?

int PCB_Platform_RT_is_POSIX(PCB_Platform_RT platform) {
    switch(platform) {
      case PCB_PLATFORM_RT_UNKNOWN:   return -1;
      //Windows had a POSIX layer, which was mandated by US law,
      //and IT WAS REMOVED.
      //https://en.wikipedia.org/wiki/Microsoft_POSIX_subsystem
      case PCB_PLATFORM_RT_WINDOWS:   return false;
      case PCB_PLATFORM_RT_LINUX:     return true;
      case PCB_PLATFORM_RT_ANDROID:   return true;
      case PCB_PLATFORM_RT_FREEBSD:   return true;
      case PCB_PLATFORM_RT_NETBSD:    return true;
      case PCB_PLATFORM_RT_OPENBSD:   return true;
      case PCB_PLATFORM_RT_DRAGONFLY: return true;
      case PCB_PLATFORM_RT_IOS:       return true;
      case PCB_PLATFORM_RT_MACOS:     return true;
      case PCB_PLATFORM_RT_SOLARIS:   return true;
      case PCB_PLATFORM_RT_SUNOS:     return false;
      case PCB_PLATFORM_RT_VMS:       return -1; //there are compatibility layers
      case PCB_PLATFORM_RT_HPUX:      return true;
      case PCB_PLATFORM_RT_AIX:       return true;
      case PCB_PLATFORM_RT_DOS:       return false;
      case PCB_PLATFORM_RT_WASM:      return false;
      //There may be a POSIX-compatible RTOS on an embedded system, but that's
      //not to say there WILL be.
      case PCB_PLATFORM_RT_BARE:      return -1;
      case PCB_PLATFORM_RT_COUNT:
      default: PCB_Unreachable;
    }
}

bool PCB_Platform_RT_is_BSD(PCB_Platform_RT platform) {
    switch(platform) {
      case PCB_PLATFORM_RT_UNKNOWN:   return false;
      case PCB_PLATFORM_RT_WINDOWS:   return false;
      case PCB_PLATFORM_RT_LINUX:     return false;
      case PCB_PLATFORM_RT_ANDROID:   return false;
      case PCB_PLATFORM_RT_FREEBSD:   return true;
      case PCB_PLATFORM_RT_NETBSD:    return true;
      case PCB_PLATFORM_RT_OPENBSD:   return true;
      case PCB_PLATFORM_RT_DRAGONFLY: return true;
      case PCB_PLATFORM_RT_IOS:       return true;
      case PCB_PLATFORM_RT_MACOS:     return true;
      case PCB_PLATFORM_RT_SOLARIS:   return false; //based on SVR4
      case PCB_PLATFORM_RT_SUNOS:     return true; //based on BSD
      case PCB_PLATFORM_RT_VMS:       return false;
      case PCB_PLATFORM_RT_HPUX:      return false;
      case PCB_PLATFORM_RT_AIX:       return false;
      case PCB_PLATFORM_RT_DOS:       return false;
      case PCB_PLATFORM_RT_WASM:      return false;
      case PCB_PLATFORM_RT_BARE:      return false; //unlikely that an RTOS implements it
      case PCB_PLATFORM_RT_COUNT:
      default: PCB_Unreachable;
    }
}

bool PCB_Platform_RT_is_Apple(PCB_Platform_RT platform) {
    static const bool apple[PCB_PLATFORM_RT_COUNT] = {
        false, false, false, false, false, false, false, false,
        true, true,
        false, false, false, false, false, false, false, false
    };
    return apple[platform];
}

const char* PCB_GetCStandardStr(long standard) {
    switch(standard) {
      case 1L:      return "c89"; //see below why 1
//https://sourceforge.net/p/predef/wiki/Standards
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG
      case 199409L: return "iso9899:199409";
#endif //GCC/Clang have this as a flag for C95, dunno about MSVC
      case 199901L: return "c99";
      case 201112L: return "c11";
      case 201710L: return "c17";
#if PCB_COMPILER_GCC >= 130900
      case 202000L: return "c2x";
#endif //gcc's "c2x", deprecated in GCC14
      case 202311L: return "c23";
#if   PCB_COMPILER_GCC >= 150000
      case 202500L: return "c2y";
#elif PCB_COMPILER_CLANG >= 190000
      case 202400L: return "c2y";
#endif //"c2y"
      default:      return NULL;
    }
    PCB_Unreachable;
}

const char* PCB_GetCppStandardStr(long standard) {
    switch(standard) {
      case 199711L: return "c++98";
      case 201103L: return "c++11"; //there was no C++03 macro definition
      case 201402L: return "c++14";
      case 201703L: return "c++17";
      case 202002L: return "c++20";
      case 202302L: return "c++23";
      case 202603L: return "c++26";
      default:      return NULL;
    }
    PCB_Unreachable;
}

long PCB_GetCStandardInt(const char* standard) {
    PCB_CHECK_NULL(standard, 0);
    const char* cursor = standard + 1;
    if(standard[0] != 'c') {
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG
        if(PCB_strncmp(standard, "iso9899:", 8) != 0) return 0;
        cursor = standard + 8;
#else
        return 0;
#endif //GCC/Clang recognize "-std=iso9899:*", not the case with C++ for some reason
    }
    long v = 0;
    while(*cursor) {
        if(*cursor >= '0' && *cursor <= '9') {
            v = v * 10 + (*cursor - '0'); ++cursor;
        } else return 0; //invalid character
    }
    switch(v) {
      //C89 doesn't have __STDC_VERSION__, but it's a valid
      //"-std=", hence a special value of 1
      case 89:
      case 90:   return 1L; //C89 = ANSI C <=> C90 = ISO C90
      //when `standard` starts with "c"
      case 99:   return 199901L;
      case 11:   return 201112L;
      case 17:   return 201710L;
      case 23:   return 202311L;
      //when `standard` starts with "iso9899:", only for GCC/Clang
#if PCB_COMPILER_GCC || PCB_COMPILER_CLANG
      case 1990: return 1L;
      case 1999: return 199901L;
      case 2011: return 201112L;
      case 2017:
      case 2018: return 201710L;
#if PCB_COMPILER_GCC
      case 2024: return 202311L;
#endif //for some reason Clang doesn't have "-std=iso9899:2024"
#endif //GCC/Clang recognize "-std=iso9899:*"
      case 199409: return 199409L;
      default: return 0;
    }
    PCB_Unreachable;
}

long PCB_GetCppStandardInt(const char* standard) {
    PCB_CHECK_NULL(standard, 0);
    size_t len = PCB_strlen(standard);
    //no "c++" at the start
    if(len < 3 || PCB_strncmp(standard, "c++", 3) != 0) return 0;
    const char* cursor = standard + 3;
    long v = 0;
    while(*cursor) {
        if(*cursor >= '0' && *cursor <= '9') {
            v = v * 10 + (*cursor - '0'); ++cursor;
        } else return 0; //invalid character
    }
    switch(v) {
      case 98: return 199711L;
      case 11: return 201103L;
      case 14: return 201402L;
      case 17: return 201703L;
      case 20: return 202002L;
      case 23: return 202302L;
      case 26: return 202603L;
      default: return 0;
    }
    PCB_Unreachable;
}

static bool PCB__BuildType_formatName_exec(
    PCB_Platform_RT p, PCB_StringView sv,
    const char **target, PCB_Arena* arena
) {
    const char *ext = NULL;
    if(p == PCB_PLATFORM_RT_WINDOWS || p == PCB_PLATFORM_RT_VMS || p == PCB_PLATFORM_RT_DOS)
        ext = "exe";
    else if(p == PCB_PLATFORM_RT_WASM)
        ext = "wasm";
    else return true;
    PCB_StringView svext = PCB_FS_Extension(sv);
    if(!PCB_String_isEmpty(&svext)) return true;
    char *formatted = PCB_Arena_asprintf(arena, "%s.%s", *target, ext);
    if(formatted == NULL) return false;
    *target = formatted;
    return true;
}

static bool PCB__BuildType_formatName_staticlib(
    PCB_Platform_RT p, PCB_StringView sv,
    const char **target, PCB_Arena* arena
) {
    char *formatted;
    PCB_StringView base, ext, dir;
    if(p == PCB_PLATFORM_RT_WINDOWS || p == PCB_PLATFORM_RT_DOS || p == PCB_PLATFORM_RT_VMS) {
        ext = PCB_FS_Extension(sv);
        if(!PCB_String_isEmpty(&ext)) return true;
        const char *fext = NULL;
        if(p == PCB_PLATFORM_RT_WINDOWS || p == PCB_PLATFORM_RT_DOS) fext = "lib";
        else if(p == PCB_PLATFORM_RT_VMS) fext = "olb";
        formatted = PCB_Arena_asprintf(arena, "%s.%s", *target, fext);
    } else { //otherwise this is much more involved
        base = PCB_FS_Basename(sv);
        ext  = PCB_FS_Extension_base(base);
        if(!PCB_String_isEmpty(&ext)) return true;
        dir  = PCB_FS_Dirname(sv);
        formatted = PCB_Arena_asprintf(
            arena,
            PCB_SV_Fmt "%c" "lib" PCB_SV_Fmt ".a",
            PCB_SV_Arg(dir), PCB_FS_DIR_DELIM, PCB_SV_Arg(base)
        );
    }
    if(formatted == NULL) return false;
    *target = formatted;
    return true;
}

static bool PCB__BuildType_formatName_dynamiclib(
    PCB_Platform_RT p, PCB_StringView sv,
    const char **target, PCB_Arena* arena
) {
    char *formatted = NULL;
    PCB_StringView base, ext, dir;
    if(p == PCB_PLATFORM_RT_DOS) return true; //no dynamic libs AFAIK
    if(p == PCB_PLATFORM_RT_WINDOWS || p == PCB_PLATFORM_RT_VMS || p == PCB_PLATFORM_RT_WASM) {
        ext = PCB_FS_Extension(sv);
        if(!PCB_String_isEmpty(&ext)) return true;
        const char *fext;
        if(p == PCB_PLATFORM_RT_WINDOWS) fext = "dll";
        else if(p == PCB_PLATFORM_RT_VMS) fext = "exe";
        else fext = "wasm";
        formatted = PCB_Arena_asprintf(arena, "%s.%s", *target, fext);
    } else {
        const char *out_ext = PCB_Platform_RT_is_Apple(p)
            ? ".dylib" : ".so";
        base = PCB_FS_Basename(sv);
        ext  = PCB_FS_Extension_base(base);
        if(!PCB_String_isEmpty(&ext)) return true;
        dir  = PCB_FS_Dirname(sv);
        //the rich kid is acting up again...
        formatted = PCB_Arena_asprintf(
            arena,
            PCB_SV_Fmt "%c" "lib" PCB_SV_Fmt "%s",
            PCB_SV_Arg(dir), PCB_FS_DIR_DELIM, PCB_SV_Arg(base), out_ext
        );
    }
    if(formatted == NULL) return false;
    *target = formatted;
    return true;
}

bool PCB_BuildType_formatName(
    PCB_BuildType bt, PCB_Platform_RT platform,
    const char **target, PCB_Arena* arena
) {
    PCB_CHECK_NULL(target, false);
    PCB_CHECK_NULL(arena, false);
    PCB_CHECK(*target == NULL, false);
    //No idea how to format these, so we just don't.
    if(platform == PCB_PLATFORM_RT_UNKNOWN) return true;
    PCB_StringView sv = PCB_StringView_from_cstr(*target);
    switch(bt) {
      case PCB_BUILDTYPE_EXEC:
        return PCB__BuildType_formatName_exec(platform, sv, target, arena);
      case PCB_BUILDTYPE_STATICLIB:
        return PCB__BuildType_formatName_staticlib(platform, sv, target, arena);
      case PCB_BUILDTYPE_DYNAMICLIB:
        return PCB__BuildType_formatName_dynamiclib(platform, sv, target, arena);
      default: PCB_Unreachable;
    }
}

const char* PCB_build_flag_cwl(PCB_Compiler_RT c) {
    switch(c) {
      case PCB_COMPILER_RT_GCC: //fallthrough
      case PCB_COMPILER_RT_CLANG: //fallthrough
      case PCB_COMPILER_RT_TCC:
        return "-c";
      case PCB_COMPILER_RT_MSVC:
        return "/c";
      case PCB_COMPILER_RT_UNKNOWN:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "Unknown compiler; cannot determine a flag to specify \"compile only\""
        ); return "";
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

const char* PCB_build_flag_output(PCB_Compiler_RT c) {
    switch(c) {
      case PCB_COMPILER_RT_UNKNOWN:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "Unknown compiler; cannot determine a flag to specify the output path"
        ); return "";
      case PCB_COMPILER_RT_GCC: //fallthrough
      case PCB_COMPILER_RT_CLANG: //fallthrough
      case PCB_COMPILER_RT_TCC:
        return "-o";
      case PCB_COMPILER_RT_MSVC:
        return "/Fo:";
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

const char* PCB_build_flag_treat_inputs_as_c(PCB_Compiler_RT c) {
    switch(c) {
      case PCB_COMPILER_RT_GCC: //fallthrough
      case PCB_COMPILER_RT_CLANG: //fallthrough
      case PCB_COMPILER_RT_TCC:
        return "-xc";
      case PCB_COMPILER_RT_MSVC:
        return "/TC";
      case PCB_COMPILER_RT_UNKNOWN:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "Unknown compiler; cannot determine a flag to treat inputs as C"
        );
        return "";
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

const char* PCB_build_flag_treat_inputs_as_cpp(PCB_Compiler_RT c) {
    switch(c) {
      case PCB_COMPILER_RT_GCC: //fallthrough
      case PCB_COMPILER_RT_CLANG: //fallthrough
      case PCB_COMPILER_RT_TCC:
        return "-xc++";
      case PCB_COMPILER_RT_MSVC:
        return "/TP";
      case PCB_COMPILER_RT_UNKNOWN:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "Unknown compiler; cannot determine a flag to treat inputs as C++"
        );
        return "";
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

const char* PCB_build_flag_default_to_static_linking(PCB_Compiler_RT c) {
    switch(c) {
      case PCB_COMPILER_RT_GCC: //fallthrough
      case PCB_COMPILER_RT_CLANG:
        return "-Wl,-Bstatic";
      case PCB_COMPILER_RT_TCC:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "TCC does not have an option to go back to dynamic linking, "
            "not returning '-static'"
        ); return "";
      case PCB_COMPILER_RT_MSVC: //no such option as it's unnecessary
        return "";
      case PCB_COMPILER_RT_UNKNOWN:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "Unknown compiler; cannot determine a flag to default to static linking"
        ); return "";
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

const char* PCB_build_flag_default_to_dynamic_linking(PCB_Compiler_RT c) {
    switch(c) {
      case PCB_COMPILER_RT_GCC: //fallthrough
      case PCB_COMPILER_RT_CLANG:
        return "-Wl,-Bdynamic";
      case PCB_COMPILER_RT_TCC:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "TCC does not have an option to default to dynamic linking"
        ); return "";
      case PCB_COMPILER_RT_MSVC: //no such option as it's unnecessary
        return "";
      case PCB_COMPILER_RT_UNKNOWN:
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "Unknown compiler; cannot determine a flag to default to dynamic linking"
        ); return "";
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

char* PCB_build_flag_standard(
    long standard, PCB_Arena* arena, PCB_Compiler_RT compiler, bool cpp, bool gnu
) {
    PCB_CHECK_NULL(arena, NULL);
    if(standard == 0) return PCB_Arena_strdup(arena, "");
    const char* standardStr;
    if(cpp) standardStr = PCB_GetCppStandardStr(standard);
    else    standardStr = PCB_GetCStandardStr(standard);
    if(standardStr == NULL) {
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "Unknown language standard integer value: %ld",
            standard
        ); return PCB_Arena_strdup(arena, "");
    }
    const size_t MAX_STD_STR_LEN = 24;
    char *flag = (char*)PCB_Arena_alloc(arena, MAX_STD_STR_LEN);
    //set the standard if the flag can be parsed
    if(flag == NULL) return NULL;
    switch(compiler) {
      case PCB_COMPILER_RT_GCC:
      case PCB_COMPILER_RT_CLANG:
      case PCB_COMPILER_RT_TCC:
        PCB_snprintf(
            flag, MAX_STD_STR_LEN, "-std=%s%s",
            gnu ? "gnu" : "",
            standardStr + (gnu ? 1 : 0)
        ); break;
      case PCB_COMPILER_RT_MSVC:
        PCB_snprintf(flag, MAX_STD_STR_LEN, "/std:%s", standardStr);
        break;
      case PCB_COMPILER_RT_UNKNOWN:
        PCB_log(PCB_LOGLEVEL_WARN, "Cannot parse the language standard");
        return PCB_Arena_strdup(arena, "");
      case PCB_COMPILER_RT_COUNT: //fallthrough
      default: PCB_Unreachable;
    }
    return flag;
}

static void PCB__build_flags_diagnostics_default_gcc(
    PCB_CStrings* cstrs, bool cpp, unsigned int compilerVersion
) {
    //https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html
    PCB_CStrings_append_many(
        cstrs,
        "-Werror=array-bounds=1",
        "-Wformat-signedness",
        "-Wmissing-declarations",
        "-Winit-self",
        "-Wformat=2"
    );
    if(compilerVersion >= 30306) {
        PCB_CStrings_append(cstrs, "-Werror=nonnull");
        PCB_CStrings_append(cstrs, "-Wswitch-enum");
        //Forces either explicitly marking default "unreachable" or handling it.
        //In any case beneficial.
        PCB_CStrings_append(cstrs, "-Wswitch-default");
    }
    if(compilerVersion >= 60100) {
        PCB_CStrings_append(cstrs, "-Wduplicated-cond");
        PCB_CStrings_append(cstrs, "-Wnull-dereference");
    }
    if(compilerVersion >= 70100) {
        PCB_CStrings_append(cstrs, "-Werror=stringop-overflow");
        PCB_CStrings_append(cstrs, "-Walloc-zero");
        PCB_CStrings_append(cstrs, "-Wduplicated-branches");
    }
    if(compilerVersion >= 110100) {
        PCB_CStrings_append(cstrs, "-Werror=stringop-overread");
    }
    if(compilerVersion >= 120100) {
        PCB_CStrings_append(cstrs, "-Werror=use-after-free=2");
    }
    if(compilerVersion >= 140100) {
        PCB_CStrings_append(cstrs, "-Wcalloc-transposed-args");
        PCB_CStrings_append(cstrs, "-Werror=alloc-size");
    }
    if(cpp) {
        if(compilerVersion >= 40704) {
            PCB_CStrings_append(cstrs, "-Wzero-as-null-pointer-constant");
        }
    } else {
        PCB_CStrings_append(cstrs, "-Wbad-function-cast");
        PCB_CStrings_append(cstrs, "-Wmissing-prototypes");
#if 0
        if(compilerVersion >= 150100) {
            PCB_CStrings_append(cstrs, "-Wzero-as-null-pointer-constant");
        }
#endif //As of 21.06.2026, this diagnostic diagnoses {0}, where the 1st field
       //is a pointer. This special case should be ignored, imo.
    }
}

static void PCB__build_flags_diagnostics_default_clang(
    PCB_CStrings* cstrs, bool cpp, unsigned int compilerVersion
) {
    //https://clang.llvm.org/docs/DiagnosticsReference.html
    //Clang <4.0.0 seems to be underdocumented.
    //https://releases.llvm.org/18.1.1/tools/clang/docs/DiagnosticsReference.html
    if(compilerVersion >= 40000) {
        PCB_CStrings_append_many(cstrs,
            "-Werror=nonnull",
            "-Werror=sentinel",
            "-Werror=array-bounds",
            "-Werror=invalid-noreturn",
            "-Werror=incompatible-pointer-types",
            "-Wassign-enum",
            "-Warray-bounds-pointer-arithmetic",
            "-Wbad-function-cast",
            "-Wconversion",
            "-Widiomatic-parentheses",
            "-Winfinite-recursion",
            "-Wmismatched-tags",
            "-Wmissing-variable-declarations",
            "-Wsign-compare",
            "-Wshorten-64-to-32",
            "-Wfloat-conversion",
            "-Wstring-conversion",
            "-Wthread-safety",
            "-Wunused",
            "-Wmissing-prototypes",
            //IMPORTANT: This flag has different behavior from GCC, in
            //that having a `default` case in a non-exhaustive switch-case
            //will NOT trigger this warning!!
            //This is, imo, a major bug, unfixed since v4.0.0.
            "-Wswitch-enum",
            "-Wswitch-default" //See gcc-specific diagnostics above
        );
    }
    if(compilerVersion >= 100000) {
        PCB_CStrings_append(cstrs, "-Wbool-operation");
        PCB_CStrings_append(cstrs, "-Wformat-type-confusion");
    }
    if(compilerVersion >= 130000) {
        PCB_CStrings_append(cstrs, "-Wcast-function-type");
    }
    if(compilerVersion >= 150000) {
        PCB_CStrings_append(cstrs, "-Warray-parameter");
    }
    if(compilerVersion >= 190000) {
        PCB_CStrings_append(cstrs, "-Wformat-signedness");
    }
    if(cpp) {
        PCB_CStrings_append_many(
            cstrs,
            "-Wpessimizing-move", "-Wself-move",
            "-Wsuggest-destructor-override", "-Wsuggest-override",
            "-Wuninitialized-const-reference"
        );
    } else {
        //placeholder for future C-only diagnostics
    }
}

static void PCB__build_flags_diagnostics_default_msvc(
    PCB_CStrings* cstrs, bool cpp, unsigned int compilerVersion
) {
    (void)cpp; (void)compilerVersion;
    //https://learn.microsoft.com/en-us/cpp/build/reference/compiler-option-warning-level
    PCB_CStrings_append_many(
        cstrs,
        "/W4", "/w44062", "/w44388", "/w25219", "/w15247",
        "/w45263", "/w34191",
        "/we4047", //Differing level of indirection
        "/we4700", //Uninitialized variable used
        "/we4701" //*Potentially* uninitialized variable used
    );
}

static void PCB__build_flags_diagnostics_default_tcc(
    PCB_CStrings* cstrs, bool cpp, unsigned int compilerVersion
) {
    (void)cpp; (void)compilerVersion;
    //Reported by TCC 0.9.28rc.
    PCB_CStrings_append_many(
        cstrs,
        "-Wall", "-Wunsupported", "-Wimplicit-function-declaration",
        "-Wdiscarded-qualifiers", "-Wwrite-strings"
    );
}

void PCB_build_flags_diagnostics_default(
    PCB_CStrings* cstrs,
    PCB_Compiler_RT compiler,
    bool cpp,
    unsigned int compilerVersion,
    bool strict_iso
) {
    PCB_CHECK_NULL(cstrs,);
    PCB__logTrace("Adding default diagnostic flags");
    //these are shared between GCC and Clang
    if(compiler == PCB_COMPILER_RT_GCC || compiler == PCB_COMPILER_RT_CLANG) {
        PCB_CStrings_append_many(
            cstrs,
            "-Wall", "-Wextra",
            //NOTE: The meaning of this diagnostic is not the same.
            //In Clang, it diagnoses implicit conversions to integer types.
            //In GCC, however, it diagnoses reducing precision of double to float.
            "-Werror=float-conversion",
            "-Werror=uninitialized",
            "-Wsign-conversion",
            "-Wundef"
        );
        if(strict_iso) {
            PCB_CStrings_append(cstrs, "-Wpedantic");
            //We may later place warnings about version compatibility here.
        }
    }
    switch(compiler) {
      case PCB_COMPILER_RT_GCC:
        PCB__build_flags_diagnostics_default_gcc(cstrs, cpp, compilerVersion);
        break;
      case PCB_COMPILER_RT_CLANG:
        PCB__build_flags_diagnostics_default_clang(cstrs, cpp, compilerVersion);
        break;
      case PCB_COMPILER_RT_MSVC:
        PCB__build_flags_diagnostics_default_msvc(cstrs, cpp, compilerVersion);
        break;
      case PCB_COMPILER_RT_TCC:
        PCB__build_flags_diagnostics_default_tcc(cstrs, cpp, compilerVersion);
        break;
      case PCB_COMPILER_RT_UNKNOWN:
        break;
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

PCB_FS_StringView PCB_build_preferred_obj_file_ext(PCB_Compiler_RT c) {
    switch(c) {
      case PCB_COMPILER_RT_UNKNOWN: //fallthrough
      case PCB_COMPILER_RT_GCC:     //fallthrough
      case PCB_COMPILER_RT_CLANG:   //fallthrough
      case PCB_COMPILER_RT_TCC:
          return PCB_CLITERAL(PCB_FS_StringView){PCB_FS_LIT("o"), 1};
      case PCB_COMPILER_RT_MSVC:
          return PCB_CLITERAL(PCB_FS_StringView){PCB_FS_LIT("obj"), 3};
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
}

static void PCB__BuildContext_addDefaultWarnings(PCB_BuildContext* context) {
    PCB_build_flags_diagnostics_default(
        &context->diagnosticFlags,
        context->compiler.kind,
#ifdef __cplusplus
        true,
#else
        false,
#endif //TODO: move this to runtime
        context->compiler.version,
        !PCB_BuildContext_flags(context).gnu //TODO: MS extensions
    );
}

static bool PCB__BuildContext_parseFlags_single(
    PCB_BuildContext* context, PCB_CStringsView strs,
    const char *const fmt,
    const char *const hrn /* human-readable name (for diagnostics) */
) {
    PCB_Vec_enumerate(&strs, i, val, it, const char* const) {
        const char* v = *it.val;
        if(v == NULL) {
            PCB_log(
                PCB_LOGLEVEL_WARN, "%s #" PCB_SIZE_FMT " is NULL, skipping",
                hrn, it.i
            ); continue;
        }
        bool parse = true;
        if(v[0] == '\033') { parse = false; ++v; }
        if(fmt == NULL)    { parse = false; }
        if(!parse) {
            PCB_ShellCommand_append_arg(&context->commandBuffer, v);
            PCB__logTrace("+ %s \"%s\"", hrn, v);
            continue;
        }
#if PCB_COMPILER_GCC
PCB_PushDiagnostics()
PCB_IgnoreDiagnostic("-Wformat-nonliteral")
#endif //temporarily disable GCC's "-Wformat-nonliteral" warning since it's fine here
        char *flag = (char*)PCB_Arena_asprintf(context->arena, fmt, v);
#if PCB_COMPILER_GCC
PCB_PopDiagnostics()
#endif //reenable the warning above
        if(flag == NULL) return false;
        PCB_ShellCommand_append_arg(&context->commandBuffer, flag);
        PCB__logTrace("+ %s \"%s\"", hrn, flag);
    }
    return true;
}

static bool PCB__BuildContext_parseFlags_pairs(
    PCB_BuildContext* context, PCB_CStringPairsView strs,
    const char *const fmts[2],
    const char *hrn /* human-readable name (for diagnostics)*/
) {
    PCB_Vec_enumerate(&strs, i, val, it, const PCB_CStringPair) {
        PCB_CStringPair v = *it.val;
        if(v.key == NULL) {
            PCB_log(
                PCB_LOGLEVEL_WARN, "%s #" PCB_SIZE_FMT "'s key is NULL, skipping",
                hrn, it.i
            ); continue;
        }
        char *flag = NULL;
#if PCB_COMPILER_GCC
PCB_PushDiagnostics()
PCB_IgnoreDiagnostic("-Wformat-nonliteral")
#endif //temporarily disable GCC's "-Wformat-nonliteral" warning since it's fine here
        if(v.value == NULL) {
            if(fmts[0] == NULL) {
                PCB_ShellCommand_append_arg(&context->commandBuffer, v.key);
                PCB__logTrace("+ %s \"%s\"", hrn, v.key);
                continue;
            }
            flag = PCB_Arena_asprintf(context->arena, fmts[0], v.key);
        } else {
            flag = PCB_Arena_asprintf(context->arena, fmts[1], v.key, v.value);
        }
#if PCB_COMPILER_GCC
PCB_PopDiagnostics()
#endif //reenable the warning above
        if(flag == NULL) return false;
        PCB_ShellCommand_append_arg(&context->commandBuffer, flag);
        PCB__logTrace("+ %s \"%s\"", hrn, flag);
    } return true;
}

//this function is a mess...
static bool PCB__BuildContext_init_sanitizers(
    PCB_BuildContext *context, PCB_BuildOptions options
) {
    enum {
        TSAN  = 0,
        ASAN  = 1,
        LSAN  = 2,
        UBSAN = 3,
        SAN_COUNT
    };
    bool available[SAN_COUNT] = PCB_ZEROED;
    const PCB_Compiler_RT c = context->compiler.kind;
    switch(c) {
      case PCB_COMPILER_RT_UNKNOWN:
        break;
      case PCB_COMPILER_RT_GCC:
#if !PCB_PLATFORM_WINDOWS
        available[TSAN] = available[ASAN] = available[LSAN] = available[UBSAN] = true;
#endif //MinGW lacks them
        break;
      case PCB_COMPILER_RT_CLANG:
        available[TSAN] = available[ASAN] = available[LSAN] = available[UBSAN] = true;
        break;
      case PCB_COMPILER_RT_MSVC:
        available[ASAN] = true;
        break;
      case PCB_COMPILER_RT_TCC:
        break;
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
    PCB_static_assert(TSAN  == 0, "C++ lacks normal designated initializers");
    PCB_static_assert(ASAN  == 1, "C++ lacks normal designated initializers");
    PCB_static_assert(LSAN  == 2, "C++ lacks normal designated initializers");
    PCB_static_assert(UBSAN == 3, "C++ lacks normal designated initializers");
    bool requested[SAN_COUNT] = {
        (options & PCB_BUILDOPTION_TSAN)  != 0,
        (options & PCB_BUILDOPTION_ASAN)  != 0,
        (options & PCB_BUILDOPTION_LSAN)  != 0,
        (options & PCB_BUILDOPTION_UBSAN) != 0
    };
    if(requested[TSAN]) {
        if(requested[ASAN]) {
            PCB_log(PCB_LOGLEVEL_WARN, "Conflicting options: cannot use TSan with ASan, will use TSan.");
            requested[ASAN] = false;
        }
        if(requested[LSAN]) {
            PCB_log(PCB_LOGLEVEL_WARN, "Conflicting options: cannot use TSan with LSan, will use TSan.");
            requested[LSAN] = false;
        }
    }
    typedef struct {
        const char *base, *hrn /*human-readable name (for diagnostics)*/;
    } Flag;
    static const Flag fls[SAN_COUNT] = {
        { "thread",    "TSan"  },
        { "address",   "ASan"  },
        { "leak",      "LSan"  },
        { "undefined", "UBSan" },
    };
    for(int san = 0; san < SAN_COUNT; san++) {
        if(!requested[san]) continue;
        if(!available[san]) {
            PCB_log(PCB_LOGLEVEL_WARN, "%s is not available and will not be used", fls[san].hrn);
            continue;
        }
        char *flag = NULL;
        switch(c) {
          case PCB_COMPILER_RT_GCC: //fallthrough
          case PCB_COMPILER_RT_CLANG:
            flag = PCB_Arena_asprintf(context->arena, "-fsanitize=%s", fls[san].base);
            if(flag == NULL) return false;
            PCB_CStrings_append(&context->debugFlags, flag);
            PCB_CStrings_append(&context->otherLinkerFlags, flag);
            break;
          case PCB_COMPILER_RT_MSVC:
            flag = PCB_Arena_asprintf(context->arena, "/fsanitize=%s", fls[san].base);
            if(flag == NULL) return false;
            PCB_CStrings_append(&context->debugFlags, flag);
            break;
          case PCB_COMPILER_RT_TCC:
          case PCB_COMPILER_RT_UNKNOWN:
          default:
            PCB__BUG(
                "A sanitizer was requested and is deemed available for a given "
                "compiler, but no flag parsing has been implemented for it."
            );
          case PCB_COMPILER_RT_COUNT: PCB_Unreachable;
        }
    }
    return true;
}

static bool PCB__BuildContext_addOptimizationOptions(
    PCB_BuildContext *context, PCB_BuildOptions options
) {
    switch(context->compiler.kind) {
      case PCB_COMPILER_RT_UNKNOWN: break;
      case PCB_COMPILER_RT_GCC:   //fallthrough
      case PCB_COMPILER_RT_CLANG:
        PCB_CStrings_append(&context->optimizationFlags, "-O2");
        if(options & PCB_BUILDOPTION_LOCAL_SYSTEM)
           PCB_CStrings_append(&context->optimizationFlags, "-march=native");
        break;
      case PCB_COMPILER_RT_MSVC:
        PCB_CStrings_append(&context->optimizationFlags, "/O2");
#if PCB_ARCH_x64
        if(!(options & PCB_BUILDOPTION_LOCAL_SYSTEM)) break;
        if(PCB__cpuid.manufacturer_id[0] < 0x7) break; //Pentium D or older
        if(PCB_cpuid_has_avx2(PCB__cpuid.extended_features[0])) {
            PCB_CStrings_append(&context->optimizationFlags, "/arch:AVX2");
            break;
        }
        if(PCB_cpuid_has_avx(PCB__cpuid.processor_info_and_features)) {
            PCB_CStrings_append(&context->optimizationFlags, "/arch:AVX");
            break;
        }
        if(PCB_cpuid_has_sse4_2(PCB__cpuid.processor_info_and_features)) {
            PCB_CStrings_append(&context->optimizationFlags, "/arch:SSE4.2");
            //Microsoft, in their INFINITE FUCKING wisdom, decided that
            //"no, we won't have a feature test macro for SSE4.2, but
            //we will for AVX".
            //It is absolutely horrendous that a thirdparty has to
            //create a whole new API just to deal with your lazy asses.
            //Go to hell, Microsoft.
            PCB_CStringPairs_append(
                &context->preprocessorFlags.defines,
                (PCB_CLITERAL(PCB_CStringPair){"PCB_HAS_SSE4_2", NULL})
            );
            break;
        }
#endif //architectures; TODO: architectures other than x64
        break;
      case PCB_COMPILER_RT_TCC: break;
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
    return true;
}

PCB_Status PCB_BuildContext_init(PCB_BuildContext* context, PCB_BuildOptions options) {
    PCB_CHECK_SELF(context, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    {
        if(context->arena == NULL) { //user may have provided their own
            context->arena = PCB_Arena_init(1 << 21);
            if(context->arena == NULL) goto oom;
        } else {
            PCB_Arena_ref(context->arena);
        }
        context->mark = PCB_Arena_mark(context->arena);
        if(context->mark == NULL) goto oom_arena_mark;
    }
    {
        if(context->objectFiles.arena == NULL) { //user may have provided their own
            context->objectFiles.arena = PCB_Arena_init(1 << 16);
            if(context->objectFiles.arena == NULL) goto oom_obj_arena;
        } else {
            PCB_Arena_ref(context->objectFiles.arena);
        }
        context->objectFiles.mark = PCB_Arena_mark(context->objectFiles.arena);
        if(context->objectFiles.mark == NULL) goto oom_obj_arena_mark;
    }
    return PCB_BuildContext_configure(context, options);
oom_obj_arena_mark:
    PCB_Arena_unref(context->objectFiles.arena);
oom_obj_arena:
    context->mark = NULL;
oom_arena_mark:
    PCB_Arena_unref(context->arena);
oom:
    return PCB_CERR_NOMEM;
}

PCB_Status PCB_BuildContext_configure(
    PCB_BuildContext *context, PCB_BuildOptions options
) {
    PCB_CHECK_SELF(context, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    if(context->target.platform == PCB_PLATFORM_RT_UNKNOWN)
        context->target.platform = PCB_PLATFORM_RT_CURRENT;
    if(context->target.arch == PCB_ARCH_RT_UNKNOWN)
        context->target.arch = PCB_ARCH_RT_CURRENT;

    if(options & PCB_BUILDOPTION_DEFAULT_PATHS) {
        context->buildPath = "build/";
        PCB_CStrings_append(&context->sources, "src/");
        PCB_CStrings_append(&context->includes, "include/");
    }
    if(options & PCB_BUILDOPTION_DEFAULT_COMPILER) {
        context->compiler.kind = PCB_COMPILER_RT_CURRENT;
        context->compiler.version = PCB_COMPILER_VERSION;
        context->compiler.path = PCB_COMPILER_PATH;
        //TODO: this is a compile-time thing.
#ifdef __cplusplus
        context->standard = __cplusplus;
#elif defined(__STDC_VERSION__)
        context->standard = __STDC_VERSION__;
#else
        context->standard = 1L;
#endif //C++
#if !defined(__STRICT_ANSI__) && defined(__GNUC__)
        PCB_BuildContext_flags(context).gnu = true;
#endif //pesky but useful GNU extensions
    }
    if(options & PCB_BUILDOPTION_DEFAULT_WARNINGS)
        PCB__BuildContext_addDefaultWarnings(context);
    if(options & PCB_BUILDOPTION_OPTIMIZE)
        if(!PCB__BuildContext_addOptimizationOptions(context, options)) return PCB_CERR_NOMEM;
    if(!(options & PCB_BUILDOPTION_NODEBUG)) { //enable debug info by default
        switch(context->compiler.kind) {
          case PCB_COMPILER_RT_UNKNOWN: break;
          case PCB_COMPILER_RT_GCC:   //fallthrough
          case PCB_COMPILER_RT_CLANG: //fallthrough
          case PCB_COMPILER_RT_TCC:
            PCB_CStrings_append(&context->debugFlags, "-g");
            break;
          case PCB_COMPILER_RT_MSVC:
            PCB_CStrings_append(&context->debugFlags, "/Zi");
            break;
          case PCB_COMPILER_RT_COUNT:
          default: PCB_Unreachable;
        }
    }
    if(PCB_BuildContext_flags(context).buildType == PCB_BUILDTYPE_DYNAMICLIB) {
        //NOTE: Related "-fPIC" is added during the build itself for...reasons.
        switch(context->compiler.kind) {
          case PCB_COMPILER_RT_GCC: //fallthrough
          case PCB_COMPILER_RT_CLANG:
            PCB_CStrings_append(&context->otherCompilerFlags, "-fvisibility=hidden");
            break;
          case PCB_COMPILER_RT_UNKNOWN:
          case PCB_COMPILER_RT_TCC:
          case PCB_COMPILER_RT_MSVC:
            break;
          case PCB_COMPILER_RT_COUNT:
          default: PCB_Unreachable;
        }
    }
    if(!PCB__BuildContext_init_sanitizers(context, options)) return PCB_CERR_NOMEM;
    return PCB_OK();
}

static bool PCB__BuildContext_logCommand(PCB_BuildContext *context) {
    bool result = true;
    PCB_FS_String cmd = PCB_ZEROED;
    PCB_Status st = PCB_ShellCommand_render(&context->commandBuffer, &cmd);
    if(!PCB_ISOK(st)) PCB__return_defer(false);
    if(PCB_String_isEmpty(&cmd)) PCB__return_defer(false);
    PCB_log(PCB_LOGLEVEL_INFO, "Running command \"" PCB_FS_Fmt "\"", cmd.data);
defer:
    PCB_FS_String_destroy(&cmd);
    return result;
}

PCB_BuildContext PCB_BuildContext_create(PCB_BuildOptions options) {
    PCB_BuildContext context = PCB_ZEROED;
    PCB_BuildContext_init(&context, options);
    return context;
}

void PCB_BuildContext_reset(PCB_BuildContext* context) {
    PCB_BuildContext_ResetOptions opt = PCB_ZEROED;
    PCB_BuildContext_reset_opt(context, &opt);
}

void PCB_BuildContext_reset_opt(
    PCB_BuildContext* context, const PCB_BuildContext_ResetOptions* opt
) {
    PCB_CHECK_SELF(context, );
    PCB_CHECK_NULL(opt, );
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_COMPILER)) {
        context->compiler.kind    = PCB_COMPILER_RT_UNKNOWN;
        context->compiler.version = 0;
        context->compiler.path    = NULL;
    }
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_BUILD_PATH))
        context->buildPath = NULL;
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_OUTPUT_PATH))
        context->outputPath = NULL;
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_TARGET)) {
        context->target.arch     = PCB_ARCH_RT_UNKNOWN;
        context->target.platform = PCB_PLATFORM_RT_UNKNOWN;
    }
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_SOURCES))
        PCB_Vec_reset(&context->sources);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_SOURCE_PROBE))
        context->sourceProbe = NULL;
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_INCLUDES))
        PCB_Vec_reset(&context->includes);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_LIBS))
        PCB_Vec_reset(&context->libs);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_STATIC_LIBS))
        PCB_Vec_reset(&context->staticLibs);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_LIB_SRCH_PATHS))
        PCB_Vec_reset(&context->librarySearchPaths);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_DIAGNOSTICS))
        PCB_Vec_reset(&context->diagnosticFlags);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_DEBUG_FLAGS))
        PCB_Vec_reset(&context->debugFlags);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_OPTIMIZATION_FLAGS))
        PCB_Vec_reset(&context->optimizationFlags);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_DEFINES))
        PCB_Vec_reset(&context->preprocessorFlags.defines);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_UNDEFINES))
        PCB_Vec_reset(&context->preprocessorFlags.undefines);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_COMPILER_FLAGS))
        PCB_Vec_reset(&context->otherCompilerFlags);
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_LINKER_FLAGS))
        PCB_Vec_reset(&context->otherLinkerFlags);

    PCB_String_reset(&context->currentSourcePath);
    PCB_String_reset(&context->currentBuildPath);
    PCB_ShellCommand_reset(&context->commandBuffer);
    PCB_Vec_forEach_it(&context->processes, process, PCB_Process)
        PCB_Process_destroy(process);
    PCB_Vec_reset(&context->processes);
    PCB_Vec_reset(&context->sourceFiles);

    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_OBJECT_FILES)) {
        PCB_Vec_reset(&context->objectFiles.list);
        PCB_Arena_restore_to(context->objectFiles.arena, context->objectFiles.mark);
    }
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_STANDARD))
        context->standard = 0;
    if(!(opt->flags & PCB_BUILDCONTEXT_RESETFLAG_KEEP_FLAGS))
        context->flags.all = 0;

    PCB_Arena_restore_to(context->arena, context->mark);
}

void PCB_BuildContext_destroy(PCB_BuildContext* context) {
    PCB_CHECK_SELF(context, );
    //copy pasta lets goooooo
    context->compiler.kind = PCB_COMPILER_RT_UNKNOWN;
    context->compiler.version = 0;
    context->compiler.path = NULL;
    context->buildPath = NULL;
    context->outputPath = NULL;
    context->target.arch = PCB_ARCH_RT_UNKNOWN;
    context->target.platform = PCB_PLATFORM_RT_UNKNOWN;
    PCB_Vec_destroy(&context->sources);
    context->sourceProbe = NULL;
    PCB_Vec_destroy(&context->includes);
    PCB_Vec_destroy(&context->libs);
    PCB_Vec_destroy(&context->staticLibs);
    PCB_Vec_destroy(&context->librarySearchPaths);
    PCB_Vec_destroy(&context->diagnosticFlags);
    PCB_Vec_destroy(&context->debugFlags);
    PCB_Vec_destroy(&context->optimizationFlags);
    PCB_Vec_destroy(&context->preprocessorFlags.defines);
    PCB_Vec_destroy(&context->preprocessorFlags.undefines);
    PCB_Vec_destroy(&context->otherCompilerFlags);
    PCB_Vec_destroy(&context->otherLinkerFlags);
    PCB_String_destroy(&context->currentSourcePath);
    PCB_String_destroy(&context->currentBuildPath);
    PCB_ShellCommand_destroy(&context->commandBuffer);
    PCB_Vec_forEach_it(&context->processes, process, PCB_Process)
        PCB_Process_destroy(process);
    PCB_Vec_destroy(&context->processes);
    PCB_Vec_destroy(&context->sourceFiles);
    PCB_Vec_destroy(&context->objectFiles.list);
    context->standard = 0;
    context->flags.all = 0;

    if(context->arena != NULL) {
        PCB_Arena_restore(context->arena, context->mark);
        context->mark = NULL;
    }
    PCB_Arena_unref(context->arena);
    context->arena = NULL;

    if(context->objectFiles.arena != NULL) {
        PCB_Arena_restore(context->objectFiles.arena, context->objectFiles.mark);
        context->objectFiles.mark = NULL;
    }
    PCB_Arena_unref(context->objectFiles.arena);
    context->objectFiles.arena = NULL;
}

PCB_Status PCB_needsRebuild(const char *src, const char *out) {
    const PCB_FS_char *src_, *out_;
    PCB_Status result = PCB_CERR_NOMEM;
    if((src_ = PCB_toNativePath(src)) == NULL) return result;
    if((out_ = PCB_toNativePath(out)) == NULL) goto free_src;
    result = PCB_needsRebuild_ne(src_, out_);
    PCB_freeNativePath(out_);
free_src:
    PCB_freeNativePath(src_);
    return result;
}

PCB_Status PCB_needsRebuild_ne(const PCB_FS_char *src, const PCB_FS_char *out) {
    PCB_CHECK_NULL(src, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_CHECK_NULL(out, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    PCB_File_Info info;
    uint64_t tB = 0, tS = 0;
    PCB_Status result = PCB_File_Info_get_ne(&info, out, true);
    if(result.domain == PCB_STATUS_DOMAIN_COMMON && result.code == PCB_CENORES) {
        return PCB_OK(true); //`out` doesn't exist
    } else if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Error getting info about " PCB_FS_Fmt, out);
        return result;
    }
    tB = info.timestamps.modification;
    result = PCB_File_Info_get_ne(&info, src, true);
    if(result.domain == PCB_STATUS_DOMAIN_COMMON && result.code == PCB_CENORES) {
        PCB_log(
            PCB_LOGLEVEL_ERROR,
            "Cannot check if " PCB_FS_Fmt " needs a rebuild because it doesn't exist",
            src
        );
        return result;
    } else if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Error getting info about " PCB_FS_Fmt, src);
        return result;
    }
    tS = info.timestamps.modification;
    if(tB >= tS) return PCB_OK(false);
    return PCB_OK(true);
}

static PCB_Status PCB__BuildContext_needsRebuild_single(
    PCB_BuildContext *context,
    const PCB_FS_char *src,
    const PCB_FS_char *out,
    uint64_t *nobjmt //modification time of the newest object file
) {
    //skip the "whether the source is newer than the cached object file" step
    if(PCB_BuildContext_flags(context).alwaysBuild) return PCB_OK(true);
    //TODO: replace this check with a more sophisticated version that tracks dependencies
    //TODO: replace simple modification time checks with a function that scans
    //dependencies of the given file once it's implemented
    PCB_File_Info info;
    uint64_t tB = 0, tS = 0;
    PCB_Status result = PCB_File_Info_get_ne(&info, out, true);
    if(result.domain == PCB_STATUS_DOMAIN_COMMON && result.code == PCB_CENORES) {
        return PCB_OK(true); //`out` doesn't exist
    } else if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Error getting info about " PCB_FS_Fmt, out);
        return result;
    }
    tB = info.timestamps.modification;
    if(nobjmt != NULL) {
        if(*nobjmt < tB) *nobjmt = tB;
    }
    result = PCB_File_Info_get_ne(&info, src, true);
    if(result.domain == PCB_STATUS_DOMAIN_COMMON && result.code == PCB_CENORES) {
        PCB_log(
            PCB_LOGLEVEL_ERROR,
            "Cannot check if " PCB_FS_Fmt " needs a rebuild because it doesn't exist",
            src
        );
        return result;
    } else if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Error getting info about " PCB_FS_Fmt, src);
        return result;
    }
    tS = info.timestamps.modification;
    if(tB >= tS) return PCB_OK(false);
    return PCB_OK(true);
}

static PCB_Status PCB__BuildContext_needsRebuild_single_char(
    PCB_BuildContext *context, const char *src, const char *out, uint64_t *nobjmt
) {
    if(PCB_BuildContext_flags(context).alwaysBuild) return PCB_OK(true);
    const PCB_FS_char *src_, *out_;
    PCB_Status result = PCB_CERR_NOMEM;
    if((src_ = PCB_toNativePath(src)) == NULL) return result;
    if((out_ = PCB_toNativePath(out)) == NULL) goto free_src;
    result = PCB__BuildContext_needsRebuild_single(context, src_, out_, nobjmt);
    PCB_freeNativePath(out_);
free_src:
    PCB_freeNativePath(src_);
    return result;
}

static void PCB__build_log(const PCB_FS_char *src, const PCB_FS_char *obj, size_t rpad) {
    PCB_log(PCB_LOGLEVEL_INFO, "Compiling %-*" PCB_PRIFS " to %" PCB_PRIFS "...", (int)rpad, src, obj);
}

static PCB_Status PCB__build_file(
    PCB_BuildContext *context,
    const PCB_FS_char *src,
    const PCB_FS_char *obj,
    bool addToObjs,
    uint64_t *nobjmt,
    size_t log_rpad
) {
    PCB_Status result = PCB_OK();
    PCB_Process process = PCB_Process_init();
    PCB_ShellCommand *cmd = &context->commandBuffer;
    PCB__logTrace("In: " PCB_FS_Fmt ", out: " PCB_FS_Fmt, src, obj);
    //`needsRebuild` was already called on `src` and `obj`
    if(!PCB_BuildContext_flags(context).buildImmediately) goto compile;

    result = PCB__BuildContext_needsRebuild_single(context, src, obj, nobjmt);
    if(!PCB_ISOK(result)) return result;
    if(!result.code) goto afterCompile;
compile:
    result = PCB_OK();
    cmd->argv.data[cmd->argv.length - 2] = obj;
    cmd->argv.data[cmd->argv.length - 1] = src;

    PCB_BuildContext_flags(context).rebuiltAnything = true;

    PCB__build_log(src, obj, log_rpad);
#if defined(PCB_DEBUG_SELF) && PCB_DEBUG_SELF+0
    if(!PCB__BuildContext_logCommand(context)) return PCB_CERR_NOMEM;
#endif //PCB_DEBUG
    result = PCB_ShellCommand_runBg(&context->commandBuffer, &process);
    if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Failed to run " PCB_FS_Fmt, cmd->argv.data[0]);
        goto defer;
    }
    switch(PCB_BuildContext_flags(context).parallel) {
#ifdef PCB_BUILD_0_AS_PARALLEL
      case 1: { //no parallel
#else
      case 0: { //no parallel
#endif //PCB_BUILD_0_AS_PARALLEL
        result = PCB_Process_wait(&process);
        if(!PCB_ISOK(result)) {
            PCB_Process_destroy(&process);
            PCB_Status_log(result, "Error waiting for child process");
            goto defer;
        }
        result = PCB_Process_getExitCode(&process); PCB_Process_destroy(&process);
        if(!PCB_ISOK(result)) {
            PCB_Status_log(result, "Failed to get exit code"); goto defer;
        }
        if(result.code == 0) break;
        result = PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_COMPILATION_ERROR);
        goto defer;
      }
      default: {
        size_t parallel = PCB_BuildContext_flags(context).parallel;
        int index;
        PCB_Process *p;
        if(context->processes.length < parallel) {
            int res;
            PCB_Vec_try_append(&context->processes, process, res);
            if(res == PCB_VEC_OK) { process = PCB_Process_init(); break; }
            else PCB__return_defer(PCB_CERR_NOMEM); //IOV is unrealistic
        }
        index = PCB_Processes_waitForAny(&context->processes);
        if(index < 0) {
            result = PCB_STATUS_NATIVE_SYSTEM_API();
            PCB_Status_log(result, "Error waiting for child process");
            goto defer;
        }
        p = &context->processes.data[index];
        result = PCB_Process_getExitCode(p); PCB_Process_destroy(p);
        if(!PCB_ISOK(result)) {
            PCB_Status_log(result, "Failed to get exit code"); goto defer;
        }
        if(result.code != 0) {
            result = PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_COMPILATION_ERROR);
            goto defer;
        }
        *p = process;
        process = PCB_Process_init();
        break;
      }
    }
afterCompile:
    if(addToObjs) {
        const PCB_FS_char *obj_ = PCB_Arena_FS_strdup(
            context->objectFiles.arena, cmd->argv.data[cmd->argv.length - 2]
        );
        if(obj_ == NULL) PCB__return_defer(PCB_CERR_NOMEM);
        PCB_FS_CStrings_append(&context->objectFiles.list, obj_);
    }
defer:
    if(PCB_Process_isValid(&process)) {
#if PCB_PLATFORM_POSIX
        PCB_Process_wait(&process);
#endif //otherwise it's a kernel memory leak of a zombie process
        PCB_Process_destroy(&process);
    }
    cmd->argv.data[cmd->argv.length - 1] = NULL;
    cmd->argv.data[cmd->argv.length - 2] = NULL;
    return result;
}

typedef struct {
    PCB_FS_Iterator it;
    struct {
        PCB_FS_String path;
        size_t depth;
    } obj;
} PCB__BuildContext_Sourcemap_State;

static PCB_Status PCB__BuildContext_Sourcemap_State_init(
    PCB__BuildContext_Sourcemap_State *ss, const char *srcdir, const char *objdir
) {
    PCB_FS_String *obj = &ss->obj.path;
    PCB_Status result;
    bool ok;
    {
        const PCB_FS_char *nsrcdir = PCB_toNativePath(srcdir);
        if(nsrcdir == NULL) return PCB_CERR_NOMEM;
        result = PCB_FS_Iterator_init(
            &ss->it, nsrcdir,
            PCB_FS_ITERATOR_FLAG_FOLLOW_SYMLINKS,
            0
        );
        PCB_freeNativePath(nsrcdir);
    }
    if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Could not open directory %s", srcdir);
        return result;
    }
    {
        const PCB_FS_char *nobjdir = PCB_toNativePath(objdir);
        if(nobjdir == NULL) PCB__return_defer(PCB_CERR_NOMEM);
        ok = PCB_FS_String_append_cstr(&ss->obj.path, nobjdir);
        PCB_freeNativePath(nobjdir);
    }
    if(!ok) PCB__return_defer(PCB_CERR_NOMEM);
    if(!PCB_ISOK(result = PCB_FS_mkdir_if_not_exists_ne(obj->data))) {
        PCB_Status_log(result, "Failed to create directory " PCB_FS_Fmt, obj->data);
        goto defer;
    }
    if(!PCB_FS_String_setSuffix_char(obj, PCB_FS_DIR_DELIM))
        PCB__return_defer(PCB_CERR_NOMEM);
    ss->obj.depth = 1;
    return PCB_OK();
defer:
    PCB_FS_String_destroy(obj);
    PCB_FS_Iterator_destroy(&ss->it);
    return result;
}

typedef enum {
    PCB__BUILD_DIRENT_ACTION_REG,
    PCB__BUILD_DIRENT_ACTION_SKIP,
    PCB__BUILD_DIRENT_ACTION_DIR,
} PCB__Build_Dirent_Action;

static PCB_Status PCB__build_dirent_decide(const PCB_FS_Iterator *it, PCB_FS_String *obj) {
    PCB_FileType ft = (PCB_FileType)(it->ent->info.type & PCB_FILETYPE_SYMLINK_IGN);
    PCB_FS_StringView filename = PCB_FS_StringView_from_parts(it->ent->name, it->ent->namelength);
    const PCB_FS_String *src = &it->current_filepath;
    PCB_Status result;
    switch(it->ent->info.type & PCB_FILETYPE_SYMLINK_IGN) {
      case PCB_FILETYPE_REG: return PCB_OK(PCB__BUILD_DIRENT_ACTION_REG);
      case PCB_FILETYPE_DIR:
        if(it->stack.length == it->maxdepth) return PCB_OK(PCB__BUILD_DIRENT_ACTION_SKIP);
        if(!PCB_FS_String_append_sv(obj, filename)) return PCB_CERR_NOMEM;
        if(!PCB_FS_String_setSuffix_char(obj, PCB_FS_DIR_DELIM))
            return PCB_CERR_NOMEM;
        if(!PCB_ISOK(result = PCB_FS_mkdir_if_not_exists_ne(obj->data))) {
            PCB_Status_log(result, "Failed to create directory " PCB_FS_Fmt, obj->data);
            return result;
        }
        return PCB_OK(PCB__BUILD_DIRENT_ACTION_DIR);
      case PCB_FILETYPE_STREAM: //fallthrough
      case PCB_FILETYPE_CHAR: //fallthrough
      case PCB_FILETYPE_BLK: {
        const char *label = ft == PCB_FILETYPE_STREAM ? "stream file" : (
            ft == PCB_FILETYPE_CHAR ? "character device" : "block device"
        );
        PCB_log(
            PCB_LOGLEVEL_WARN,
            "What? Why is there a %s (" PCB_FS_Fmt ") in the source "
            "file directory? Skipping.",
            label, src->data
        );
      } return PCB_OK(PCB__BUILD_DIRENT_ACTION_SKIP);
      case PCB_FILETYPE_NONE:
        PCB_log(
            PCB_LOGLEVEL_WARN, "Skipping dangling/deleted symlink " PCB_FS_Fmt,
            src->data
        ); return PCB_OK(PCB__BUILD_DIRENT_ACTION_SKIP);
      case PCB_FILETYPE_UNKNOWN:
        PCB_log(PCB_LOGLEVEL_WARN, "dunno what is " PCB_FS_Fmt ", skipping", src->data);
        return PCB_OK(PCB__BUILD_DIRENT_ACTION_SKIP);
      case PCB_FILETYPE_ERROR:
        PCB__BUG("Erroneous entry was reported as success by `PCB_FS_Iterator_next()`.");
      default: PCB_Unreachable;
    }
}

static PCB_Status PCB__BuildContext_getlang(
    const PCB_BuildContext *context, PCB_FS_StringView srcv
) {
    (void)context;
    if(PCB_FS_StringView_endsWith(srcv, PCB_FS_SV_LIT(PCB_FS_LIT(".c"))))
        return PCB_OK(PCB_LANG_C);
    if(PCB_FS_StringView_endsWith(srcv, PCB_FS_SV_LIT(PCB_FS_LIT(".cpp"))))
        return PCB_OK(PCB_LANG_CPP);
    if(PCB_FS_StringView_endsWith(srcv, PCB_FS_SV_LIT(PCB_FS_LIT(".s"))))
        return PCB_OK(PCB_LANG_ASM);
    return PCB_OK(PCB_LANG_NONE);
}

static PCB_Status PCB__BuildContext_Sourcemap_State_advance(
    PCB__BuildContext_Sourcemap_State *ss, const PCB_BuildContext *context
) {
    const PCB_FS_String *src = &ss->it.current_filepath;
    PCB_FS_String *obj = &ss->obj.path;
    const PCB_Compiler_RT c = context->compiler.kind;
    const PCB_FS_StringView obj_ext = PCB_build_preferred_obj_file_ext(c);
    bool skip = false;
    while(true) {
        PCB_Status result = PCB_FS_Iterator_next(&ss->it, skip);
        PCB_FS_StringView sv;
        PCB_Language lang;
        if(!PCB_ISOK(result)) {
            if(result.domain == PCB_STATUS_DOMAIN_COMMON && result.code == PCB_CENOMEM)
                return result;
            PCB_Status_log(result, "Skipping " PCB_FS_Fmt, src->data);
            skip = true; continue;
        }
        if(result.code == 0) break;
        while(ss->obj.depth > ss->it.stack.length) {
            PCB_FS_String_truncate_until_char(obj, PCB_FS_DIR_DELIM);
            PCB_FS_String_pop(obj);
            --ss->obj.depth;
        }
        PCB_FS_String_truncate_until_char(obj, PCB_FS_DIR_DELIM);
        ss->obj.depth = ss->it.stack.length;
        sv = PCB_FS_StringView_from_parts(ss->it.ent->name, ss->it.ent->namelength);
        skip = false;
        if(!PCB_ISOK(result = PCB__build_dirent_decide(&ss->it, obj))) return result;
        switch((PCB__Build_Dirent_Action)result.code) {
          case PCB__BUILD_DIRENT_ACTION_REG: break;
          case PCB__BUILD_DIRENT_ACTION_SKIP: continue;
          case PCB__BUILD_DIRENT_ACTION_DIR: ++ss->obj.depth; continue;
          default: PCB_Unreachable;
        }
        if(context->sourceProbe != NULL)
            result = context->sourceProbe(context, PCB_View_Vec_A_T(src, PCB_FS_StringView));
        else
            result = PCB__BuildContext_getlang(context, PCB_View_Vec_A_T(src, PCB_FS_StringView));
        if(!PCB_ISOK(result)) return result;
        lang = (PCB_Language)result.code;
        if(lang == PCB_LANG_NONE) continue;

        if(!PCB_FS_String_append_sv(obj, sv)) return PCB_CERR_NOMEM;
        PCB_FS_String_truncate_until_char(obj, '.');
        if(!PCB_FS_String_append_sv(obj, obj_ext)) return PCB_CERR_NOMEM;
        return PCB_OK(lang);
    }
    return PCB_OK(PCB_LANG_NONE);
}

static void PCB__BuildContext_Sourcemap_State_destroy(
    PCB__BuildContext_Sourcemap_State *ss
) {
    PCB_FS_String_destroy(&ss->obj.path);
    PCB_FS_Iterator_destroy(&ss->it);
    ss->obj.depth = 0;
}

static PCB_Status PCB__build_directory(
    PCB_BuildContext *context, const char *srcdir, const char *objdir, uint64_t *nobjmt
) {
    PCB__BuildContext_Sourcemap_State ss = PCB_ZEROED;
    const PCB_FS_String *src = &ss.it.current_filepath, *obj = &ss.obj.path;
    const PCB_FS_char *compiler_path = PCB_toNativePath(context->compiler.path);
    if(compiler_path == NULL) return PCB_CERR_NOMEM;
    PCB_Status result = PCB__BuildContext_Sourcemap_State_init(&ss, srcdir, objdir);
    if(!PCB_ISOK(result)) {
        PCB_freeNativePath(compiler_path);
        return result;
    }

    while(true) {
        result = PCB__BuildContext_Sourcemap_State_advance(&ss, context);
        if(!PCB_ISOK(result)) goto defer;
        //Not sure if we even want to do any language-specific logic if users
        //can arrange it themselves. It's kept in case such thing is needed in the future.
        switch((PCB_Language)result.code) {
          case PCB_LANG_NONE: PCB__return_defer(PCB_OK());
          case PCB_LANG_C: {
#ifdef __cplusplus
            if(PCB_BuildContext_flags(context).ccInCpp)
                context->commandBuffer.argv.data[0] = PCB_FS_LIT(PCB_COMPILER_PATH_ALT);
#endif //C++?
            if(!PCB_ISOK(result = PCB__build_file(context, src->data, obj->data, true, nobjmt, 0)))
                goto defer;
#ifdef __cplusplus
                if(PCB_BuildContext_flags(context).ccInCpp)
                    context->commandBuffer.argv.data[0] = compiler_path;
#endif //C++?
          } break;
          case PCB_LANG_CPP: {
#ifndef __cplusplus
            if(PCB_BuildContext_flags(context).ccInCpp) {
                context->commandBuffer.argv.data[0] = PCB_FS_LIT(PCB_COMPILER_PATH_ALT);
            } else {
                PCB_log(
                    PCB_LOGLEVEL_WARN, "C++ source file " PCB_FS_Fmt " in a C-only "
                    "build, skipping", src->data
                ); continue;
            }
#endif //!C++?
            if(!PCB_ISOK(result = PCB__build_file(context, src->data, obj->data, true, nobjmt, 0)))
                goto defer;
#ifndef __cplusplus
            if(PCB_BuildContext_flags(context).ccInCpp)
                context->commandBuffer.argv.data[0] = compiler_path;
#endif //!C++?
          } break;
          case PCB_LANG_ASM:
            if(!PCB_ISOK(result = PCB__build_file(context, src->data, obj->data, true, nobjmt, 0)))
                goto defer;
            break;
          case PCB_LANG_COUNT:
          default: PCB_Unreachable;
        }
    }
    result = PCB_OK();
defer:
    PCB__BuildContext_Sourcemap_State_destroy(&ss);
    PCB_freeNativePath(compiler_path);
    return result;
}

static PCB_Status PCB__BuildContext_gatherSources_dir(
    PCB_BuildContext *context, const char *srcdir, const char *objdir, uint64_t *nobjmt
) {
    PCB__BuildContext_Sourcemap_State ss = PCB_ZEROED;
    const PCB_FS_String *src = &ss.it.current_filepath, *obj = &ss.obj.path;
    PCB_FS_CStrings *srcs = &context->sourceFiles,
                    *objs = &context->objectFiles.list;
    PCB_Status result = PCB__BuildContext_Sourcemap_State_init(&ss, srcdir, objdir);
    if(!PCB_ISOK(result)) return result;

    while(true) {
        const PCB_FS_char *src_, *obj_;
        result = PCB__BuildContext_Sourcemap_State_advance(&ss, context);
        if(!PCB_ISOK(result)) goto defer;
        if(result.code == PCB_LANG_NONE) break;
        obj_ = PCB_Arena_FS_strdup(context->objectFiles.arena, obj->data);
        if(obj_ == NULL) PCB__return_defer(PCB_CERR_NOMEM);
        if(!PCB_BuildContext_flags(context).deferModChecks) {
            result = PCB__BuildContext_needsRebuild_single(
                context, src->data, obj->data, nobjmt
            );
            if(!PCB_ISOK(result)) goto defer;
            if(!result.code) {
                PCB_FS_CStrings_append(objs, obj_);
                continue; //only add object file, needed for linking
            }
        }
        src_ = PCB_Arena_FS_strdup(context->arena, src->data);
        if(src_ == NULL) PCB__return_defer(PCB_CERR_NOMEM);
        PCB_FS_CStrings_append(srcs, src_);
        if(objs->length < srcs->length) PCB_FS_CStrings_append(objs, obj_);
        else {
            //srcs: [ "b.c" ]
            //objs: [ "a.o", "c.o" ] -> [ "b.o", "c.o", "a.o" ]
            //We lose the original order, but who cares
            const PCB_FS_char *old = objs->data[srcs->length - 1];
            objs->data[srcs->length - 1] = obj_;
            PCB_FS_CStrings_append(objs, old);
        }
    }
    result = PCB_OK();
defer:
    PCB__BuildContext_Sourcemap_State_destroy(&ss);
    return result;
}

static PCB_Status PCB__BuildContext_isSingleFile(PCB_BuildContext *context) {
    PCB_CHECK_SELF(context, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    if(context->sources.length > 1 || context->sources.length == 0) return PCB_OK(false);
    PCB_File_Info info;
    const char *src = context->sources.data[0];
    PCB_Status result = PCB_File_Info_get(&info, src, true);
    if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Failed to get info about file %s", src);
        return result;
    }
    switch(info.type & PCB_FILETYPE_SYMLINK_IGN) {
      case PCB_FILETYPE_REG: return PCB_OK(true);
      case PCB_FILETYPE_DIR: return PCB_OK(false);
      case PCB_FILETYPE_NONE:
        PCB_log(PCB_LOGLEVEL_ERROR, "Specified source (%s) doesn't exist", src);
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CENORES);
      case PCB_FILETYPE_STREAM: //fallthrough
      case PCB_FILETYPE_CHAR: //fallthrough
      case PCB_FILETYPE_BLK:
        PCB_log(PCB_LOGLEVEL_ERROR, "Invalid type of %s for building", src);
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL);
      case PCB_FILETYPE_UNKNOWN:
        PCB_log(PCB_LOGLEVEL_ERROR, "Can't determine what is %s", src);
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEINVAL); //should be something else
      case PCB_FILETYPE_ERROR:
        PCB__BUG("PCB_File_Info returned success with info.type set to ERROR");
      case PCB_FILETYPE_SYMLINK:
      default: PCB_Unreachable;
    }
}

static void PCB__BuildContext_logutd(PCB_BuildContext* context, const char *out) {
    if(PCB_BuildContext_flags(context).noutd) return;
    if(out == NULL) out = "Target";
    PCB_log(PCB_LOGLEVEL_INFO, "%s is up-to-date.", out);
}

static bool PCB__BuildContext_logCommandTemplate(PCB_BuildContext *context) {
    bool result = true;
    PCB_FS_String cmd = PCB_ZEROED;
    PCB_Status st = PCB_ShellCommand_render(&context->commandBuffer, &cmd);
    if(!PCB_ISOK(st)) PCB__return_defer(false);
    if(PCB_String_isEmpty(&cmd)) PCB__return_defer(false);
    PCB_log(
        PCB_LOGLEVEL_INFO,
        "Command template used: \"" PCB_FS_Fmt " <output path> <source path>\"",
        cmd.data
    );
defer:
    PCB_FS_String_destroy(&cmd);
    return result;
}

static PCB_Status PCB__BuildContext_parseCompilerFlags(PCB_BuildContext *context) {
    const PCB_Compiler_RT c = context->compiler.kind;
    PCB_ShellCommand *cmd = &context->commandBuffer;
    if(context->compiler.path == NULL) {
        PCB_log(
            PCB_LOGLEVEL_INFO,
            "No compiler path specified, will default to \""
            PCB_COMPILER_PATH "\""
        );
        context->compiler.path = PCB_COMPILER_PATH;
    }

    /*
     * The order of arguments passed to the compiler is as follows:
     * <compiler path> <standard> <warnings> <debug flags>
     * <optimization flags> <preprocessor flags> <includes>
     * <other flags> (whatever else...)
     */

    //1. Compiler path
#if PCB_PLATFORM_WINDOWS
    if(c == PCB_COMPILER_RT_MSVC) {
        PCB_Status st = PCB__setup_baked_msvc_environment(context, false);
        if(!PCB_ISOK(st)) {
            PCB_Status_log(st, "Failed to setup baked MSVC environment");
            return st;
        }
    }
#endif
    PCB_ShellCommand_append_arg(cmd, context->compiler.path);
    //1½: MSVC scheiße
    if(context->compiler.kind == PCB_COMPILER_RT_MSVC) {
        //These options are forced upon everyone for their own sanity.
        PCB_ShellCommand_append_args(
            cmd,
            "/nologo", //nobody cares, shut up and don't be noisy
            "/EHsc",   //EHa only makes the code nonportable
            "/utf-8"   //there is absolutely no reason to use anything other than Unicode
            //"/options:strict" //TODO: only in VS2022 17.0
        );
        //EHsc is used for compatibility with other compilers as EHa is not portable
        //TODO: flag for enabling EHa over EHsc when using MSVC
    }
    //2. The specified language standard
    {
        const char *std = PCB_build_flag_standard(
            context->standard,
            context->arena,
            context->compiler.kind,
//TODO: move this to runtime
#ifdef __cplusplus
            true,
#else
            false,
#endif
            PCB_BuildContext_flags(context).gnu
        );
        if(std == NULL) return PCB_CERR_NOMEM;
        else if(*std != '\0') //empty string
            PCB_ShellCommand_append_arg(cmd, std);
        //MSVC does NOT set "__cplusplus" unless "/Zc:__cplusplus" is added for...reasons.
        if(context->compiler.kind == PCB_COMPILER_RT_MSVC)
            PCB_ShellCommand_append_arg(cmd, "/Zc:__cplusplus");

    }
    //3. Warning flags
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->diagnosticFlags, PCB_CStringsView),
        NULL, "Warning flag"
    )) return PCB_CERR_NOMEM;
    //4. Debug flags
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->debugFlags, PCB_CStringsView),
        NULL, "Debug flag"
    )) return PCB_CERR_NOMEM;
    //5. Optimization flags
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->optimizationFlags, PCB_CStringsView),
        NULL, "Optimization flag"
    )) return PCB_CERR_NOMEM;
    //6. Preprocessor flags
    PCB_static_assert(PCB_COMPILER_RT_COUNT == 5,);
    static const char *const FMTS_DEFINE[5][2] = {
        { NULL, "%s%s" },
        { "-D%s", "-D%s=%s" }, { "-D%s", "-D%s=%s" },
        { "/D%s", "/D%s=%s" }, { "-D%s", "-D%s=%s" },
    };
    if(!PCB__BuildContext_parseFlags_pairs(
        context, PCB_View_Vec_A_T(&context->preprocessorFlags.defines, PCB_CStringPairsView),
        FMTS_DEFINE[c], "Preprocessor define flag"
    )) return PCB_CERR_NOMEM;
    static const char *const FMTS_UNDEFINE[5] = {NULL, "-U%s", "-U%s", "/U%s", "-U%s"};
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->preprocessorFlags.undefines, PCB_CStringsView),
        FMTS_UNDEFINE[c], "Preprocessor undefine flag"
    )) return PCB_CERR_NOMEM;
    //7. Include directories
    static const char *const FMTS_INCLUDE[5] = {NULL, "-I%s", "-I%s", "/I%s", "-I%s"};
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->includes, PCB_CStringsView),
        FMTS_INCLUDE[c], "Include directory flag"
    )) return PCB_CERR_NOMEM;

    //8. Other flags
    if(PCB_BuildContext_flags(context).buildType == PCB_BUILDTYPE_DYNAMICLIB) {
        switch(context->compiler.kind) {
          case PCB_COMPILER_RT_UNKNOWN: break;
          case PCB_COMPILER_RT_GCC:
          case PCB_COMPILER_RT_CLANG:
            PCB_ShellCommand_append_arg(cmd, "-fPIC");
            break;
          case PCB_COMPILER_RT_MSVC: break; //DLLs don't use PIC
          case PCB_COMPILER_RT_TCC:
            PCB_log( //TODO: Not necessarily true on Windows
                PCB_LOGLEVEL_WARN,
                "TCC doesn't support position-independent code"
            ); break;
          case PCB_COMPILER_RT_COUNT:
          default: PCB_Unreachable;
        }
    }
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->otherCompilerFlags, PCB_CStringsView),
        NULL, "Other compiler flag"
    )) return PCB_CERR_NOMEM;
    return PCB_OK();
}

static PCB_Status PCB__BuildContext_parseArchiverFlags(
    PCB_BuildContext* context, const char *out
) {
    const PCB_Compiler_RT c = context->compiler.kind;
    switch(c) {
      case PCB_COMPILER_RT_GCC:   //fallthrough
      case PCB_COMPILER_RT_CLANG: //fallthrough
      case PCB_COMPILER_RT_TCC:   //Assume GCC-like environment
        PCB_ShellCommand_append_args(&context->commandBuffer, "ar", "rcs");
        break;
      case PCB_COMPILER_RT_MSVC:
        PCB_ShellCommand_append_args(&context->commandBuffer, "lib", "/nologo");
        break;
      case PCB_COMPILER_RT_UNKNOWN: break;
      case PCB_COMPILER_RT_COUNT:
      default: PCB_Unreachable;
    }
    if(c == PCB_COMPILER_RT_MSVC) {
        char *out_ = PCB_Arena_asprintf(context->arena, "/out:%s", out);
        if(out_ == NULL) return PCB_CERR_NOMEM;
        PCB_ShellCommand_append_arg(&context->commandBuffer, out_);
    } else {
        PCB_ShellCommand_append_arg(&context->commandBuffer, out);
    }
    PCB_ShellCommand_append_n_args_ne(
        &context->commandBuffer,
        context->objectFiles.list.data, context->objectFiles.list.length
    );
    return PCB_OK();
}

static PCB_Status PCB__BuildContext_parseLinkerFlags(
    PCB_BuildContext *context, const char *out
) {
    const PCB_Compiler_RT c = context->compiler.kind;
    PCB_ShellCommand *cmd = &context->commandBuffer;
    PCB_Status result = PCB__BuildContext_isSingleFile(context);
    if(!PCB_ISOK(result)) return result;
    //1. Dependent on whether we are building just 1 file or more. If not,
    //the executable to run would be added here prior to calling this function.

    //Linking 1 file in MSVC doesn't require separately invoking the linker,
    //but requires specifying that subsequent flags are linker flags.
    if(result.code && c == PCB_COMPILER_RT_MSVC)
        PCB_ShellCommand_append_arg(cmd, "/link");
    if(PCB_BuildContext_flags(context).buildType == PCB_BUILDTYPE_DYNAMICLIB) {
        switch(c) {
          case PCB_COMPILER_RT_UNKNOWN: break;
          case PCB_COMPILER_RT_GCC: //fallthrough
          case PCB_COMPILER_RT_CLANG: //fallthrough
            //so as not to add the same flag twice,
            //unnecessary but otherwise looks weird
            if(!result.code) PCB_ShellCommand_append_arg(cmd, "-fPIC");
            //fallthrough
          case PCB_COMPILER_RT_TCC:
            PCB_ShellCommand_append_arg(cmd, "-shared");
            break;
          case PCB_COMPILER_RT_MSVC:
            PCB_ShellCommand_append_arg(cmd, "/DLL");
            break;
          case PCB_COMPILER_RT_COUNT:
          default: PCB_Unreachable;
        }
    }
    PCB_static_assert(PCB_COMPILER_RT_COUNT == 5,);
     //2. Object files, if any
    PCB_ShellCommand_append_n_args_ne(
        cmd,
        context->objectFiles.list.data, context->objectFiles.list.length
    );
    //3. Library search paths
    static const char *const FMTS_LIBSEARCHPATHS[5] = {
        NULL, "-L%s", "-L%s", "/LIBPATH:\"%s\"", "-L%s"
    };
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->librarySearchPaths, PCB_CStringsView),
        FMTS_LIBSEARCHPATHS[c], "Library search path"
    )) return PCB_CERR_NOMEM;

    static const char* const FMTS_LIBS[5] = {
        NULL, "-l%s", "-l%s", "%s.lib", "-l%s"
    };
    const bool defstatic = PCB_BuildContext_flags(context).linkStaticallyByDefault;
    //4. Static libraries
    if(context->staticLibs.length > 0) {
        const char *flag = PCB_build_flag_default_to_static_linking(c);
        if(*flag != '\0') PCB_ShellCommand_append_arg(cmd, flag);
        if(!PCB__BuildContext_parseFlags_single(
            context, PCB_View_Vec_A_T(&context->staticLibs, PCB_CStringsView),
            FMTS_LIBS[c], "Static library"
        )) return PCB_CERR_NOMEM;
        if(context->libs.length == 0 && !defstatic) {
            PCB_ShellCommand_append_arg(
                cmd,
                PCB_build_flag_default_to_dynamic_linking(c)
            );
        }
    }

    //5. Dynamic libraries
    if(context->libs.length > 0) {
        if(context->staticLibs.length > 0) { //override the above
            const char *flag = PCB_build_flag_default_to_dynamic_linking(c);
            if(*flag != '\0') PCB_ShellCommand_append_arg(cmd, flag);
        }
        if(!PCB__BuildContext_parseFlags_single(
            context, PCB_View_Vec_A_T(&context->libs, PCB_CStringsView),
            FMTS_LIBS[c], "Library"
        )) return PCB_CERR_NOMEM;
        if(defstatic) {
            const char *flag = PCB_build_flag_default_to_static_linking(c);
            if(*flag != '\0') PCB_ShellCommand_append_arg(cmd, flag);
        }
    }
    //5½: Edge case
    if(context->libs.length == 0 && context->staticLibs.length == 0 && defstatic) {
        const char *flag = PCB_build_flag_default_to_static_linking(c);
        if(*flag != '\0') PCB_ShellCommand_append_arg(cmd, flag);
    }

    //6. Other flags
    if(!PCB__BuildContext_parseFlags_single(
        context, PCB_View_Vec_A_T(&context->otherLinkerFlags, PCB_CStringsView),
        NULL, "Other linker flag"
    )) return PCB_CERR_NOMEM;
    //7.Flag to specify "output name", but only if output path is specified
    if(out != NULL) {
        switch(context->compiler.kind) {
          case PCB_COMPILER_RT_GCC: //fallthrough
          case PCB_COMPILER_RT_CLANG: //fallthrough
          case PCB_COMPILER_RT_TCC:
            PCB_ShellCommand_append_args(
                cmd,
                "-o", out
            ); break;
          case PCB_COMPILER_RT_MSVC: {
            const char *outpath = PCB_Arena_asprintf(
                context->arena, "/out:%s", out
            ); if(outpath == NULL) return PCB_CERR_NOMEM;
            PCB_ShellCommand_append_arg(cmd, outpath);
          } break;
          case PCB_COMPILER_RT_UNKNOWN:
            PCB_log(
                PCB_LOGLEVEL_WARN,
                "Cannot add a flag to specify the output path, skipping"
            ); break;
          case PCB_COMPILER_RT_COUNT:
          default: PCB_Unreachable;
        }
    }
    return PCB_OK();
}

static PCB_Status PCB__build_fromContext_single_compile(
    PCB_BuildContext *context, const PCB_FS_char *src, const PCB_FS_char *obj
) {
    PCB_Status result;
    PCB_ShellCommand *cmd = &context->commandBuffer;
    const PCB_Compiler_RT c = context->compiler.kind;
    const char *flag;

    flag = PCB_build_flag_cwl(c);
    if(*flag != '\0') PCB_ShellCommand_append_arg(cmd, flag);

    flag = PCB_build_flag_output(c);
    if(*flag != '\0') PCB_ShellCommand_append_arg(cmd, flag);

    PCB_ShellCommand_append_args_ne(&context->commandBuffer, obj, src);
    if(!PCB__BuildContext_logCommand(context)) return PCB_CERR_NOMEM;
    result = PCB_ShellCommand_runAndWait(&context->commandBuffer);
    if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Failed to run " PCB_FS_Fmt, cmd->argv.data[0]);
        return result;
    }
    if(result.code != 0) {
        PCB_log(
            PCB_LOGLEVEL_ERROR,
            "Encountered an error during compilation, aborting build."
        );
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_COMPILATION_ERROR);
    }
    PCB_ShellCommand_reset(&context->commandBuffer);
    PCB_FS_CStrings_append(&context->objectFiles.list, obj);
    PCB_BuildContext_flags(context).rebuiltAnything = true;
    return PCB_OK();
}

static PCB_Status PCB__build_fromContext_single(PCB_BuildContext *context) {
    PCB_Status result;
    PCB_ShellCommand *cmd = &context->commandBuffer;
    const PCB_BuildType bt = PCB_BuildContext_flags(context).buildType;
    PCB__logTrace("Building a single file...");
    //parallel building doesn't make sense for a single file
#ifdef PCB_BUILD_0_AS_PARALLEL
    PCB_BuildContext_flags(context).parallel = 1;
#else
    PCB_BuildContext_flags(context).parallel = 0;
#endif

    if(context->outputPath == NULL) {
        PCB_log(PCB_LOGLEVEL_ERROR, "%s", PCB_BUILD_RESULT_NO_NAME_1SRC_STR);
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_NO_NAME_1SRC);
    }
    //may be for whatever reason set to `true` prior to here
    PCB_BuildContext_flags(context).rebuiltAnything = false;
    const char *src = context->sources.data[0], *obj = NULL, *out = context->outputPath;
    if(PCB_BuildContext_flags(context).cwl || bt == PCB_BUILDTYPE_STATICLIB) {
        if(context->buildPath == NULL) {
            PCB_log(PCB_LOGLEVEL_ERROR, "%s for single file build", PCB_BUILD_RESULT_NO_BUILD_PATH_STR);
            return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_NO_BUILD_PATH);
        }
        const PCB_Compiler_RT c = context->compiler.kind;
        PCB_StringView base = PCB_FS_Basename(PCB_StringView_from_cstr(src));
        PCB_StringView dot  = PCB_StringView_rsubcstr(base, ".");
        if(!PCB_String_isEmpty(&dot)) base.length = (size_t)(dot.data - base.data);
        char *obj_ = PCB_Arena_asprintf(
            context->arena,
            "%s%c" PCB_SV_Fmt "." PCB_FS_Fmt,
            context->buildPath, PCB_FS_DIR_DELIM, PCB_SV_Arg(base),
            PCB_build_preferred_obj_file_ext(c).data
        );
        if(obj_ == NULL) return PCB_CERR_NOMEM;
        obj = obj_;
        if(PCB_BuildContext_flags(context).cwl) out = obj_;
    }
    if(!PCB_BuildContext_flags(context).cwl) {
        if(!PCB_BuildType_formatName(bt, context->target.platform, &out, context->arena))
            return PCB_CERR_NOMEM;
    }
    const PCB_FS_char *fsrc, *fobj = NULL, *fout;
    if((fsrc = PCB_toNativePath(src)) == NULL) return PCB_CERR_NOMEM;
    if((fout = PCB_toNativePath(out)) == NULL)
        PCB__defer_l(PCB_CERR_NOMEM, defer_src);
    if(PCB_BuildContext_flags(context).cwl) {
        fobj = fout;
    } else if(bt == PCB_BUILDTYPE_STATICLIB) {
        if((fobj = PCB_toNativePath(obj)) == NULL)
            PCB__defer_l(PCB_CERR_NOMEM, defer_out);
    }

    result = PCB__BuildContext_needsRebuild_single(context, fsrc, fout, NULL);
    if(!PCB_ISOK(result)) goto defer;
    if(!result.code) { PCB__BuildContext_logutd(context, out); goto defer; }

    result = PCB__BuildContext_parseCompilerFlags(context);
    if(!PCB_ISOK(result)) goto defer;

    if(PCB_BuildContext_flags(context).cwl || bt == PCB_BUILDTYPE_STATICLIB) {
        result = PCB__build_fromContext_single_compile(context, fsrc, fobj);
        if(!PCB_ISOK(result)) goto defer;

        if(PCB_BuildContext_flags(context).cwl) {
            //`fobj` may be needed after we're done here, dup it.
            const PCB_FS_char *obj_ = PCB_Arena_FS_strdup(context->objectFiles.arena, fobj);
            if(obj_ == NULL) PCB__return_defer(PCB_CERR_NOMEM);
            PCB_FS_CStrings_append(&context->objectFiles.list, obj_);
            PCB__return_defer(PCB_OK());
        }

        result = PCB__BuildContext_parseArchiverFlags(context, out);
        if(!PCB_ISOK(result)) goto defer;
    } else {
        PCB_ShellCommand_append_arg(&context->commandBuffer, src);
        result = PCB__BuildContext_parseLinkerFlags(context, out);
        if(!PCB_ISOK(result)) goto defer;
    }

    if(!PCB__BuildContext_logCommand(context)) PCB__return_defer(PCB_CERR_NOMEM);
    result = PCB_ShellCommand_runAndWait(&context->commandBuffer);
    if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Failed to run " PCB_FS_Fmt, cmd->argv.data[0]);
        goto defer;
    }
    if(result.code != 0) {
        const char *step = bt == PCB_BUILDTYPE_STATICLIB ? "archival" : "compilation";
        PCB_log(PCB_LOGLEVEL_ERROR, "Encountered an error during %s, aborting build.", step);
        result.domain = PCB_STATUS_DOMAIN_PCB_BUILD;
        result.code = bt == PCB_BUILDTYPE_STATICLIB
            ? PCB_BUILD_RESULT_ARCHIVAL_ERROR
            : PCB_BUILD_RESULT_COMPILATION_ERROR;
        goto defer;
    }
    PCB_BuildContext_flags(context).rebuiltAnything = true;
    if(bt == PCB_BUILDTYPE_STATICLIB) {
        PCB_log(PCB_LOGLEVEL_INFO, "Removing temporary " PCB_FS_Fmt, fobj);
        PCB_FS_rm_ne(fobj);
    }
defer:
    if(bt == PCB_BUILDTYPE_STATICLIB) PCB_freeNativePath(fobj);
defer_out: PCB_freeNativePath(fout);
defer_src: PCB_freeNativePath(fsrc);
    return result;
}

static PCB_Status PCB__BuildContext_compile(PCB_BuildContext *context) {
    PCB_Status result = PCB_OK(0);
    const char *flag;
    //modification timestamp of the newest object file
    uint64_t nobjmt = 0;
    uint64_t outmt = 0;

    //Setting up the compile command
    //1-8. Here.
    if(!PCB_ISOK(result = PCB__BuildContext_parseCompilerFlags(context)))
        goto defer;
    //9. Flag to specify "compile only"
    flag = PCB_build_flag_cwl(context->compiler.kind);
    if(*flag != '\0') PCB_ShellCommand_append_arg(&context->commandBuffer, flag);

    //10. Flag to specify "output name"
    flag = PCB_build_flag_output(context->compiler.kind);
    if(*flag != '\0') PCB_ShellCommand_append_arg(&context->commandBuffer, flag);

    /*
     * NOTE: the only thing that changes
     * between building files is "source path" and "output path",
     * i.e. args[args.length - 1] and args[args.length - 2],
     * so changing the command is rather easy.
     */
    //11.Source path, will be replaced when building a file
    PCB_ShellCommand_append_arg(&context->commandBuffer, NULL);
    //12. Output path, will be replaced when building a file
    PCB_ShellCommand_append_arg(&context->commandBuffer, NULL);

    if(context->outputPath != NULL) do {
        PCB_File_Info info;
        result = PCB_File_Info_get(&info, context->outputPath, true);
        if(result.domain == PCB_STATUS_DOMAIN_COMMON && result.code == PCB_CENORES)
            break;
        if(!PCB_ISOK(result)) {
            PCB_Status_log(result, "Failed to get info about %s", context->outputPath);
            goto defer;
        }
        outmt = info.timestamps.modification;
    } while(0);
    //TODO: This needs to be moved to another function,
    //like `PCB__BuildContext_iterateSources`.
    if(context->sources.length == 1) {
        if(PCB_BuildContext_flags(context).buildImmediately) {
            //NOTE: Always logged since we don't know whether anything needs
            //to be rebuilt. Leaving the comment below as future reference.
            //DONE (was a todo): this should only be logged if something is not up-to-date.
            //Current implementation relies on `rebuiltAnything` flag, but this is
            //a posteriori. We need to know that a priori by gathering sources and
            //removing those that don't need to be rebuilt.
            if(!PCB__BuildContext_logCommandTemplate(context))
                PCB__return_defer(PCB_CERR_NOMEM);
            result = PCB__build_directory(
                context, context->sources.data[0], context->buildPath, &nobjmt
            );
            if(!PCB_ISOK(result)) goto defer;
            if(nobjmt > outmt) result = PCB_OK(1);
            goto built;
        }
        if(context->sourceFiles.length > 0) {
            PCB_log(
                PCB_LOGLEVEL_ERROR,
                "sourceFiles field must be empty prior to calling %s."
                "You've either forgot to reset or have added your"
                "own source files here. The latter is not allowed - use"
                "sources instead.",
                __func__
            );
            result.domain = PCB_STATUS_DOMAIN_PCB_BUILD;
            result.code = PCB_BUILD_RESULT_ILLEGAL_USER_STATE;
            goto defer;
        }
        result = PCB__BuildContext_gatherSources_dir(
            context, context->sources.data[0], context->buildPath, &nobjmt
        );
        if(!PCB_ISOK(result)) goto defer;
        if(PCB_BuildContext_flags(context).deferModChecks) {
            PCB_TODO("Builds with deferred modification checks");
        }
        if(context->sourceFiles.length == 0) return PCB_OK(outmt == 0);
        const size_t L = context->sourceFiles.length;
        if(L > 0 && !PCB__BuildContext_logCommandTemplate(context))
            PCB__return_defer(PCB_CERR_NOMEM);
        //For logs to be nicely aligned.
        size_t max_srclen = 0;
        for(size_t i = 0; i < L; i++) {
            size_t srclen = PCB_FS_strlen(context->sourceFiles.data[i]);
            if(srclen > max_srclen) max_srclen = srclen;
        }
        for(size_t i = 0; i < L; i++) {
            const PCB_FS_char *src = context->sourceFiles.data[i];
            const PCB_FS_char *obj = context->objectFiles.list.data[i];
            result = PCB__build_file(context, src, obj, false, NULL, max_srclen);
            if(!PCB_ISOK(result)) goto defer;
        }
        result = PCB_OK(1);
    } else if(context->sources.length == 0) {
        return PCB_OK(0);
    } else {
        /* builds with multiple sources
         * are treated differently: each source directory's
         * structure is mirrored in a subdirectory of the build
         * directory of the same name as the source directory
         */
        PCB_TODO("PCB_build_fromContext/multiple sources");
        for(size_t i = 0; i < context->sources.length; i++) {
            size_t bL = context->currentBuildPath.length;
            if(!PCB_String_append_cstr(
                &context->currentBuildPath, context->sources.data[i]
            )) PCB__return_defer(PCB_CERR_NOMEM);
            if(!PCB_String_setSuffix_char(
                &context->currentBuildPath, '/'
            )) PCB__return_defer(PCB_CERR_NOMEM);
            result = PCB__build_directory(
                context, context->sources.data[i],
                context->currentBuildPath.data, &nobjmt
            );
            if(!PCB_ISOK(result)) goto error;
            context->currentBuildPath.data[
                context->currentBuildPath.length = bL
            ] = '\0';
            continue;

        error:
            context->currentBuildPath.data[
                context->currentBuildPath.length = bL
            ] = '\0';
            goto defer;
        }
    }
built:
    //TODO: replace with `PCB_Processes_waitForAll/Range`
    PCB_Vec_forEach_it(&context->processes, it, PCB_Process) {
        if(!PCB_Process_isValid(it)) continue;
        PCB_Status st = PCB_Process_wait(it);
        if(!PCB_ISOK(st)) {
            PCB_Status_log(st, "Waiting for child process to exit failed");
            result = st;
            continue;
        }
        if(!PCB_ISOK(result)) continue;
        st = PCB_Process_getExitCode(it);
        if(!PCB_ISOK(st)) { result = st; continue; }
        if(st.code == 0) continue;
        result.domain = PCB_STATUS_DOMAIN_PCB_BUILD;
        result.code = PCB_BUILD_RESULT_COMPILATION_ERROR;
    }
defer:
    return result;
}

PCB_Status PCB_build_fromContext(PCB_BuildContext* context) {
    PCB_CHECK_SELF(context, PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CEFAULT));
    if(context->sources.length == 0 && !PCB_BuildContext_flags(context).lwc) {
        PCB_log(PCB_LOGLEVEL_ERROR, "%s", PCB_BUILD_RESULT_NO_SRC_STR);
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_NO_SRC);
    }
    PCB_Status result = PCB__BuildContext_isSingleFile(context);
    if(!PCB_ISOK(result)) return result;
    else if(result.code) return PCB__build_fromContext_single(context);
    if(PCB_BuildContext_flags(context).cwl && PCB_BuildContext_flags(context).lwc) {
        //Usually this doesn't make sense as it'd imply a no-op.
        //If so, why even call this function?
        PCB_log(
            PCB_LOGLEVEL_ERROR,
            "\"compile without linking\" and \"link without compiling\" "
            "cannot be specified at the same time"
        );
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_ILLEGAL_USER_STATE);

    }
    if(context->buildPath == NULL) {
        PCB_log(PCB_LOGLEVEL_ERROR, "%s", PCB_BUILD_RESULT_NO_BUILD_PATH_STR);
        return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_NO_BUILD_PATH);
    }
    if(PCB_BuildContext_flags(context).deferModChecks) {
        PCB_log(PCB_LOGLEVEL_ERROR, "Deferring modification checks is not implemented");
        return PCB_STATUS(PCB_STATUS_DOMAIN_COMMON, PCB_CESTUB);
    }

    //may be for whatever reason set to `true` prior to here
    PCB_BuildContext_flags(context).rebuiltAnything = false;
    const char *out = context->outputPath;
    if(!PCB_BuildContext_flags(context).cwl) {
        if(out == NULL) {
            PCB_log(PCB_LOGLEVEL_ERROR, "%s", PCB_BUILD_RESULT_NO_NAME_NON_COMP_STR);
            return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_NO_NAME_NON_COMP);
        }
        if(!PCB_BuildType_formatName(
            PCB_BuildContext_flags(context).buildType,
            context->target.platform,
            &out,
            context->arena
        )) return PCB_CERR_NOMEM;
    }
    //This bizzare looking code is for saving `PCB_BuildContext_flags(context).parallel`
    //and replacing it with the number of cores if it's 1 to be able to refer to
    //it in other functions without an additional variable.
    //Yes, it's stupid.
    uint8_t parallel = PCB_BuildContext_flags(context).parallel;
#ifdef PCB_BUILD_0_AS_PARALLEL
#define PCB__PARALLELIZE_VAL 0
#else
#define PCB__PARALLELIZE_VAL 1
#endif
    if(PCB_BuildContext_flags(context).parallel == PCB__PARALLELIZE_VAL) {
        //TODO: there are CPUs with more than 255 cores
        size_t cores = PCB_getNumberOfCores();
        if(cores > UINT8_MAX) cores = UINT8_MAX;
        PCB_BuildContext_flags(context).parallel = (uint8_t)cores;
        parallel = PCB__PARALLELIZE_VAL;
    }
#undef PCB__PARALLELIZE_VAL
    PCB_Vec_try_reserve(&context->processes, PCB_BuildContext_flags(context).parallel, result.code);
    switch(result.code) {
      case PCB_VEC_OK: break;
      case PCB_VEC_OOM: return PCB_CERR_NOMEM;
      case PCB_VEC_IOV: return PCB_CERR_NOMEM;
      default: PCB_Unreachable;
    }

    result = PCB_FS_mkdir_if_not_exists(context->buildPath);
    if(!PCB_ISOK(result)) return result;

    if(!PCB_BuildContext_flags(context).lwc) {
        result = PCB__BuildContext_compile(context);
        if(!PCB_ISOK(result)) {
            PCB_log(
                PCB_LOGLEVEL_ERROR,
                "Encountered an error during compilation, aborting build."
            );
            return PCB_STATUS(PCB_STATUS_DOMAIN_PCB_BUILD, PCB_BUILD_RESULT_COMPILATION_ERROR);
        }
        //If there wasn't anything rebuilt, or the target is newer than all object files
        if(!result.code) {
            PCB__BuildContext_logutd(context, out);
            return PCB_OK();
        }
        if(PCB_BuildContext_flags(context).cwl) return PCB_OK();
    }

    if(context->objectFiles.list.length == 0) {
        result.domain = PCB_STATUS_DOMAIN_PCB_BUILD;
        if(PCB_BuildContext_flags(context).buildType == PCB_BUILDTYPE_STATICLIB) {
            PCB_log(PCB_LOGLEVEL_ERROR, "No object files to archive, aborting build.");
            result.code = PCB_BUILD_RESULT_NO_OBJ_TO_ARCHIVE;
        } else {
            PCB_log(PCB_LOGLEVEL_ERROR, "No object files to link, aborting build.");
            result.code = PCB_BUILD_RESULT_NO_OBJ_TO_LINK;
        }
        return result;
    }

    PCB_BuildContext_flags(context).parallel = parallel;
    //Setting up the link command
    PCB_ShellCommand_reset(&context->commandBuffer);

    if(PCB_BuildContext_flags(context).buildType == PCB_BUILDTYPE_STATICLIB) {
        result = PCB__BuildContext_parseArchiverFlags(context, out);
        if(!PCB_ISOK(result)) return result;
        PCB_log(PCB_LOGLEVEL_INFO, "Attempting to archive...");
    } else {
        //1. Compiler path
        PCB_ShellCommand_append_arg(&context->commandBuffer, context->compiler.path);
        //2-6. Here.
        result = PCB__BuildContext_parseLinkerFlags(context, out);
        if(!PCB_ISOK(result)) return result;
        PCB_log(PCB_LOGLEVEL_INFO, "Attempting to link...");
    }
    if(!PCB__BuildContext_logCommand(context)) PCB__return_defer(PCB_CERR_NOMEM);
    result = PCB_ShellCommand_runAndWait(&context->commandBuffer);
    if(!PCB_ISOK(result)) {
        PCB_Status_log(result, "Failed to run " PCB_FS_Fmt, context->commandBuffer.argv.data[0]);
        goto defer;
    }
    if(result.code != 0) {
        result.domain = PCB_STATUS_DOMAIN_PCB_BUILD;
        if(PCB_BuildContext_flags(context).buildType == PCB_BUILDTYPE_STATICLIB) {
            PCB_log(PCB_LOGLEVEL_ERROR, "Encountered an error during archival.");
            result.code = PCB_BUILD_RESULT_ARCHIVAL_ERROR;
        } else {
            PCB_log(PCB_LOGLEVEL_ERROR, "Encountered an error during linking.");
            result.code = PCB_BUILD_RESULT_LINKING_ERROR;
        }
        goto defer;
    }
    if(PCB_BuildContext_flags(context).buildType == PCB_BUILDTYPE_STATICLIB)
        PCB_log(PCB_LOGLEVEL_INFO, "Archived successfully.");
    else
        PCB_log(PCB_LOGLEVEL_INFO, "Linked successfully.");
    PCB_BuildContext_flags(context).rebuiltAnything = true;
    result = PCB_OK();
defer:
    return result;
}

void PCB_rebuild_shit(int argc, char** argv, const char* src) {
    if(argc == 0) {
        PCB_log(PCB_LOGLEVEL_ERROR, "%s/Invalid argc (%d)", __func__, argc);
        return;
    }
    PCB_CHECK_NULL(argv,);
    PCB_CHECK_NULL(src,);
    PCB__logDebug("Rebuilding myself (maybe)...");
    PCB_BuildContext context = PCB_ZEROED;
    PCB_Status status;
    const char *out = argv[0];
    char *oldpath = NULL;
    if(!PCB_ISOK(status = PCB_BuildContext_init(
        &context, PCB_BUILDOPTION_DEFAULT_COMPILER | PCB_BUILDOPTION_DEFAULT_WARNINGS
    ))) {
        PCB_Status_log(status, "Failed to initialize a build context for rebuilding itself");
        return;
    }
    PCB_BuildContext_flags(&context).noutd = true;
#if defined(__MINGW32__)
    if(PCB_Windows_running_under_WINE()) {
        PCB_log(
            PCB_LOGLEVEL_ERROR,
            "Cannot rebuild myself: running under WINE while compiled with MinGW"
        );
        goto defer;
    }
#endif

    PCB_CStrings_append(&context.sources, src);

#if defined(PCB_DEBUG_SELF) || defined(PCB_DEBUG)
    {
        PCB_CStringPair macro;
        int res;
#if defined(PCB_DEBUG_SELF) && PCB_DEBUG_SELF+0 != 0 //checking for 0 if one wants to override the CLI argument
        macro.key "PCB_DEBUG_SELF";
        macro.value = NULL;
        PCB_Vec_try_append(&context.preprocessorFlags.defines, macro, res);
        if(res != PCB_VEC_OK) goto defer;
#endif //subsequent rebuilds will retain the request for debugging the library

#ifdef PCB_DEBUG
        macro.key = "PCB_DEBUG";
#if PCB_DEBUG+0 > 1
        macro.value = PCB_STRINGIFY(PCB_DEBUG);
#else
        macro.value = NULL;
#endif //PCB_DEBUG > 1?
        PCB_Vec_try_append(&context.preprocessorFlags.defines, macro, res);
        if(res != PCB_VEC_OK) goto defer;
#endif //subsequent rebuilds will retain the request for debug logging
    }
#endif

    PCB_CStrings_append_many(&context.includes, ".", "include/");

#ifdef PCB_LIB_PATH
    PCB_CStrings_append(&context.includes, PCB_LIB_PATH "");
#endif //PCB_LIB_PATH

#if PCB_PLATFORM_WINDOWS
    if(context.compiler.kind == PCB_COMPILER_RT_MSVC) {
        if(!PCB_ISOK(PCB__setup_baked_msvc_environment(&context, true))) {
            PCB_log(PCB_LOGLEVEL_FATAL, "Failed to rebuild itself: out of memory");
            goto defer;
        }
    }
#endif //may force a rebuild

    if(!PCB_BuildType_formatName(
        PCB_BuildContext_flags(&context).buildType,
        context.target.platform,
        &out, context.arena
    )) goto defer;
    oldpath = PCB_Arena_asprintf(context.arena, "%s.old", out);
    if(oldpath == NULL) goto defer;
    status = PCB__BuildContext_needsRebuild_single_char(&context, src, out, NULL);
    if(!PCB_ISOK(status)) goto defer_path;
    if(!status.code) {
        PCB__logTrace("No need to rebuild myself.");
        goto defer_path;
    }
    //to not check for a need to rebuild again
    PCB_BuildContext_flags(&context).alwaysBuild = true;
#if PCB_PLATFORM_WINDOWS
    if(!MoveFileExA(out, oldpath, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)) {
        status = PCB_STATUS_NATIVE_SYSTEM_API();
        PCB_Status_log(status, "Failed to move %s to %s", out, oldpath);
        goto defer_path;
    }
#endif
    context.outputPath = out;
    status = PCB_build_fromContext(&context);
    if(!PCB_ISOK(status)) {
#if PCB_PLATFORM_WINDOWS
        if(!MoveFileA(oldpath, out)) {
            status = PCB_STATUS_NATIVE_SYSTEM_API();
            PCB_Status_log(status, "Failed to move %s back to %s", oldpath, out);
        }
#endif
        PCB_log(PCB_LOGLEVEL_FATAL, "Failed to rebuild itself.");
        exit(2);
    }
    PCB__logDebug("Rebuilt myself successfully.");
    {
        PCB_ShellCommand cmd = PCB_ZEROED;
        PCB_ShellCommand_append_arg(&cmd, out);
        PCB_ShellCommand_append_n_args(&cmd, (const char* const*)(argv + 1), (size_t)(argc - 1));
        status = PCB_ShellCommand_runAndWait(&cmd);
        PCB_BuildContext_destroy(&context);
        if(!PCB_ISOK(status)) {
            PCB_Status_log(status, "Failed to run " PCB_FS_Fmt, cmd.argv.data[0]);
            PCB_ShellCommand_destroy(&cmd);
            goto defer_path;
        }
        exit(status.code != 0);
    }
defer_path:
    PCB_temp_free(oldpath);
defer:
    PCB_BuildContext_destroy(&context);
}
#endif //PCB_IMPLEMENTATION_BUILD

#ifdef __cplusplus
}
#endif //C++

//Remove all locally defined, potentially conflicting macros

#ifdef PCB_BOOL_LOCALLY_DEFINED
#undef bool
#undef true
#undef false
#endif //PCB_BOOL_LOCALLY_DEFINED

#ifdef PCB_LOCAL_STRIP_INLINE
#undef PCB_LOCAL_STRIP_INLINE
#undef inline
#endif //PCB_LOCAL_STRIP_INLINE

//Appendix 1: Extended documentation of certain functions



//Appendix 2: Changelog
/**
 * Version 0.2.0:
 * - Removed PCB_* global variables and PCB_build function,
 * - Renamed PCB_build_* to PCB__build_*, PCB__ will mark functions not intended
 *   for public use
 * Version 0.1.13:
 * - Added PCBAPI macro for future use in dynamic linking of PCB, PCBCALL macro
 *   for declaring the calling convention, PCB_BUILD_DYN for setting appropiate
 *   things for symbol export,
 * - Added PCB_Printf_Format macro for printf-like functions (only works with GCC/Clang),
 * - Added PCB_Cleanup macro for use in C as an explicit C++ destructor; only
 *   available if PCB_WANT_CLEANUP is declared since it's not supported everywhere and
 *   its use fundamentally changes the code,
 * - Renamed PCB_CStringVec to PCB_CStrings,
 * - Removed PCB_ShellCommand_run_and_wait_old function,
 * - Added PCB_FileType enum & PCB_FS_GetType function,
 * - Added PCB_FS_GetModificationTime function,
 * - Added PCB_FS_Exists function,
 * Version 0.1.12:
 * - Removed PCB_roundUpToPowerOf2_32/64 macros, added PCB_TODO, PCB_ARRAY_LEN,
 *   PCB_SHIFT macros
 * Version 0.1.11:
 * - Added explicit notice that C89 is not supported.
 * Version 0.1.10:
 * - Added platform-agnostic way of error handling.
 * Version 0.1.9:
 * - Added `PCB_logDebug` and `PCB_logTrace` for debugging the library.
 * Version 0.1.8:
 * - Added `PCB_LOGLEVEL_*_NL` so that "\n" may be omitted in `PCB_log`,
 *   non-error log levels are directed to stdout instead of stderr.
 * Version 0.1.7:
 * - Fixed detection of MinGW, Clang, MSVC and C23 in `PCB_NoReturn`,
 *   added `PCB_NoReturn` for Clang.
 * Version 0.1.6:
 * - Added fallbacks for `bool`, `true`, `false`, `strcmp`, `strncmp` and `strlen`.
 * Version 0.1.5:
 * - Made `PCB_Vec_reserve` realloc-safe, i.e. it won't crash on insufficient memory.
 *   This is a double-edged sword, however; consider overriding it with feature macros.
 * Version 0.1.4:
 * - Changed `PCB_VERSION` to accomodate 1000 minor & patch versions instead of 10.
 * Version 0.1.3:
 * - Changed course on how to approach builds:
 *   Instead of a set of global variables and macros around them to add compiler flags,
 *   PCB will build from a "build context", which allows for multiple build types
 *   and more configurability.
 * Version 0.1.2:
 * - Fixed PCB_VERSION_* defines to set them to the actual version
 * - Fixed a missing #endif at "#ifndef PCB_PLATFORM_POSIX"
 * - Fixed the lack of NULL-termination in PCB_ShellCommand_runBg/POSIX
 * - Removed old PCB_Vec_append
 * - Added comments for some #endif's, added whitespace in some places for readability
 * Version 0.1.1:
 * - Added PCB_HAS_STRING_H macro for libc's string.h header detection
 * - Added PCB_memcpy, PCB_memmove, PCB_memset, PCB_memcmp macros
 *   which map to libc if available, otherwise they map to
 *   equivalent functions with the same name implemented within
 *   PCB itself; memcpy, memmove, memset, memcmp are therefore
 *   substituted with PCB_ versions
 * Version 0.1.0:
 * - Moved platform identification to section 1.1
 * - Added support for some Apple platforms
 * - Added identification of POSIX-compliant platforms
 * - Moved compiler identification to section 1.2
 * - Moved compiler-specific macros to section 1.3
 * - Changed "#error" statement start with "PCB Error"
 * - Added strings.h header for case-insensitive C-strings
 * - Changed Linux-specific implementations to POSIX-specific
 * - Added PCB_String_setSuffix_char function
 * - Added a missing #endif at "#ifdef PCB_BUILD_CAPABILITY"
 * - Reinforced PCB_build_directory for errors, now returns a status code
 * Version 0.0.1: Initial version
 */

#endif //PCB_H

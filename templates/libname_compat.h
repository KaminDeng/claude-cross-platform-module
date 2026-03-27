/** @file   libname_compat.h
 *  @brief  Compiler-portability macros for libname.
 *
 *  Self-contained — no external dependencies.
 *  Targets: GCC + Clang, Linux / macOS / ARM, 32-bit and 64-bit.
 *
 *  Usage: replace LIBNAME_ with your library prefix (DPLOG_, DPSH_, OSAL_, ...).
 */

#ifndef LIBNAME_COMPAT_H_
#define LIBNAME_COMPAT_H_

/* ── __has_attribute / __has_feature fallbacks ────────────────────────── */
#ifndef __has_attribute
#  define __has_attribute(x) 0
#endif
#ifndef __has_feature
#  define __has_feature(x) 0
#endif

/* ── 1. Unused variable / parameter suppression ──────────────────────── */
#if __has_attribute(unused) || defined(__GNUC__)
#  define LIBNAME_UNUSED __attribute__((unused))
#else
#  define LIBNAME_UNUSED
#endif

/* ── 2. Force symbol retention (required for linker-section entries) ──── */
#if __has_attribute(used) || defined(__GNUC__)
#  define LIBNAME_USED __attribute__((used))
#else
#  define LIBNAME_USED
#endif

/* ── 3. Printf-format validation ─────────────────────────────────────── */
#if __has_attribute(format) || defined(__GNUC__)
#  define LIBNAME_PRINTF_LIKE(fmt_idx, args_idx) \
     __attribute__((format(printf, fmt_idx, args_idx)))
#else
#  define LIBNAME_PRINTF_LIKE(fmt_idx, args_idx)
#endif

/* ── 4. Weak symbol (overridable default implementation) ─────────────── */
#if __has_attribute(weak) || defined(__GNUC__)
#  define LIBNAME_WEAK __attribute__((weak))
#else
#  define LIBNAME_WEAK
#endif

/* ── 5. ASan suppression (required for linker-section stride iteration) ─ */
#if (defined(__has_feature) && __has_feature(address_sanitizer)) || \
     defined(__SANITIZE_ADDRESS__)
#  define LIBNAME_NO_SANITIZE_ADDRESS \
     __attribute__((no_sanitize("address")))
#else
#  define LIBNAME_NO_SANITIZE_ADDRESS
#endif

/* ── 6. Compile-time assertion (C / C++ unified) ─────────────────────── */
#ifdef __cplusplus
#  define LIBNAME_STATIC_ASSERT(cond, msg) static_assert(cond, msg)
#else
#  define LIBNAME_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#endif

/* ── 7. restrict keyword (C / C++ unified) ───────────────────────────── */
#ifdef __cplusplus
#  define LIBNAME_RESTRICT __restrict
#else
#  define LIBNAME_RESTRICT restrict
#endif

/* ── 8. noreturn (C / C++ unified) ──────────────────────────────────── */
#ifdef __cplusplus
#  define LIBNAME_NORETURN [[noreturn]]
#else
#  define LIBNAME_NORETURN _Noreturn
#endif

/* ── 9. Diagnostic suppression (clang first — clang also defines __GNUC__)*/
#ifdef __clang__
#  define LIBNAME_DIAG_PUSH      _Pragma("clang diagnostic push")
#  define LIBNAME_DIAG_POP       _Pragma("clang diagnostic pop")
#  define LIBNAME_DIAG_IGNORE(w) _Pragma(LIBNAME__STRINGIFY(clang diagnostic ignored w))
#elif defined(__GNUC__)
#  define LIBNAME_DIAG_PUSH      _Pragma("GCC diagnostic push")
#  define LIBNAME_DIAG_POP       _Pragma("GCC diagnostic pop")
#  define LIBNAME_DIAG_IGNORE(w) _Pragma(LIBNAME__STRINGIFY(GCC diagnostic ignored w))
#else
#  define LIBNAME_DIAG_PUSH
#  define LIBNAME_DIAG_POP
#  define LIBNAME_DIAG_IGNORE(w)
#endif
/** @cond INTERNAL */
#define LIBNAME__STRINGIFY(x) #x
/** @endcond */

/* ── 10. Linker section attribute (macOS vs Linux) ───────────────────── */
/* macOS: __DATA,__sectionname   Linux: .sectionname                       */
#ifdef __APPLE__
#  define LIBNAME_SECTION(name) __attribute__((section("__DATA," name)))
#else
#  define LIBNAME_SECTION(name) __attribute__((section(name)))
#endif

/* ── 11. Inline (always safe, avoids C99 extern inline pitfall) ──────── */
#define LIBNAME_INLINE static inline

/* ── 12. Force inline ────────────────────────────────────────────────── */
#if __has_attribute(always_inline) || defined(__GNUC__)
#  define LIBNAME_FORCE_INLINE static inline __attribute__((always_inline))
#else
#  define LIBNAME_FORCE_INLINE static inline
#endif

/* ── 13. FILE basename (compile-time, no runtime cost on GCC/Clang) ──── */
#define LIBNAME_FILENAME \
    (__builtin_strrchr(__FILE__, '/') \
     ? __builtin_strrchr(__FILE__, '/') + 1 \
     : __FILE__)

#endif /* LIBNAME_COMPAT_H_ */

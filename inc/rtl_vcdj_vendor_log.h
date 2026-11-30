/*
 * Copyright (c) 2026, Realtek Semiconductor Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef RTL_VCDJ_VENDOR_LOG_H
#define RTL_VCDJ_VENDOR_LOG_H

/*
 * Sole owner of the dec_log.h trace macros, on purpose: the vendor keeps its
 * call sites and its level/category scheme, only the back end changes here.
 * Redefining all of them also means a prune rule that drops a call site cannot
 * remove a macro that another surviving call site still needs.
 *
 * It must be processed right after dec_log.h: rtl_vcdj_vendor.h includes
 * dec_log.h and then this file, and the generated vcdj_ctrlsw.h carries
 * dec_log.h's text and then #includes this file. Before dec_log.h the #undefs
 * below would hit nothing and dec_log.h would restore its own macros.
 */

/*
 * Level and category arguments of the macros below, written as plain integers
 * so the mapping survives a prune or a vendor header change. The category is a
 * bit index into VCDJ_VENDOR_TRACE_MASK.
 */
#define VCDJ_VTRACE_ERR         1   /* dec_log.h VCDEC_LOG_ERROR */
#define VCDJ_VTRACE_WARN        2   /* dec_log.h VCDEC_LOG_WARNING */
#define VCDJ_VTRACE_INFO        3   /* dec_log.h VCDEC_LOG_INFO */
#define VCDJ_VTRACE_DEBUG       4   /* dec_log.h VCDEC_LOG_DEBUG */

#define VCDJ_VTRACE_CONFIG      0   /* dec_log.h VCDEC_LOG_TRACE_CONFIG */
#define VCDJ_VTRACE_API         1   /* dec_log.h VCDEC_LOG_TRACE_API */
#define VCDJ_VTRACE_STREAM      2   /* dec_log.h VCDEC_LOG_TRACE_STREAM */
#define VCDJ_VTRACE_DWL         3   /* dec_log.h VCDEC_LOG_TRACE_DWL */
#define VCDJ_VTRACE_MEM         4   /* dec_log.h VCDEC_LOG_TRACE_MEM */
#define VCDJ_VTRACE_DPB         5   /* dec_log.h VCDEC_LOG_TRACE_DPB */
#define VCDJ_VTRACE_REGS        6   /* dec_log.h VCDEC_LOG_TRACE_REGS */
#define VCDJ_VTRACE_VCMD        7   /* dec_log.h VCDEC_LOG_TRACE_VCMD */
#define VCDJ_VTRACE_IRQ         8   /* dec_log.h VCDEC_LOG_TRACE_IRQ */
#define VCDJ_VTRACE_PERF        9   /* dec_log.h VCDEC_LOG_TRACE_PERF */

#ifdef VCDJ_ENABLE_VENDOR_TRACE

/*
 * Diagnostic filters, both overridable from the command line with
 * -DVCDJ_VENDOR_TRACE_LEVEL=n and -DVCDJ_VENDOR_TRACE_MASK=0x... . Defaults:
 * ERROR and WARNING messages in every category. The port sink truncates lines
 * longer than VCDJ_CONSOLE_LINE_MAX, dropping the trailing newline.
 */
#ifndef VCDJ_VENDOR_TRACE_LEVEL
#define VCDJ_VENDOR_TRACE_LEVEL VCDJ_VTRACE_WARN
#endif
#ifndef VCDJ_VENDOR_TRACE_MASK
#define VCDJ_VENDOR_TRACE_MASK  0x3FFu
#endif

/*
 * Gate: print when level <= filter and the category bit is set in the mask.
 * Every operand is an integer constant, so the compiler drops disabled messages.
 * Kept an expression so it can replace VCDJ_VENDOR_TRACE() anywhere that one fits.
 */
#define VCDJ_VENDOR_TRACE_ON(level, category) \
    ((level) <= (VCDJ_VENDOR_TRACE_LEVEL) && \
     (((VCDJ_VENDOR_TRACE_MASK) >> (category)) & 1u))

#define VCDJ_VTRACE(level, category, ...) \
    (VCDJ_VENDOR_TRACE_ON(level, category) ? \
     VCDJ_VENDOR_TRACE(__VA_ARGS__) : (void)0)

#else

/* Default build: compile out, exactly like the vendor stub side. */
#define VCDJ_VTRACE(level, category, ...)

#endif

/*
 * The five macros whose vendor stub sent the message to fprintf(stderr, ...)
 * keep that format check in the default build through VCDJ_VENDOR_TRACE(); the
 * rest expand to nothing, matching the vendor stub side.
 */
#ifdef VCDJ_ENABLE_VENDOR_TRACE
#define VCDJ_VTRACE_FMT(level, category, ...) \
    VCDJ_VTRACE(level, category, __VA_ARGS__)
#else
#define VCDJ_VTRACE_FMT(level, category, ...) VCDJ_VENDOR_TRACE(__VA_ARGS__)
#endif

/*============================================================================*
 *                          dec_log.h trace macros
 *============================================================================*/

/*
 * Undef first so dec_log.h's stub side never survives this file, and redefine
 * all of them so no prune rule or vendor stub deletion can leave a survivor
 * without a macro.
 */
#undef  APITRACEERR
#undef  APITRACEWARN
#undef  APITRACEDEBUG
#undef  APITRACEDEBUG_NP
#undef  APITRACE
#undef  STREAMTRACE_W
#undef  STREAMTRACE_I
#undef  STREAMTRACE_D
#undef  STREAMTRACE_D_NP
#undef  STREAMTRACE_E
#undef  CONFIGTRACE_I
#undef  CONFIGTRACE_E
#undef  CONFIGTRACE_W
#undef  DPB_TRACE_E
#undef  DPB_TRACE
#undef  DPB_TRACE_NP
#undef  HLS_CHECK
#undef  DTRACE_E
#undef  DTRACE_I
#undef  DTRACE_D
#undef  REGTRACE_I
#undef  MEMTRACE_I
#undef  IRQTRACE_I
#undef  VCMDTRACE_I
#undef  PERFTRACE_I
#undef  LOG_MEM_SECURE

/* The five the vendor stub side sends to fprintf(stderr, ...); see VCDJ_VTRACE_FMT. */
#define APITRACEERR(...)            VCDJ_VTRACE_FMT(VCDJ_VTRACE_ERR, VCDJ_VTRACE_API, __VA_ARGS__)
#define APITRACEWARN(...)           VCDJ_VTRACE_FMT(VCDJ_VTRACE_WARN, VCDJ_VTRACE_API, __VA_ARGS__)
#define CONFIGTRACE_W(...)          VCDJ_VTRACE_FMT(VCDJ_VTRACE_WARN, VCDJ_VTRACE_CONFIG, __VA_ARGS__)
#define DPB_TRACE_E(...)            VCDJ_VTRACE_FMT(VCDJ_VTRACE_ERR, VCDJ_VTRACE_DPB, __VA_ARGS__)
#define DTRACE_E(...)               VCDJ_VTRACE_FMT(VCDJ_VTRACE_ERR, VCDJ_VTRACE_DWL, __VA_ARGS__)

#define APITRACEDEBUG(...)          VCDJ_VTRACE(VCDJ_VTRACE_DEBUG, VCDJ_VTRACE_API, __VA_ARGS__)
#define APITRACEDEBUG_NP(...)       VCDJ_VTRACE(VCDJ_VTRACE_DEBUG, VCDJ_VTRACE_API, __VA_ARGS__)
#define APITRACE(...)               VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_API, __VA_ARGS__)
#define STREAMTRACE_E(...)          VCDJ_VTRACE(VCDJ_VTRACE_ERR, VCDJ_VTRACE_STREAM, __VA_ARGS__)
#define STREAMTRACE_W(...)          VCDJ_VTRACE(VCDJ_VTRACE_WARN, VCDJ_VTRACE_STREAM, __VA_ARGS__)
#define STREAMTRACE_I(...)          VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_STREAM, __VA_ARGS__)
#define STREAMTRACE_D(...)          VCDJ_VTRACE(VCDJ_VTRACE_DEBUG, VCDJ_VTRACE_STREAM, __VA_ARGS__)
#define STREAMTRACE_D_NP(...)       VCDJ_VTRACE(VCDJ_VTRACE_DEBUG, VCDJ_VTRACE_STREAM, __VA_ARGS__)
#define CONFIGTRACE_I(...)          VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_CONFIG, __VA_ARGS__)
#define CONFIGTRACE_E(...)          VCDJ_VTRACE(VCDJ_VTRACE_ERR, VCDJ_VTRACE_CONFIG, __VA_ARGS__)
#define DPB_TRACE(...)              VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_DPB, __VA_ARGS__)
#define DPB_TRACE_NP(...)           VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_DPB, __VA_ARGS__)
#define HLS_CHECK(...)              VCDJ_VTRACE(VCDJ_VTRACE_ERR, VCDJ_VTRACE_API, __VA_ARGS__)
#define DTRACE_I(...)               VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_DWL, __VA_ARGS__)
#define DTRACE_D(...)               VCDJ_VTRACE(VCDJ_VTRACE_DEBUG, VCDJ_VTRACE_DWL, __VA_ARGS__)
#define REGTRACE_I(...)             VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_REGS, __VA_ARGS__)
#define MEMTRACE_I(...)             VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_MEM, __VA_ARGS__)
#define IRQTRACE_I(...)             VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_IRQ, __VA_ARGS__)
#define VCMDTRACE_I(...)            VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_VCMD, __VA_ARGS__)
#define PERFTRACE_I(...)            VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_PERF, __VA_ARGS__)

/* Same condition and CORE / META choice as dec_log.h; MEM category. */
#ifdef VCDJ_ENABLE_VENDOR_TRACE
#define LOG_MEM_SECURE(flag, name, attr) \
    ((flag) ? VCDJ_VTRACE(VCDJ_VTRACE_INFO, VCDJ_VTRACE_MEM, \
                          "Secure buffer usage: %s, attribute: %s\n", \
                          (name), ((attr) & (flag)) ? "CORE" : "META") : (void)0)
#else
#define LOG_MEM_SECURE(flag, name, attr)
#endif

#endif /* RTL_VCDJ_VENDOR_LOG_H */

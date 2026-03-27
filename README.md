# Cross-Platform C/C++ Module Design Skill

**Language:** [中文](#中文-跨平台-cc-模块设计-skill) | [English](#english---cross-platform-cc-module-design-skill)

---

## English - Cross-Platform C/C++ Module Design Skill

### Overview

A comprehensive skill for designing and implementing C/C++ library modules that work across multiple platforms:
- **Compilers:** GCC + Clang
- **Architectures:** x86, ARM, ARM64
- **Operating Systems:** Linux, macOS
- **Environments:** Hosted (POSIX) and Bare-metal (FreeRTOS/CMSIS-OS2)
- **Word Sizes:** 32-bit and 64-bit

### What's Included

- **SKILL.md** — Main reference with rules, templates, and checklists
- **templates/libname_compat.h** — Compiler portability macros (13 macros)
- **templates/libname_port.h** — Port layer interface template (with #error sentinels)
- **templates/libname_port_impl.c** — Port implementation skeleton
- **templates/CMakeLists_lib.txt** — Library CMakeLists template
- **templates/CMakeLists_port.txt** — Port CMakeLists template

### Key Principles

1. **Each library has `libname_compat.h`** — Self-contained compiler compatibility macros using `__has_attribute` + `__GNUC__` checks
2. **Fixed-width types everywhere** — `uint32_t`, `size_t`, `uintptr_t`, not `int`, `long`, `unsigned int`
3. **Port layer isolation** — All RTOS, POSIX, hardware APIs stay in `port/` subdirectory
4. **CMake stratification** — Root handles global flags; products choose targets; ports handle platform specifics
5. **Template-driven** — New modules copy from templates; existing libs migrate using the checklist

### Quick Start

For a **new library**:
```bash
# Copy directory structure from templates
mkdir -p mynewlib/{include,src,port/{template,posix,cmsis_os2},test}

# Copy templates
cp templates/libname_compat.h mynewlib/include/mynewlib_compat.h
cp templates/libname_port.h mynewlib/include/mynewlib_port.h
cp templates/libname_port_impl.c mynewlib/port/template/mynewlib_port_impl.c
cp templates/CMakeLists_lib.txt mynewlib/CMakeLists.txt
cp templates/CMakeLists_port.txt mynewlib/port/posix/CMakeLists.txt

# Edit templates, replacing LIBNAME_ with MYNEWLIB_
sed -i 's/LIBNAME_/MYNEWLIB_/g' mynewlib/include/mynewlib_compat.h
sed -i 's/libname/mynewlib/g' mynewlib/include/mynewlib_port.h
# ... etc
```

For **existing libraries**, follow the **改造检查清单 (Migration Checklist)** in SKILL.md.

### The Problem This Solves

Multi-platform C/C++ libraries face challenges across platforms:
- **Compiler differences:** `__attribute__` vs pragma vs compiler-specific extensions
- **Type sizes:** `int`, `long`, `unsigned int` have different widths on 32-bit vs 64-bit, ARM vs x86
- **linker sections:** macOS uses `__DATA,__section` while Linux uses `.section`
- **Pointer arithmetic:** Must use `uintptr_t`, not `uint32_t` or `long`
- **Platform APIs:** RTOS, POSIX, and hardware must not leak into core library logic
- **CMake fragmentation:** Flags scattered across root/product/port CMakeLists with unclear ownership

This skill consolidates best practices:
- **Compat header pattern** (proven in dpsdk: osal, dplog, dpsh, tlsf, benchmark)
- **Port layer architecture** (proven in dpsdk's posix_native, cmsis_os_freertos_sim, cmsis_os_rtthread_sim, dp_stm32f427_dev)
- **Type rules** (ILP32, LP64, size_t, uintptr_t)
- **CMake ownership model** (root/product/port/bsp hierarchy)

### Reference

- **SKILL.md** — Complete reference (compat macros, fixed-width types, CMake split, common pitfalls)
- **templates/** — Ready-to-adapt templates with inline documentation

---

## 中文 - 跨平台 C/C++ 模块设计 Skill

### 概述

一个完整的 skill，用于设计和实现跨多个平台的 C/C++ 库模块：
- **编译器:** GCC + Clang
- **架构:** x86、ARM、ARM64
- **操作系统:** Linux、macOS
- **运行环境:** Hosted（POSIX）和 Bare-metal（FreeRTOS/CMSIS-OS2）
- **字长:** 32位 和 64位

### 内容清单

- **SKILL.md** — 主文档，包含规范、模板、检查清单
- **templates/libname_compat.h** — 编译器兼容宏（13个宏）
- **templates/libname_port.h** — Port 层接口模板（含 #error 哨兵）
- **templates/libname_port_impl.c** — Port 实现空模板
- **templates/CMakeLists_lib.txt** — 库 CMakeLists 模板
- **templates/CMakeLists_port.txt** — Port CMakeLists 模板

### 核心原则

1. **每个库必有 `libname_compat.h`** — 自包含的编译器兼容宏，用 `__has_attribute` + `__GNUC__` 检测
2. **处处使用固定宽度类型** — `uint32_t`、`size_t`、`uintptr_t`，不用 `int`、`long`、`unsigned int`
3. **Port 层隔离** — 所有 RTOS、POSIX、硬件 API 都放在 `port/` 子目录
4. **CMake 分层** — Root 管全局 flags；product 选择目标；port 处理平台特异性
5. **模板驱动** — 新模块从模板复制；现有库按检查清单迁移

### 快速开始

**新建库**：
```bash
# 从模板复制目录结构
mkdir -p mynewlib/{include,src,port/{template,posix,cmsis_os2},test}

# 复制模板
cp templates/libname_compat.h mynewlib/include/mynewlib_compat.h
cp templates/libname_port.h mynewlib/include/mynewlib_port.h
cp templates/libname_port_impl.c mynewlib/port/template/mynewlib_port_impl.c
cp templates/CMakeLists_lib.txt mynewlib/CMakeLists.txt
cp templates/CMakeLists_port.txt mynewlib/port/posix/CMakeLists.txt

# 编辑模板，替换 LIBNAME_ 为 MYNEWLIB_
sed -i 's/LIBNAME_/MYNEWLIB_/g' mynewlib/include/mynewlib_compat.h
sed -i 's/libname/mynewlib/g' mynewlib/include/mynewlib_port.h
# ... 等等
```

**迁移现有库**，按 SKILL.md 中的 **改造检查清单** 逐项核对。

### 解决的问题

多平台 C/C++ 库在跨平台时面临的挑战：

- **编译器差异:** `__attribute__` vs pragma vs 编译器特定扩展
- **类型宽度:** `int`、`long`、`unsigned int` 在 32位 vs 64位、ARM vs x86 上宽度不同
- **Linker section:** macOS 用 `__DATA,__section`，Linux 用 `.section`
- **指针算术:** 必须用 `uintptr_t`，不能用 `uint32_t` 或 `long`
- **平台 API:** RTOS、POSIX、硬件不能泄漏到库核心
- **CMake 碎片化:** Flags 分散在 root/product/port CMakeLists，所有权不清

本 skill 汇总最佳实践：
- **Compat header 模式**（dpsdk 已验证：osal、dplog、dpsh、tlsf、benchmark）
- **Port 层架构**（dpsdk 已验证：posix_native、cmsis_os_freertos_sim、cmsis_os_rtthread_sim、dp_stm32f427_dev）
- **类型规则**（ILP32、LP64、size_t、uintptr_t）
- **CMake 所有权模型**（root/product/port/bsp 层级）

### 参考文档

- **SKILL.md** — 完整参考（兼容宏、固定宽度类型、CMake 分层、常见陷阱）
- **templates/** — 可直接改编的模板（含内联注释）

---

## Using This Skill

In Claude Code, invoke with:
```
/cross-platform-module
```

This loads SKILL.md, which guides you through:
1. Creating new multi-platform modules
2. Migrating existing libraries using the checklist
3. Understanding port layer architecture
4. Avoiding platform-specific pitfalls

---

## 使用本 Skill

在 Claude Code 中，用以下命令调用：
```
/cross-platform-module
```

这会加载 SKILL.md，引导你：
1. 创建新的多平台模块
2. 用检查清单迁移现有库
3. 理解 port 层架构
4. 避免平台特异性陷阱

---

## License

This skill is provided as reference documentation for the dpsdk project.
For dpsdk-specific details, see [dpsdk CLAUDE.md](https://github.com/KaminDeng/dpsdk/blob/master/CLAUDE.md).

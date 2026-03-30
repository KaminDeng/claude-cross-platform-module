---
name: cross-platform-module
description: Use when creating a new C/C++ library module or migrating an existing one to support multiple platforms (GCC+Clang, Linux/macOS/ARM, 32/64-bit, hosted/bare-metal). Covers compat macros, fixed-width types, port layer architecture, and CMake split rules.
---

# 跨平台模块设计规范（GCC+Clang / Linux+macOS / ARM+x86 / 32+64位）

## 适用范围

- GCC + Clang（不含 MSVC/IAR/Keil）
- Linux / macOS / ARM（不含 Windows）
- 32位（ARM Cortex-M, ARM32）和 64位（x86-64, ARM64）
- Hosted（POSIX）和 Bare-metal（FreeRTOS/CMSIS-OS2）双目标

---

## 新建模块目录结构（必须遵守）

```
libname/
  include/
    libname.h              # 公开 API（零平台依赖）
    libname_compat.h       # 编译器兼容宏（自包含，无外部依赖）
    libname_port.h         # Port 接口声明（纯接口，无实现代码）
  src/
    libname.c              # 核心实现（零平台 API 调用）
  port/
    template/              # 参考模板（含 #error，不参与编译）
      libname_port_impl.c
    posix/                 # POSIX 实现
      libname_port_impl.c
    cmsis_os2/             # CMSIS-OS2 实现
      libname_port_impl.c
    bare_metal/            # 裸机实现
      libname_port_impl.c
  test/
    libname_test.cpp
  CMakeLists.txt
  CLAUDE.md
```

---

## 必须文件 1：libname_compat.h

完整模板见 `templates/libname_compat.h`。

**命名规则**：将 `LIBNAME_` 替换为库前缀（`DPLOG_`、`DPSH_`、`OSAL_`、`TLSF_`、`BENCH_`）。

| 宏 | 用途 |
|----|------|
| `LIBNAME_UNUSED` | 抑制 unused 变量/参数警告 |
| `LIBNAME_USED` | 强制保留符号（linker section 注册必须）|
| `LIBNAME_PRINTF_LIKE(fmt, args)` | printf 格式校验 |
| `LIBNAME_WEAK` | 弱符号（可覆盖的默认实现）|
| `LIBNAME_NO_SANITIZE_ADDRESS` | ASan 抑制（linker section 迭代必须）|
| `LIBNAME_STATIC_ASSERT(cond, msg)` | 编译期断言（C/C++ 统一）|
| `LIBNAME_RESTRICT` | restrict 关键字（C/C++ 统一）|
| `LIBNAME_NORETURN` | 不返回函数标注 |
| `LIBNAME_DIAG_PUSH/POP/IGNORE(w)` | 诊断压制（clang/gcc 自动区分）|
| `LIBNAME_SECTION(name)` | Linker section（macOS/Linux 自动区分）|

---

## 必须文件 2：libname_port.h

完整模板见 `templates/libname_port.h`。

**规范**：
1. `libname_port.h` 是**纯接口声明**，无实现代码
2. 所有接口函数必须有清晰的 doxygen 文档；`#error` 哨兵仅放在 `port/template/libname_port_impl.c` 中
3. Port 实现文件提供 `libname_port_impl` CMake STATIC target
4. 核心库 `target_link_libraries(libname PRIVATE libname_port_impl)`

**Port 层必须隔离的依赖（禁止出现在核心层）**：

| 依赖类型 | 示例（禁止出现在 src/）| 必须进 port/ |
|---------|----------------------|-------------|
| RTOS API | `xTaskCreate`, `osThreadNew`, `rt_thread_create` | ✓ |
| POSIX API | `pthread_create`, `clock_gettime`, `write(fd,...)` | ✓ |
| 硬件寄存器 | `USART6->DR`, `HAL_UART_Transmit` | ✓（BSP port）|
| 内存分配器 | `malloc`, `pvPortMalloc`, `tlsf_malloc` | ✓ |
| 时间获取 | `gettimeofday`, `xTaskGetTickCount`, `HAL_GetTick` | ✓ |
| 日志输出 | `printf`, `SEGGER_RTT_printf` | ✓ |
| 断言/panic | `assert`, `__BKPT(0)`, `Error_Handler` | ✓ |

---

## 固定宽度类型策略（速查）

| 用途 | 正确类型 | 禁止 | 原因 |
|------|---------|------|------|
| 内存大小、数组长度、偏移 | `size_t` | `uint32_t`, `int` | 32位=4B，64位=8B；uint32_t 在64位下溢出 |
| 指针转整数 | `uintptr_t` | `uint32_t`, `long` | 同上 |
| 指针差值 | `ptrdiff_t` | `int`, `int32_t` | 同上 |
| 协议/结构体固定字段 | `uint32_t`, `int32_t` | `unsigned int`, `int` | int 仅保证≥16位 |
| 时间戳（ms，<49天） | `uint32_t` | `unsigned long` | long 在 LP64 是64位 |
| 时间戳（us/ns，大范围）| `uint64_t` | `unsigned long` | 同上 |
| 内部循环计数器 | `int` 或 `size_t` | — | 内部用可接受 |
| 标志位/bit mask | `uint32_t`/`uint8_t` | `unsigned int` | 宽度明确 |
| 布尔值 | `bool`（含`<stdbool.h>`）| `int`, `uint8_t` | 语义明确 |
| 字符串文本 | `char *` | — | 文本只用 char |
| 二进制字节流 | `uint8_t *` | `char *` | char 符号性平台相关 |

**printf 必须用 inttypes.h 格式宏**：
```c
#include <inttypes.h>
printf("val=%" PRIu32 " size=%zu ptr=%p\n", val, len, (void*)ptr);
/* 禁止：%u %d 用于 uint32_t/int32_t，指针不转 void* */
```

---

## CMake 分层规则

| 配置项 | 归属层 |
|--------|--------|
| C99/C++17 标准，`-Wall -Wextra -Werror`，ASAN/TSAN | **root** |
| `KERNEL_PORT`，`BENCHMARK_HAL_PLATFORM`，`DPSDK_BARE_METAL` | **product cmake** |
| `-D_WINDOWS_`，`CPP_FREERTOS_CONDITION_VARIABLES`，`_POSIX_C_SOURCE` | **port CMakeLists** |
| `-lpthread`，`-lrt`（Linux only） | **port CMakeLists** |
| `-mcpu=cortex-m4 -mthumb -mfpu=...` | **BSP CMakeLists** |
| `set_source_files_properties(-std=c11)` | **port CMakeLists** |
| 平台 define（`DPSDK_BARE_METAL`，`ZENOH_GENERIC`）| **product cmake** |

**库级 CMakeLists.txt 模板**：
```cmake
add_library(libname STATIC src/libname.c)
target_include_directories(libname PUBLIC include)
# Port 实现由外部注入，库本身不设任何平台 flags
target_link_libraries(libname PRIVATE libname_port_impl)
```

**产品级 CMakeLists.txt 组装示例**：
```cmake
cmake_minimum_required(VERSION 3.16)
project(myproduct C)

# ── 全局编译标准与警告（root 层职责）──
set(CMAKE_C_STANDARD 99)
add_compile_options(-Wall -Wextra -Werror)

# ── 可选：Sanitizer（仅 hosted 构建）──
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
if(ENABLE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

# ── 选择 port 实现（产品层职责）──
set(LIBNAME_PORT "posix" CACHE STRING "Port implementation: posix | cmsis_os2 | bare_metal")
add_subdirectory(libname/port/${LIBNAME_PORT})   # 提供 libname_port_impl target

# ── 添加库 ──
add_subdirectory(libname)                         # 自动链接 libname_port_impl
```

---

## 必须文件 3：CLAUDE.md

每个模块根目录放置 `CLAUDE.md`，供 AI 辅助开发时加载上下文。模板内容：

```
# libname

## 概述
一句话描述本模块功能和定位。

## 构建
- 编译：`cmake -B build && cmake --build build`
- 测试：`ctest --test-dir build`
- 平台选择：`cmake -B build -DLIBNAME_PORT=posix`

## 架构约束
- src/ 内禁止任何平台 API 调用，所有平台依赖必须经 port 层
- 类型规范遵循 SKILL.md 固定宽度类型策略
- 新增 port 函数必须同步更新 libname_port.h 和所有 port 实现

## 当前 Port 实现
- posix：Linux/macOS（已完成）
- cmsis_os2：Cortex-M + CMSIS-OS2（已完成/进行中/未开始）
- bare_metal：裸机（已完成/进行中/未开始）
```

---

## 改造检查清单（迁移现有库时逐项核对）

### Compat Header
- [ ] 已创建 `include/libname_compat.h`，含所有必要宏（对照 `templates/libname_compat.h`）
- [ ] `LIBNAME_SECTION` 宏存在（macOS/Linux 自动区分）
- [ ] `LIBNAME_DIAG_PUSH/POP/IGNORE` 存在（clang/gcc 自动区分）
- [ ] 无 `#ifdef __APPLE__` 散落在核心代码中（应全在宏里）

### 类型规范
- [ ] API 边界无裸 `long`/`unsigned long`/`unsigned int`/`short`
- [ ] 内存大小参数用 `size_t`（不是 `uint32_t`）
- [ ] 指针转整数用 `uintptr_t`
- [ ] printf 格式用 `PRId32`/`PRIu32`/`%zu`/`%p`
- [ ] `char` 仅用于文本字符串，字节流用 `uint8_t *`
- [ ] `bool` 来自 `<stdbool.h>`（不自定义）

### Port 层隔离
- [ ] `src/` 内无任何 RTOS/POSIX/硬件 API 调用
- [ ] `include/libname_port.h` 是纯接口声明（含 doxygen 文档，无 `#error`）
- [ ] `port/template/` 提供带 `#error` 的空实现参考
- [ ] Port CMakeLists 提供 `libname_port_impl` STATIC target
- [ ] 核心 CMakeLists 通过 `libname_port_impl` 注入 port

### CMake 配置
- [ ] 无平台 flags 在 root CMakeLists（下沉到 port/product）
- [ ] 平台链接库（`-lpthread`，`-lrt`）在 port CMakeLists
- [ ] 硬件架构 flags 在 BSP CMakeLists

### Atomics（若库用到）
- [ ] C/C++ 共享头文件中 `<stdatomic.h>` 有 `#ifndef __cplusplus` 守卫
- [ ] C++侧用 `std::atomic<T>`，C侧用 `_Atomic(T)`

### 对齐与 Struct
- [ ] packed struct 字段无非对齐访问（ARM32 会 fault）
- [ ] 关键 struct 布局有 `LIBNAME_STATIC_ASSERT(offsetof(...))` 验证
- [ ] Pool 缓冲区有明确 `alignas(N)` 声明

---

## 常见陷阱速查

| 陷阱 | 症状 | 修复 |
|------|------|------|
| Linker section macOS vs Linux | macOS 上 section 符号找不到 | 用 `LIBNAME_SECTION(name)` 宏 |
| `long` 宽度 | LP64 下 `long` 是64位，截断 | 改 `int32_t`/`int64_t` |
| `char` 符号性 | ARM 默认 unsigned，条件判断行为不同 | 显式 `int8_t`/`uint8_t` |
| `__FILE__` 全路径 | 日志暴露构建目录 | 用 `__builtin_strrchr(__FILE__, '/') + 1` |
| Packed struct 非对齐 | ARM32 data abort | 显式填充或只用于序列化 |
| 有符号溢出 UB | 被编译器优化掉，逻辑失效 | 改无符号或用 `__builtin_add_overflow` |
| `printf %d` 用于 `int32_t` | 64位下类型不匹配 | 改 `PRId32` |
| `_Atomic` 与 C++ 混用 | 链接/编译冲突 | `#ifndef __cplusplus` 守卫 |
| `##__VA_ARGS__` 空参数 | 严格 C 标准报错 | GCC+Clang 目标下可用，记录说明 |
| `static inline` vs `inline` | C99 `inline` 需 extern 定义 | 统一用 `static inline` |

---

## 参考模板文件

- `templates/libname_compat.h` — 完整 compat 宏模板（含注释）
- `templates/libname_port.h` — 完整 port 接口声明（纯函数原型 + doxygen 文档）
- `templates/libname_port_impl.c` — Port 实现空模板（含 #error 哨兵）
- `templates/CMakeLists_lib.txt` — 库 CMakeLists 模板
- `templates/CMakeLists_port.txt` — Port CMakeLists 模板

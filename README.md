# CProject

Linux 原生 C 工程模板（CMake + Ninja + gcc + gdb + CTest），在 WSL2 里开发、编译、调试。

## 为什么是这套结构

| 设计 | 解决什么问题 |
|---|---|
| 业务逻辑抽成 `core` 静态库 | 单元测试可以直接链接，不需要 `main()` |
| 产物统一落在 `build/<preset>/bin` | `.gitignore` 只需一行，路径在 `launch.json` 里稳定 |
| `CMakePresets.json` 而不是手敲 cmake 参数 | 团队/CI/本机用同一套配置，不会出现"我这能编" |
| `cmake/CheckElf.cmake` 构建后校验 | 挡住误用 MinGW 产出的 PE，编译期就报错而不是上线才发现 |
| `ENABLE_WERROR` 只在 release 开 | 开发时不打断，发布时零警告 |
| `asan` preset | 一条命令切到内存/UB 检查 |

## 目录

```
.
├── CMakeLists.txt          # 唯一构建入口
├── CMakePresets.json       # debug / release / asan 三套预设
├── Makefile                # make 用户的薄封装，不含任何编译开关
├── .clang-format           # 4 空格缩进 / 100 列
├── cmake/CheckElf.cmake    # 产物必须是 Linux ELF
├── include/greet.h         # 公共头文件
├── include/linked_list.h   # 单链表类型和反转接口
├── src/greet.c             # 业务逻辑（编译进 core 库）
├── src/linked_list.c       # 单链表操作
├── src/main.c              # 程序入口
├── tests/                  # CTest 单元测试
├── scripts/check-elf.sh    # 手动校验产物格式
└── .vscode/                # F5 断点调试 + 构建任务
```

## 常用命令

```bash
make build          # 配置 + 编译（debug）
make test           # 编译 + 跑 ctest
make run            # 编译 + 运行
make asan           # AddressSanitizer + UBSan 构建
make release        # O2 优化，警告视为错误
make format         # clang-format 格式化
make check-elf      # 校验产物是 Linux ELF
make clean
```

不用 make 也可以直接走 CMake：

```bash
cmake --preset debug
cmake --build --preset debug -j
ctest --preset debug --output-on-failure
```

## VS Code 调试

1. 用 WSL 模式打开本目录（左下角显示 `WSL: Ubuntu-24.04`）
2. 在 `src/greet.c` 里点行号设断点
3. 按 F5 → 选 `Debug (gdb)`

`preLaunchTask` 会自动先编译，不用手动 build。

## 新增一个源文件

1. 把 `.c` 放进 `src/`，`.h` 放进 `include/`
2. 在 `CMakeLists.txt` 的 `add_library(core STATIC ...)` 里加一行
3. 重新 `make build`

## 三条硬规则

- **代码不要放在 `/mnt/c/` 或 `/mnt/d/`**：WSL 访问 Windows 盘走 9p 协议，编译和 `git status` 会慢 5–10 倍。项目一律放 `~/projects/`。
- **不要用 MinGW 编译后拷到 Linux**：产物是 PE，格式不兼容，必须 Linux 侧编译。
- **不要提交 `build/`**：已在 `.gitignore` 里。
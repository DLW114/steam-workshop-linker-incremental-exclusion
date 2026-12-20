# steam-workshop-linker-incremental-exclusion

[steam-workshop-linker](https://github.com/DLW114/steam-workshop-linker) 的配套命令行工具，用于对 SteamCMD 创意工坊下载脚本做**增量剔除**：扫描本地已经下载的模组目录，删除下载脚本中对应的 `workshop_download_item` 条目，只保留尚未下载的模组。

典型场景：使用 `steam-workshop-linker` 导出一份包含大量模组的 SteamCMD 脚本，先下载一部分；之后再次运行本工具，把已经存在的模组剔除掉，只下载剩余的模组。

> 这是一个 CLI 工具，需要使用者具备一定的终端操作基础。

## 功能特性

- 读取 `steam-workshop-linker` 生成的 `steamcmd_app_XXXXX.txt`。
- 扫描 SteamCMD 创意工坊内容目录，识别其中以模组 ID 命名的子文件夹。
- 将输入脚本中已下载模组对应的行剔除。
- 统计并输出被剔除的模组数量。
- 预留 `-o/--output` 参数，用于指定处理后脚本的输出路径。

## 工作原理

1. `-d/--target-dir` 指定 SteamCMD 创意工坊内容目录，例如：
   `.../steamapps/workshop/content/<appid>`，其下每个子文件夹的名称就是一个创意工坊物品 ID。
2. `-i/--input-file` 指定待处理的 SteamCMD 脚本。
3. 程序扫描目标目录中的子文件夹，并逐行读取输入文件；每行按空格切分，取第 3 个字段作为创意工坊物品 ID。
4. 若目标目录中存在同名子文件夹，则认为该模组已经下载，程序会将输入文件中的这一行标记为剔除，不再输出。
5. 其余行保留原有顺序和内容，可写入新的 SteamCMD 脚本。

## 环境要求

- Linux（当前代码使用 `<dirent.h>` 等 POSIX 接口）。
- 支持 C 语言的编译器（如 GCC）。
- [xmake](https://xmake.io/) 构建工具。
- 首次构建需要联网，xmake 会自动获取依赖 [`aargh`](https://github.com/adamharrison/argh)。

## 构建

在项目根目录执行：

```bash
# 默认以 debug 模式构建
xmake

# 如需 release 版本
xmake f -m release
xmake
```

构建产物位于：

```text
build/linux/x86_64/debug/steam-workshop-linker-incremental-exclusion
build/linux/x86_64/release/steam-workshop-linker-incremental-exclusion
```

可执行 `--help` 查看命令行帮助：

```bash
./build/linux/x86_64/debug/steam-workshop-linker-incremental-exclusion --help
```

## 使用方法

```text
steam-workshop-linker-incremental-exclusion [OPTIONS]
```

| 选项 | 说明 | 默认值 |
| --- | --- | --- |
| `-m, --mode <value>` | 程序模式，目前仅支持 `IE`（增量剔除，Incremental Exclusion） | `IE` |
| `-d, --target-dir <value>` | 创意工坊模组目录，即包含各模组子文件夹的目录 | 无，IE 模式下必须提供 |
| `-i, --input-file <value>` | 待剔除的 SteamCMD 脚本 | 无，IE 模式下必须提供 |
| `-o, --output <value>` | 处理后的脚本输出路径 | `output.txt` |
| `-h, --help` | 显示帮助信息 | - |

### 示例

假设你已经通过 `steam-workshop-linker` 导出了 `steamcmd_app_294100.txt`，并下载了其中一部分模组：

```bash
./build/linux/x86_64/debug/steam-workshop-linker-incremental-exclusion \
  -m IE \
  -d "$HOME/.steam/steam/steamapps/workshop/content/294100" \
  -i steamcmd_app_294100.txt \
  -o missing_mods.txt
```

输入文件内容示例：

```text
login anonymous
workshop_download_item 294100 1234567890
workshop_download_item 294100 9876543210
workshop_download_item 294100 1111111111
```

如果 `1234567890` 已经存在于目标目录，则新脚本中该行会被剔除，保留其余内容：

```text
login anonymous
workshop_download_item 294100 9876543210
workshop_download_item 294100 1111111111
```

新的脚本可直接交给 SteamCMD 使用：

```bash
./steamcmd.sh +runscript missing_mods.txt
```

## 当前状态与注意事项

- 目前只实现了 `IE`（增量剔除）模式。
- 目录扫描、输入解析和匹配统计已经完成；`IE_save_file()` 输出写回函数已经写好，但**尚未接入 `IEMain()` 主流程**。因此当前版本运行结束后只会打印剔除数量，暂不会实际生成输出文件，`-o/--output` 也暂时不生效。
- 输入文件须为空格分隔的 SteamCMD 脚本格式，程序按每行第 3 个字段识别模组 ID；`login anonymous` 等首行会被跳过。
- 目标目录、输入文件未提供或无法打开时，程序会打印错误信息；IE 模式下请始终同时提供 `-d` 和 `-i`。
- 本工具不会修改目标目录中的任何模组文件，也不会改动原始输入脚本。

## 项目结构

```text
src/
├── main.c                  # 程序入口
├── SWLIE.h                 # 全局变量与函数声明
├── init/
│   ├── get_argv.c          # 命令行参数解析
│   └── execf.c             # 根据模式分发执行
└── IEModeFunc/
    ├── IEMain.c            # IE 模式主流程
    ├── getdir.c            # 扫描目标目录
    ├── getfile.c           # 读取输入脚本
    ├── IEF.c               # 匹配并标记需剔除的条目
    └── save_file.c         # 将结果写回输出文件
```

## 相关项目

- [steam-workshop-linker](https://github.com/DLW114/steam-workshop-linker) — 用于提取 Steam 创意工坊订阅并生成 SteamCMD 批量下载脚本。


## 许可证

本项目以 GNU General Public License v3.0 or later（GPL-3.0-or-later）授权，
详见 [LICENSE](LICENSE)。

Copyright (C) 2026 DLW114

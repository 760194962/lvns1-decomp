# 接手说明

用中文和用户交流。目标、进度、命令见 `README.md`；这里只写接着做需要知道的事。

## 范围

- 只做 1996 年的 `SIZUKU.EXE`。不做 2009 年的雫Origin，目前也不做移植。
- 只涉及引擎代码。`MAX_DATA.PAK` 里的 `HVS*` 图是成人场景而角色是高中生：不要查看、解包、导出或做对比图。
  需要验证 LFG 解码时，用标题、背景、`NEXT*` 这类普通图。
- 不要提交游戏文件、编译器或从中取出的数据。

## 准备

1. `SIZUKU.EXE`（安装目录里的即可），核对 README 里的 SHA-1。
2. 编译器：`git clone https://github.com/itsmattkc/MSVC400`。只有 4.0 对得上，4.2 / 5.0 / 6.0 不行。
3. 参考源码：用户的 `lvns3-decomp`（同一引擎的后续版本）。**写每个函数前先在它的 `match/*.c` 里找同名或同类函数**，
   并先读它的 `match/README.md`，里面有大量编译器习性的记录。用户还有 `white-album-1998-decomp`。
4. Linux 上编译 wibo 时关掉 LTO（`-DWIBO_ENABLE_LTO=OFF`）。wine 在之前的云环境里启动就崩，没有用它。
5. 设 `SIZUKU_EXE` 后，`tools/asm.py` 可省略 `--exe`。`match.py` 仍要写 `--vc` 和 `--exe`。

每次提交前跑一次不带参数的 `match.py`，已匹配的数量不能减少；再更新 README 的进度表。

## 写了还没对上的

| 函数 | 现状 / 线索 |
|---|---|
| `cd_close` 4045B0 | 逻辑对；`&gp` 应在 esi，`mciSendCommand` 指针应在 edi，现在正好对调。0–100 个上文声明都试过 |
| `bgm_line_show` 40EE70 | 只差一处：载入 `g_bgm_title` 等指针时原版用 ecx，现在用 eax |
| `flags_keep` 4081D0 | 前三段 memcpy 已对；末尾四个单字节复制的寄存器和载入顺序不同 |
| `font_load` 408430 | 只差一条 `cmp` 的操作数顺序（比较文件头 8 字节处） |
| `quake` 401990 | 只差一条存储的先后：原版先载入 x、y 再存 x |
| `glyph_draw` 40BFE0 | 内联汇编已对；前面算 `dst` 的顺序不同，原版直接复用刚存进 `g_lock_bits` 的 eax |
| `choice` 403FE0 | 第二个循环用另一个变量；前面放 15 个声明时 98%，只差 `script_run` 参数入栈的先后 |
| `game_continue` 40E600 | 逻辑应该对；原版没有把常量 260 提到循环外，也没用 ebp |

| `game_main` 4026A0 | 逻辑对；原版把 `OpenFile` 的地址缓存在 edi，现在缓存的是 `GetDriveType`；开头 `scn_no = 0xFF` 与 `g_front_buffer` 载入的先后不同 |
| `window_proc` 407470 | 90%；`WM_DISPLAYCHANGE` 循环的指针应在 ebx、i 在 ebp；`g_size_id` 比较的操作数方向；`g_window_h` 赋值的先后。LVNS3 把局部变量声明在各 `case` 块里，已照做 |
| `menu_run` 40C470 | 第一个循环开头 `movsx ebx,bp` 应在 `rect_set` 之前，颜色应在 cx，比较应为 `i - cur` |
| `text_redraw` 4062A0 | c 应在 ax；y / col / shadow 应依次在 bp / di / bx；`x >= 616`、`x >= 592` 原版是两处分开的比较（现在的写法只是寄存器最接近） |
| `pak_load` 408620 | 栈多了 4 字节（应为 0x1E8）；f 应在 ebx，n 在 esi，h 与 name 共用 edi |
| `lfg_decode` 40D9B0 | 97%；`[esi+eax]` 的基址 / 变址顺序、`index[i] = i` 循环的寄存器 |

`40E4E0`、`40C970`、`407960` 是 `asm.py` 误认的边界，分别属于 `buffer_to_raw`、`msg_command`、`window_proc`；
`asm.py --todo` 只剩这三项，即所有函数都已写出。

## 建议顺序

函数都已写出，剩下的是上表。先做只差几处的：`game_main`、`window_proc`、`text_redraw`、`menu_run`，
再做 `lfg_decode`、`pak_load`，最后是带内联汇编的 `glyph_draw`、`quake`。

## 写法经验（《雫》特有的部分）

- **`0x418980` 起的 4180 字节是一个结构体 `g_state`（存档区，见 `match/state.h`）**，`0x41AA40`、`0x4199E0` 是同布局的副本。
  用成员而不是独立的全局变量，寄存器分配才对得上。
- 带内联汇编的函数里，局部变量都在 `[ebp-x]` 上，声明和首次赋值的顺序会直接反映出来。
- 全局变量连续赋值时，双字节存储会和前后的存储交错；`state_reset` 的源码顺序是据此反推的。
- `EnableMenuItem(GetMenu(...), ...)` 要先把菜单存进局部变量。
- 原作者多用指针递增（`*p++`），少用下标；计数器几乎都是 `short`，标志和坐标多是 `WORD`。
- 内联汇编块自带 `pushfd / pushad / cld … popad / popfd`。局部变量不要叫 `sp`，会撞寄存器名，用 `src` / `dst`。
- 编译器会按文件里先前出现过的声明改变寄存器分配。逻辑对、只差寄存器时，先用 `vary.py` 的 `--ctx`，不要急着改写逻辑。
- 循环体开头就出现 `movsx`，且计数器和它的 32 位副本各占一个寄存器：源码里多半有 `int m = i;`（`opening_movie` 靠它对上）。
- 语句顺序会决定零值用寄存器还是立即数：`amp = 0; phase = 0;` 与反过来写结果不同；连写 `a = b = 0` 又不同。
- `script_run` / `scn_vars_init`：先把几句初始化的先后排对，后面几百行的寄存器会一起对上，不要逐处去改。
- 跳转表里比源码多出一项时，原版有一个空的 `case`；只写 `break` 不会产生表项，要有一条会被删掉的语句（`scn_vars_init` 的 0x68）。
- `for` 与手写的倒数 `do … while` 即使指令相同，寄存器分配也不同，优先写 `for`。
- 参数写成 `WORD` 还是 `short` 会改变分配和比较方向，差几处时值得都试。
- 看相似度时以指令为准，不看百分比：多一条指令就会让后面的跳转距离全部错位。

`vary.py` 的用法：在源码里把拿不准的地方写成 `@{写法一@|写法二@|写法三@}`，它会编译所有组合，
找到完全匹配就写回文件，否则列出最接近的版本还差什么；`--ctx N` 是函数前放 0–N 个没用到的声明。
改动或增删一个函数会影响它后面的函数，所以改完要重跑整个文件；没找到则文件里仍留着这些标记，提交前要收回成普通写法。双核机器上约每秒 2–3 次编译。

## 文件格式速记

- `MAX_DATA.PAK`（LEAFPACK）：11 字节密钥做减法，目录在文件末尾，每项 24 字节。
- `SCN*.DAT`：两个 16 字节对齐的 LZSS 块。正文双字节字符首字节为 0x80–0x8F，低 12 位是字符编号。
- `KNJ_ALL.KNJ`：24×24 点阵，每字 72 字节，按 3 个 8 像素宽的竖条存放；编号 c 对应第 c−1 个字。

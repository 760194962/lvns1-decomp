# lvns1-decomp

《雫 -しずく-》（Leaf）1996 年 Windows 版 `SIZUKU.EXE` 的逐字节匹配反编译。
目标是还原引擎源码，不是移植。2009 年《痕》重制版同捆的「雫Origin」是另一次编译的新引擎，不在范围内；
两版的区别见 [video-game-research/leaf/shizuku.md](https://github.com/760194962/video-game-research/blob/main/leaf/shizuku.md)。

《雫》最早是 1996 年 1 月 26 日的 PC-98 版；这里做的 Windows 版是同年的移植（`SIZUKU.EXE` 链接于 1996-06-08，光盘文件日期 1996-06-28）。

仓库里没有游戏文件，也没有编译器，需要自备：

| | |
|---|---|
| `SIZUKU.EXE` | 91,648 字节，SHA-1 `e7aebb339f3bcc89f3096ff84b4d94b57795b526` |
| 编译器 | Visual C++ 4.0（链接器 3.0），选项 `/O2 /Gy`；已用静态链接的 C 运行库逐函数确认 |

## 进度

| | 函数 | 字节 |
|---|---|---|
| 游戏代码合计（约，函数边界自动识别） | 190 | 56,700 |
| `match/` 里已匹配 | 164 | 52,720 |
| 与 To Heart（LVNS3）相同，`lvns3-decomp` 的源码直接匹配 | 22 | 2,778 |
| 写了但还没对上 | 2 | 1,184 |

全部函数都已写出；按字节约 93% 已匹配。「匹配」指机器码相同，并且每个调用目标和全局变量地址都正确。

## 用法

```
pip install capstone pefile
python tools/match.py  --vc <MSVC400> --exe SIZUKU.EXE              # 全部重新编译并比较
python tools/match.py  --vc <MSVC400> --exe SIZUKU.EXE -d save_encode match/save.c   # 看某个函数的差异
python tools/asm.py    --exe SIZUKU.EXE --todo                      # 还没写的函数：地址、大小
python tools/asm.py    --exe SIZUKU.EXE 408620                      # 带名字的反汇编
python tools/vary.py   --vc <MSVC400> --exe SIZUKU.EXE match/save.c log_add   # 自动试多种写法
python tools/hunt.py   --vc <MSVC400> --exe SIZUKU.EXE match/x.c 函数 -t 60 -o best.c   # 只差寄存器时用：每秒试几百种
python tools/spread.py --vc <MSVC400> --exe SIZUKU.EXE match/x.c 函数 "reg(r'cmp (\w+), 0x24')"   # 统计某处由哪种写法决定
python tools/shared.py --vc <MSVC400> --exe SIZUKU.EXE --lvns3 <lvns3-decomp> # 核对共用函数
```

Windows 上直接运行。Linux 上还需要 `objdump` 和 [wibo](https://github.com/decompals/wibo)，并设 `WIBO=<wibo 的路径>`；
漏设时会报 `CL.EXE: Permission denied`。

## 目录

- `match/`：C 源码。`// FUNCTION 0x地址` 标在函数前，`// SYMBOL 0x地址 名字` 声明外部符号。
- `symbols/`：未写函数和全局变量的名字、C 运行库、与 LVNS3 共用的函数。名字是推测的，不是原作者的。
- `tools/`：见上。
- `CLAUDE.md`：接手说明、写法经验、待办顺序。

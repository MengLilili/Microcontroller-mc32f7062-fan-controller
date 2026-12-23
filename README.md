# 台地扇按键、风速与定时控制 · Fan panel, speed selection and timer

[中文](#中文) · [English](#english)　`T12 · MC32F7062 · taidii`

## 中文

面板固件处理电源、风速、定时与摇头键。风速分支切换三路输出，定时键改变指示组合。蜂鸣和红外采样由定时器 0 驱动。

### 工程入口与依赖

- 工程文件　[taidii.Proj](taidii.Proj)
- 应用源码　[taidii.c](taidii.c) · [user.h](user.h)
- 目标与语言　MC32F7062 · C · WinScopeIDE-C

工程用到的器件头文件包括 `mc32-common.h` · `mc32F7062.h`。当前目录未附带这些头文件，换机后请核对原工具链与器件支持路径。

### 引脚速查

| 定义文件 | 源码中的端口别名 |
| --- | --- |
| [user.h](user.h) | `p_swh = P11D` · `p_hig = P04D` · `p_mid = P05D` · `p_low = P06D` |
| [user.h](user.h) | `p_k_pwr = P12D` · `p_k_tim = P13D` · `p_k_swh = P14D` · `p_k_cls = P00D` |
| [user.h](user.h) | `p_k_spd = P03D` · `p_buz = P01D` · `p_ir = P20D` · `p_seg1 = P16D` |
| [user.h](user.h) | `p_seg2 = P15D` · `p_seg3 = P07D` · `p_seg4 = P02D` · `p_com1 = P21D` |
| [user.h](user.h) | `p_com2 = P17D` |

引脚表来自宏定义。请结合 `IO_Init` 的端口方向和实际板图确认哪些引脚启用。

### 按键与定时器如何配合

| 触发条件 | 代码行为 |
| --- | --- |
| 电源键 · `P12D` | 切换 `fg_pwr_exe` 和面板指示。进入关闭分支时清除三路风速输出。 |
| 风速键 · `P03D` | 开机后按 `fg_count_spd` 顺序切换 `P04D → P06D → P05D`，依次对应高、低、中挡。 |
| 定时键 · `P13D` | 切换 8 个计数分支。部分分支写入相同的段位，实际定时时长不能从分支数直接推断。 |
| 摇头键 · `P14D` | 按键分支调整标志并清除部分输出。未看到它直接驱动 `p_swh`。 |
| `int_isr` | 每次定时器 0 事件执行 `buz_sing` 和 `ir_read`。累计 5 次后设置 `fg_buz_itv` 与 `fg_del_itv`。 |

### 红外接收边界

`user.h` 把 `p_ir` 映射到 `P20D`，而 `ir_read` 的边沿比较先读 `IOP0` 的第 1 位。请对照原板与端口方向核实两者。`ir_deal` 检查 `0x00FF` 和 `0xA25D`，后者对应的动作块为空。当前可展示接收与判断路径，遥控执行尚未证实。

### 打开与验证

用匹配 MC32F7062 的 WinScopeIDE-C 环境打开上面的 `.Proj`。核对芯片、时钟和头文件搜索路径，先在工程副本中查看编译日志。

断开电机和功率级，先核对按键与逻辑输出，再观察连续换挡、定时选择和蜂鸣时序。红外动作和摇头执行需单独核实。

### 来源与状态

个人开发的台地扇控制系列，记录本目录中的应用逻辑。保留原始芯片例程及第三方材料的署名。

随附 `user.h` 的原始署名为 `SINOMCU-FAE`。应用逻辑与厂商基础代码分开说明，公开前请核对随附示例的再分发条件。

本说明依据工程配置和现存文件整理。未在换机后重新编译、烧录或实测。

---

## English

Panel firmware handles power, speed, timer and oscillation keys. Speed selection switches three outputs, while the timer key changes indicator combinations. Timer 0 drives buzzer timing and infrared sampling.

### Entry and dependencies

- Project　[taidii.Proj](taidii.Proj)
- Application　[taidii.c](taidii.c) · [user.h](user.h)
- Target and language　MC32F7062 · C · WinScopeIDE-C

Device headers include `mc32-common.h` · `mc32F7062.h`. These headers are outside this directory. Verify the original toolchain and device support paths after migration.

### Pin reference

| Defined in | Port aliases in source |
| --- | --- |
| [user.h](user.h) | `p_swh = P11D` · `p_hig = P04D` · `p_mid = P05D` · `p_low = P06D` |
| [user.h](user.h) | `p_k_pwr = P12D` · `p_k_tim = P13D` · `p_k_swh = P14D` · `p_k_cls = P00D` |
| [user.h](user.h) | `p_k_spd = P03D` · `p_buz = P01D` · `p_ir = P20D` · `p_seg1 = P16D` |
| [user.h](user.h) | `p_seg2 = P15D` · `p_seg3 = P07D` · `p_seg4 = P02D` · `p_com1 = P21D` |
| [user.h](user.h) | `p_com2 = P17D` |

These are macro definitions. Check port direction in `IO_Init` and the board schematic for active signals.

### Keys and timer operation

| Trigger | Behavior in source |
| --- | --- |
| Power · `P12D` | Toggles `fg_pwr_exe` and the panel indicators. The off branch clears all three speed lines. |
| Speed · `P03D` | When enabled, `fg_count_spd` cycles through `P04D → P06D → P05D` for high, low and medium. |
| Timer · `P13D` | Cycles through eight cases. Several write identical segment states. The case count alone does not establish actual durations. |
| Oscillation · `P14D` | The branch changes flags and clears selected outputs. It does not directly drive `p_swh`. |
| `int_isr` | Calls `buz_sing` and `ir_read` on Timer 0 events. Five events set `fg_buz_itv` and `fg_del_itv`. |

### Infrared limits

`user.h` maps `p_ir` to `P20D`, while edge detection in `ir_read` first samples bit 1 of `IOP0`. Verify both against the original board and port directions. `ir_deal` checks `0x00FF` and `0xA25D`. The latter action block is empty. Reception and matching can be inspected, but remote actuation is unverified.

### Opening and verification

Open the linked `.Proj` in a WinScopeIDE-C setup with MC32F7062 support. Verify the chip, clock and include paths. Review the build log in a working copy.

Disconnect the motor and power stage. Inspect key inputs and logic outputs first, then repeated speed changes, timer selection and buzzer timing. Verify remote actions and oscillation separately.

### Origin and status

Part of a personal fan controller development series. This guide covers the application logic in this folder. Original credits for chip examples and third-party materials remain applicable.

The original credit in `user.h` is `SINOMCU-FAE`. The application logic and supplied code have separate origins. Check redistribution terms for the bundled example before release.

Based on the project configuration and files on disk. No build, flashing or board test was performed after migration.

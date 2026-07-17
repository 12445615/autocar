## Example Summary

Empty project using DriverLib.
This example shows a basic empty project using DriverLib with just main file
and SysConfig initialization.

## Peripherals & Pin Assignments

| Peripheral | Pin | Function |
| --- | --- | --- |
| SYSCTL |  |  |
| DEBUGSS | PA20 | Debug Clock |
| DEBUGSS | PA19 | Debug Data In Out |

## BoosterPacks, Board Resources & Jumper Settings

Visit [LP_MSPM0G3507](https://www.ti.com/tool/LP-MSPM0G3507) for LaunchPad information, including user guide and hardware files.

| Pin | Peripheral | Function | LaunchPad Pin | LaunchPad Settings |
| --- | --- | --- | --- | --- |
| PA20 | DEBUGSS | SWCLK | N/A | <ul><li>PA20 is used by SWD during debugging<br><ul><li>`J101 15:16 ON` Connect to XDS-110 SWCLK while debugging<br><li>`J101 15:16 OFF` Disconnect from XDS-110 SWCLK if using pin in application</ul></ul> |
| PA19 | DEBUGSS | SWDIO | N/A | <ul><li>PA19 is used by SWD during debugging<br><ul><li>`J101 13:14 ON` Connect to XDS-110 SWDIO while debugging<br><li>`J101 13:14 OFF` Disconnect from XDS-110 SWDIO if using pin in application</ul></ul> |

### Device Migration Recommendations
This project was developed for a superset device included in the LP_MSPM0G3507 LaunchPad. Please
visit the [CCS User's Guide](https://software-dl.ti.com/msp430/esd/MSPM0-SDK/latest/docs/english/tools/ccs_ide_guide/doc_guide/doc_guide-srcs/ccs_ide_guide.html#sysconfig-project-migration)
for information about migrating to other MSPM0 devices.

### Low-Power Recommendations
TI recommends to terminate unused pins by setting the corresponding functions to
GPIO and configure the pins to output low or input with internal
pullup/pulldown resistor.

SysConfig allows developers to easily configure unused pins by selecting **Board**→**Configure Unused Pins**.

For more information about jumper configuration to achieve low-power using the
MSPM0 LaunchPad, please visit the [LP-MSPM0G3507 User's Guide](https://www.ti.com/lit/slau873).

## Example Usage

Compile, load and run the example.

## 2026-07-17 调车备份记录

当前代码作为现场调车备份：第四问已经能够成功跑完整体流程。

当前未完全解决的问题：角度一致性还有偏差，尤其第二圈可能因为累计误差/识别时机导致跑出去；例如第一次目标角度 36 度时可以比较准，但第二圈同样逻辑可能够不到或偏出。

后续思路先不改代码，待实车验证后再选方案：

1. 用固定脉冲总量作为兜底距离：到达预设脉冲后如果还没有识别到黑线，就低速向预期方向搜索，直到识别到黑线再进入循迹。
2. 四段分别设置目标角度：不要所有圈复用同一套角度，按实际跑偏情况给每一段设置独立目标值，例如第一圈、第二圈分别微调。
3. 保留黑线识别作为最终切换条件，但增加“脉冲兜底 + 小角度搜索”，避免单纯依赖陀螺仪角度导致第二圈累计误差放大。

建议下一步优先观察每段进入循迹前的角度、OD、黑线识别状态，再决定是调角度目标值还是加搜索逻辑。

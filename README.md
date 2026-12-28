# Shell Font Manager

[Windhawk](https://windhawk.net/) 模块，可分别调整资源管理器列表与桌面图标、资源管理器顶部、Windows 设置、开始菜单及其他系统界面的字体、字重和字号。

## 安装

1. 停用作用于同一区域的其他字体替换模块。
2. 复制 [shell-font-manager.wh.cpp](./shell-font-manager.wh.cpp) 的完整源码，在 Windhawk 新建 Mod，粘贴后按 `Ctrl+B` 编译。更新时编辑已有模块。
3. 在模块设置中填入已安装的字体家族名并保存。**全局和分区字体都留空时，该区的字重和字号也保持原样。**

## 配置

| 参数 | 全局 | 分区 |
| --- | --- | --- |
| 字体 | 已安装的字体家族名 | 留空继承全局 |
| 字重 | `0` 沿用应用设置，`100–900` 指定字重 | `-1` 继承全局 |
| 字号 | `75–200`%，默认 `100`% | `0` 继承全局 |

只放大文件列表、左侧导航和桌面文字时，全局字体留空，在对应分区填写字体家族名，将字号设为 `110`。关闭该分区可恢复原样。

## 构建与测试

开发时用 PowerShell 7.3+ 运行 `./build.ps1 -Test`，使用 Windhawk 自带的编译器构建 x86、x64 模块并运行独立测试。

## 许可与致谢

[MIT](./LICENSE) · 基于 xh1le 的 [Change More Fonts](https://windhawk.net/mods/change-more-fonts) 和 DavidHiFi 的 [Shell Font Changer Plus](https://windhawk.net/mods/shell-font-changer-plus)。感谢 Gabriela Cristei 和 wodenwhel。

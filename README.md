# Shell Font Manager

[Windhawk](https://windhawk.net/) 模块，统一调整桌面、资源管理器、任务栏、开始菜单、设置和搜索的字体。1.1.2 不再读取旧版分区设置。

## 安装

1. 停用作用范围重叠的字体模块。
2. 在 Windhawk 新建或编辑已有模块，粘贴 [完整源码](./shell-font-manager.wh.cpp)，按 `Ctrl+B` 编译。
3. 填写已安装的字体家族名，保存后新开窗口检查效果。

## 配置

| 参数 | 默认值 | 说明 |
| --- | --- | --- |
| 字体家族 | `GN Sans` | 需自行安装或改用已有字体。留空停用全部替换 |
| 常规字重 | 500 | 原字重低于 600 时使用，可设 100–900 |
| 粗体字重 | 700 | 原字重达到 600 时使用，可设 100–900 |
| 字号缩放 | 100% | 可设 75%–200% |

要区分正文和粗体，请选支持对应字重的字体。部分自绘文字可能不受影响。

## 构建与测试

用 PowerShell 7.3+ 运行 `./build.ps1 -Test`，使用 Windhawk 自带的编译器构建 x86、x64 模块并运行独立测试。

实机检查时先保持 100% 字号，对比“此电脑”、设置和文件复制进度窗口中的正文、标题与图标，再调整字号检查是否裁切。

## 许可与致谢

[MIT](./LICENSE) · 基于 xh1le 的 [Change More Fonts](https://windhawk.net/mods/change-more-fonts) 和 DavidHiFi 的 [Shell Font Changer Plus](https://windhawk.net/mods/shell-font-changer-plus)。感谢 Gabriela Cristei 和 wodenwhel。

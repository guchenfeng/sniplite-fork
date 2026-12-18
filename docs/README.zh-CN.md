<div align="center">

<img src="../pics/icon.png" width="96" alt="sniplite 图标">

[![English](https://img.shields.io/badge/English-eaeef2?style=flat-square)](../README.md) ![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-1677e5?style=flat-square)

[![版本](https://img.shields.io/github/v/tag/guchenfeng/sniplite-fork?sort=date&label=%E7%89%88%E6%9C%AC&style=flat-square&color=1677e5)](https://github.com/guchenfeng/sniplite-fork/tags) ![系统](https://img.shields.io/badge/%E7%B3%BB%E7%BB%9F-Windows%2010%20%2F%2011-3b82f6?style=flat-square) [![许可证](https://img.shields.io/badge/%E8%AE%B8%E5%8F%AF%E8%AF%81-MIT-3b82f6?style=flat-square)](../LICENSE)

</div>

# sniplite

极度轻量的截图贴图工具，核心用汇编开发

*本项目是基于开源项目 [【MrTangLuyao/sniplite】](https://github.com/MrTangLuyao/sniplite) 的 v1.6.1 版本的个性化定制版*

> [!TIP]
> 图标在任务栏右下角，没看到的话点一下那里的小箭头。想让它一直显示，在 Windows 设置里搜索“其他系统托盘图标”，把 sniplite 打开。

## 定制版说明

### 个性化定制汇总

- 移除 OCR 相关组件：`ocr_ui.c`、`ocr_table.c`、`ocr_get.c`、`ort.h` 和识别引擎全部删除；`src\ocr.c` 是桩实现，所有 OCR 调用点保持惰性。OCR 设置页、热键、托盘/菜单入口和 `--ocr` 辅助进程一并移除。
- 保存后缀与编码选项：`sniplite.ini` 里存 `save_ext`、`jpeg_quality`、`png_filter`；WIC 编码器选项在 `src\image.S` 里经属性包写入（`IPropertyBag::Write`），按实际文件扩展名选择而非设置值。
- 构建和安装程序中不再有 `sniplite.com` ；命令行仅保留供 `exe` 内部使用所必需的部分。
- 只留英简两种语言：`locales\en.h` + `locales\zh-CN.h`，由 `extra_tools\split_langs.py` 从 `src\lang_text.h` 生成；`extra_tools\check_langs.py` 校验同步。
- `config_save` 先写 `sniplite.ini.tmp` 再原子替换，写入中途崩溃不会留下半个配置文件。
- 改名：所有程序名和文件属性集中在 `src/appinfo.h`（`APP_*`），`res/*.rc` 和 `build.ps1` 也从这里取。显示名（`APP_NAME_W`）可以用中文；exe 名、ini 节名和内部窗口类名必须保持 ASCII——具体边界见 `appinfo.h` 注释。`extra_tools/rebrand.py` 改文案，`extra_tools/wstr.py` 重新生成 `.S` 里的 UTF-16 字符串。

### 组件布局说明（`res\sniplite.rc`）

设置窗口是普通 Win32 对话框：`IDD_SETTINGS` 里只有一个页签控件（`IDC_TABS`），每个 `IDD_PAGE_*` 是子对话框模板，运行时被撑满页签显示区。每行一个控件，支持 `/* ... */` 注释。

参数顺序有两种写法，注意区分：

```rc
PUSHBUTTON  "", IDC_DEFAULTS, 152, 200, 60, 15
/*          文本    id            x    y   宽   高   [样式]   ← 样式在几何之后 */

CONTROL     "", IDC_TABS, "SysTabControl32", WS_TABSTOP, 6, 6, 240, 256
/*          文本    id      类名                样式        x  y  宽   高  ← 样式在几何之前 */
```

- `x, y`——控件左上角相对对话框（页面）左上角的偏移
- `width, height`——控件尺寸，单位是**对话框基单位**（随字体和 DPI 缩放，不是像素）
- `style`——`|` 连接的 `WS_*`/`BS_*`/`CBS_*`/`ES_*` 窗口样式；关键字形式下可省略
- `COMBOBOX` 的高度是下拉列表展开所需的空间，收起时只有一行高
- 控件 ID（`IDC_*`）定义在 `res\resource.h`；控件文字不写在 `.rc` 里，运行时由 `settings.c` 从语言表填充，所以改布局只需动 `x, y, width, height` 几个数字

### 改名步骤 （[定制版说明-个性化定制汇总](#个性化定制汇总)）

1. 改 src/appinfo.h 的 APP_* 值（名字、exe、版本都在这一个文件）
2. python extra_tools/rebrand.py captool（改文案）
3. python extra_tools/split_langs.py（重新生成语言文件）
4. python extra_tools/wstr.py "captool.overlay" 等（更新 .S 里的 UTF-16 字符串）
5. build.ps1 编译

## 默认快捷键

| 按键 | 作用 |
| --- | --- |
| **F1** | 截图 |
| **Shift+F1** | 快速截屏：鼠标所在的屏幕直接存成文件（保存位置在首选项里设置） |
| **F3** | 把复制的图片或文字贴到屏幕上 |
| **Shift+F3** | 隐藏 / 显示所有贴图 |
| **Enter** | 复制截图 |
| **Ctrl+S** | 保存截图 |
| **Ctrl+T** | 把截图贴到屏幕上 |
| **鼠标中键** | 把截图贴到屏幕上 |
| **Ctrl+L** | 长截图，滚动页面自动拼接 |
| **Esc** | 取消截图 |
| **方向键**、**W A S D** | 把鼠标或选区挪一个像素，同时按住 Shift 挪十个 |
| **滚轮** | 截图时换窗口范围，贴图时缩放 |
| **双击** | 关闭贴图 |

## 常见问题

### 软件有多大？

极其轻量，不到 1 MB。

### 怎么截长图？

框选区域，点长截图按钮（Ctrl+L），然后自己滚动页面。sniplite 会把滚过的内容自动拼起来，旁边的预览条显示已经拼好的部分。按 Enter 复制，按 Esc 取消，也可以保存、贴图或者识别其中的文字。

### 截图保存在哪里？

按 Ctrl+S 时，保存对话框会打开上次保存的文件夹；第一次保存，或者那个文件夹不在了，就打开用户目录。同一页可以选保存后缀（PNG/JPEG/BMP），“压缩”一栏跟着变：JPEG 时是质量，PNG 时是滤镜方式。快速截屏（Shift+F1）直接存到默认保存位置，没改过就是用户目录，可以在首选项的截屏页里更改。在那里勾选“截图时同时保存文件”，复制或贴图的截图也会同时存一份到这个文件夹。“文件名格式”一栏可以选文件怎么命名，有几种日期时间格式。勾选下面的“文件名前加上:”，文件名前面会加上所截窗口的程序名，例如 `Obsidian_sniplite_2026-12-03_10-15-00.png`，也可以在它下方的列表里改成窗口标题。

### 快捷键和游戏冲突怎么办？

在首选项的控制页勾选“全屏程序（如游戏）在前台时让出快捷键”后，只要占满屏幕的程序在前台，sniplite 就会暂时放开快捷键，按键直接交给那个程序，切走后再拿回来。不是全屏运行的程序，可以加到“让出快捷键的程序”里：点“管理”，用“新建”填程序的文件名（比如 `game.exe`），或者用“浏览”直接选中程序。

### 占多少内存？

平时大约 50 MB，主要是显卡驱动占的，刚截完图会短暂多占一些。想更省的话，可以在首选项的截屏页里选省内存，只占 2 MB 左右，代价是截图会慢一点。

### 能像 QQ 截图那样，打开就截图、截完就退出吗？

在首选项的“常规”页勾选“打开即截图，截完退出”。之后打开 sniplite 就直接进入截图，截完（贴图也都关掉后）自动退出。开机启动的 sniplite 仍然驻留托盘；按住 Shift 打开 sniplite 进入首选项。

> 已移除功能：命令行用 `sniplite capture --once` 也一样。

### 会在电脑上留下什么？

不用管理员权限，不改注册表。改过设置，或者用保存对话框存过文件（它会记住文件夹）后，会多一个设置文件，删掉它就恢复默认。

### 怎么换语言？

默认跟随 Windows 的语言。想换的话，从托盘图标打开首选项，在语言一栏里选。

### 能用命令行吗？

*不，个性化版本移除了那个。*

> 能，运行 sniplite help 就能看到用法。

## 自己编译

装好 [w64devkit](https://github.com/skeeto/w64devkit)（或其他 MinGW-w64），把它的 `bin` 文件夹加进 PATH，然后运行 `powershell -ExecutionPolicy Bypass -File build.ps1`，便携版 exe 会生成在 `build` 文件夹里（`pack.bat` 会拷到 `build\dist`）。源码在 `src` 里：要快的部分是汇编文件（`.S`），由 gcc 调用 GNU 汇编器编译，其余是 C 文件（`.c`）。不链接 C 运行库，只用到 Windows 自带的系统库。界面文字在 `src\lang_text.h`（条目列表）和 `locales\*.h`（每种语言一个文件）；`python extra_tools\check_langs.py` 可以检查两者是否同步。

## 许可证

[MIT](../LICENSE)



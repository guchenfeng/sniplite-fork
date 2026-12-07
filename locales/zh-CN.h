/* Texts of one language: one X("text") per row of src/lang_text.h, in the
 * same order and under the same #if program sections. Included by src/lang.c,
 * which defines X before including this file. */

/* Every text the user sees, in every language. One row per text:
 *   X(name, 简体中文, 繁體中文, English, 日本語, 한국어, Français, Deutsch, Español)
 * Included several times with different X (lang.h: the numbers S_<name>; lang.c: the
 * texts; lang.inc: the numbers for the assembly). Each program has its own rows:
 * sniplite.com (CONSOLE), the installer (SETUP), sniplite.exe (neither).
 * A row's texts take the same % arguments in the same order. */

#if defined(CONSOLE)

X("：又快又轻的截图工具\n" "\n" "  sniplite                     启动（已启动就看状态）\n" "  sniplite capture             开始截图，和按 F1 一样\n" "  sniplite capture --full --out a.png        整个屏幕存成文件\n" "  sniplite capture --rect 0,0,800,600        截这块区域到剪贴板\n" "  sniplite capture --wait --out 文件夹\\      选一块区域存进文件夹，选完才返回\n" "  sniplite capture --wait --once             未在运行时：截完图就退出\n" "  sniplite pin [图片]          贴到屏幕，不给图片就贴剪贴板\n" "  sniplite ocr                 框选一块区域识别文字，加 --copy 直接复制\n" "  sniplite settings            打开首选项\n" "  sniplite update              检查更新，加 --install 直接装上新版本\n" "  sniplite status              看状态\n" "  sniplite quit                退出\n" "\n" "小提示：\n" "  capture 还能加 --clip（复制）、--pin（贴图），可以一起用；--out 也可以给文件夹\n" "  start 可以临时换热键：--hotkey Ctrl+Alt+A（另有 --pin-hotkey、--toggle-hotkey）\n" "  start --gdi 用省内存的截屏方式，--dxgi 换回最快的\n" "  任何命令加 --json，输出给程序读\n" "\n" "退出码：0 成功，1 失败，2 参数不对，3 没在运行，4 没东西可贴，5 热键被占用，6 截图取消了\n")


X("找不到 sniplite.exe，它必须和 sniplite.com 放在同一个文件夹里\n")

X("无法启动 sniplite.exe\n")

X("sniplite.exe 没有正常启动\n")

X("用法：sniplite update [--install] [--json]\n")

X("正在下载新版本...\n")

X("已更新到 %s\n")

X("检查失败，请检查网络\n")

X("更新失败，请稍后再试\n")

X("有新版本 %s（现在是 %s），运行 sniplite update --install 安装\n")

X("还没有发布的版本\n")

X("已是最新版本 %s\n")

X("sniplite 没有在运行\n")

X("sniplite 在截图结束前退出了\n")

X("无法连接 sniplite 后台进程\n")


#elif defined(SETUP)

X("Microsoft YaHei UI")

X("安装 sniplite")

X("极度轻量的快速截图贴图工具")

X("安装到 %s")

X("更改位置…")

X("开机启动")

X("同时安装文字识别模块（另下载 12 MB）")

X("安装")

X("取消")

X("装好了，sniplite 已在后台运行。")

X("装好了，按 F1 截图，按 F3 贴图。")

X("完成")

X("安装失败：无法写入程序文件。")

/* also the name of the Start menu shortcut (install.h) */
X("卸载 sniplite")


#else

/* the font of every window and of the text drawn on screenshots and pins */
X("Microsoft YaHei UI")


/* ---- replies to commands (main.c) ---- */
X("%s 后面缺少参数值\n")

X("不认识的参数：%s（用 sniplite help 查看用法）\n")

X("无法识别的热键：%s（例：F1、Ctrl+Alt+A、Shift+F3、none）\n")

X("--gdi 和 --dxgi 只能选一个\n")

/* status: the hotkey labels in the order of HK_*, at most 15 columns wide */
X("截图热键")

X("快速截屏热键")

X("贴图热键")

X("显示/隐藏贴图")

X("识别文字热键")

X("复制文字热键")

X("sniplite %s 正在后台运行（PID %lu）\n")

X("未设置")

X("（注册失败：可能已被其他程序占用）")

X("截屏方式")

X("DXGI 显卡直读")

X("DXGI 初始化中")

X("贴图数量")

X("上次截图")

/* "<1> 12.3 <2> 4.5 <3> 6.7 <4>" */
X("热键到画面出现 ")

X(" ms（抓屏 ")

X("，绘制 ")

X("）\n")

/* tray icon tooltip */
X("\n截屏 %s")

X("\n贴图 %s")

X("sniplite 有新版本")

X("%s 已发布，点这里更新。")

X("截屏失败\n")

X("区域不在屏幕范围内\n")

X("内存不足\n")

/* "<1> 4.5 <2>" */
X("已截取 %d×%d（抓屏 ")

X(" ms）\n")

X("已保存：%s\n")

X("保存失败：%s\n")

X("已复制到剪贴板\n")

X("复制到剪贴板失败\n")

X("已贴到屏幕\n")

X("贴图失败\n")

X("正在截图中\n")

/* `capture --wait`: how the capture ended */
X("已截取 %d×%d\n")

X("无法开始截图\n")

X("--rect 的格式是 X,Y,宽,高，例如 --rect 0,0,800,600\n")

X("无法读取图片：%s\n")

X("剪贴板里没有图片或文字\n")

/* the same while text is not pinned (G_PIN_TEXT off) */
X("剪贴板里没有图片\n")

X("读取剪贴板失败\n")

X("已贴图 %d×%d\n")

X("sniplite 已退出\n")

X("无法打开首选项\n")

X("不认识的命令：%s（用 sniplite help 查看用法）\n")


/* ---- tray menu ---- */
X("截屏")

X("贴图")

X("显示所有贴图")

X("隐藏所有贴图")

X("关闭所有贴图")

X("首选项...")

X("帮助")

X("检查更新")

X("关于 sniplite")

X("退出")

X("轻量、快速的截图与贴图工具")

X("有热键注册失败，可能已被其他程序（比如 Snipaste）占用：\n\n")

X("\n可以在托盘图标的首选项里换一个。")


/* ---- preferences (settings.c, sniplite.rc) ---- */
X("sniplite 首选项")

X("sniplite 快捷键")

/* the tabs, in the order of PG_* */
X("常规")

X("截屏")

X("控制")

X("更新")

X("关于")

X("开机启动")

X("显示托盘图标")

X("托盘图标已隐藏 打开首选项的方法：\n\t1- 再次运行sniplite.exe\n\t2- 贴图时 右键菜单打开首选项")

X("贴图置顶")

X("剪贴板文字贴图")

X("语言:")

X("自动（%s）")

X("工具栏主题:")

X("跟随系统")

X("浅色")

X("深色")

X("配置文件存储位置")

X("路径:")

X("打开所在文件夹")

X("打开")

X("恢复默认")

X("截屏方式:")

X("极速（DXGI）")

X("省内存（GDI）")

/* the tooltips of the two ways to capture */
X("直接读取显卡画面，常驻约 50 MB 驱动内存。")

X("不占额外内存，多屏高分辨率时会慢一些。")

/* what a capture offers under the mouse, in the order of DETECT_* */
X("自动识别:")

X("窗口和控件")

X("仅窗口")

X("窗口和界面元素")

X("退出截屏时提示")

X("默认保存位置")

X("更改…")

X("文件名格式:")

X("文件名前加上:")

/* what goes there, in the order of Config.app_title */
X("程序名")

X("窗口标题")

X("截图时同时保存文件")

/* the question itself (main.c): its text, its box, its button */
X("确认退出本次截屏？")

X("退出时提示")

X("退出")

X("截屏:")

X("快速截屏:")

X("贴图:")

X("隐藏/显示所有贴图:")

X("识别文字:")

X("复制文字:")

X("单击输入框后按下新的快捷键，Backspace 清除。")

X("全屏程序（如游戏）在前台时让出快捷键")

X("让出快捷键的程序:")

X("管理")

/* the window that lists them, and the one that takes them as text */
X("让出快捷键的程序")

X("新建(&N)")

X("编辑(&E)")

X("浏览(&B)…")

X("删除(&D)")

X("编辑文本(&T)…")

X("程序的文件名，用 | 隔开:")

X("程序 (*.exe)")

X("内置快捷键")

X("确定")

X("当前版本：%s")

X("检查更新")

X("立即更新")

X("自动检查更新")

X("只向 GitHub 查询最新版本号，不上传任何数据。")

X("开源许可：MIT License")

X("按下快捷键")

/* the shortcut list: three groups, then what each row does and its keys */
X("截图")

X("贴图")

X("小技巧")

X("开始截图")

X("全屏截图并保存")

X("选中整个窗口")

X("复制")

X("保存")

X("贴到屏幕")

X("识别文字")

X("长截图")

X("退出")

X("撤销")

X("把剪贴板贴出来")

X("放大缩小")

X("调透明度")

X("关掉")

X("选大一点 / 小一点")

X("挪一个像素")

X("挪十个像素")

X("取颜色")

X("单击")

X("Enter 或 双击")

X("滚轮")

X("Ctrl+滚轮")

X("双击 或 Esc")

X("截图时滚轮")

X("方向键、W A S D")

X("同时按住 Shift")

X("截图时按 C")

X("（未设置）")

/* the update page's status line */
X("正在检查...")

X("检查失败。")

X("有新版本：%s")

X("已是最新版本。")

X("还没有发布的版本。")

X("检查失败，请检查网络。")

X("更新时 sniplite 会重新启动，屏幕上的贴图会关掉。\n要继续吗？")

X("正在下载...")

X("正在下载... %d%%")

X("下载失败，请稍后再试。")

X("正在安装...")

X("安装失败。")

X("无法创建开机启动快捷方式。")

X("无法删除开机启动快捷方式。")


/* ---- uninstall (uninstall.c); the title is also the Start menu shortcut's name ---- */
X("卸载 sniplite")

X("要卸载 sniplite 吗？\n程序、设置和快捷方式都会删除。")

X("sniplite 已卸载。")


/* ---- the comments at the top of sniplite.ini (config.c) ---- */
X("; sniplite 设置（删除本文件即恢复默认）\r\n")

X("; 热键写法：F1、Ctrl+Alt+A、Shift+PrtSc，none 表示不用\r\n")

X("; capture：dxgi 最快，gdi 最省内存\r\n")


/* ---- the capture overlay (ov_*.S) ---- */
/* tool bar tooltips: the tools in the order of the buttons */
X("矩形  Ctrl+1")

X("椭圆  Ctrl+2")

X("直线  Ctrl+3")

X("箭头  Ctrl+4")

X("画笔  Ctrl+5")

X("记号笔  Ctrl+6")

X("马赛克  Ctrl+7")

X("文字  Ctrl+8")

X("序号  Ctrl+9")

X("聚光灯")

X("放大镜")

X("撤销  Ctrl+Z")

X("重做  Ctrl+Y")

X("贴到屏幕  Ctrl+T / F3")

X("保存  Ctrl+S")

X("退出  Esc")

X("复制  Enter / Ctrl+C")

X("识别文字  Ctrl+O")

X("复制文字  Ctrl+Shift+C")

X("长截图  Ctrl+L")

/* in the property bar, but two of the commands (B_FRONT and B_BACK follow B_LONG) */
X("置于顶层")

X("置于底层")

/* the three sizes */
X("细  (滚轮调节)")

X("中  (滚轮调节)")

X("粗  (滚轮调节)")

/* the magnifier's three sizes: its factors, the same in every language */
X("×2")

X("×3")

X("×4")

/* the eight colors in the order of the swatches */
X("红色")

X("橙色")

X("黄色")

X("绿色")

X("蓝色")

X("紫色")

X("黑色")

X("白色")

X("保存失败，请检查路径和权限。")


/* ---- pins (pin.c) ---- */
X("不透明度 %d%%")

X("已复制")

X("已保存")

X("保存失败")

X("复制\tCtrl+C")

X("另存为...\tCtrl+S")

X("恢复原始大小")

X("关闭\tEsc")

X("复制文字")

X("置顶所有贴图")

X("置顶这个贴图")


/* ---- text recognition (ocr.c) ---- */
X("正在识别...")

X("文字已复制")

X("截图已保存")

X("没有识别到文字")

X("还没有安装文字识别模块")

X("识别失败")

X("复制")

X("表格")


/* ---- the long screenshot (scroll.c) ---- */
X("滚动页面，自动拼接")

X("滚得太快了，往回滚一点")

X("已经到最大长度")


/* ---- preferences: the text recognition page (settings.c, ocr_get.c) ---- */
X("文字识别模块：未安装")

X("文字识别模块：已安装（%d MB）")

X("下载并安装")

X("取消")

X("删除模块")

X("下载的文件校验没有通过，请再试一次。")

X("无法写入程序所在的文件夹。")

X("可选模块，下载约 12 MB，装好后占 23 MB。用来识别截图里的文字和表格，全部在本机完成，不联网。\n模型是 PaddleOCR PP-OCRv6，运行库是 ONNX Runtime，从 sniplite 的 GitHub 发布页下载，附带它们的许可证。")


/* ---- the save dialog (image.S); | stands for the separator between filter parts ---- */
X("PNG 图片 (*.png)|*.png|JPEG 图片 (*.jpg)|*.jpg;*.jpeg|BMP 图片 (*.bmp)|*.bmp|")

X("保存截图")


/* ---- more of `capture --wait` (CAP_SEL): here at the end, so the numbers of the rows the capture uses stay ---- */
X("已识别文字\n")

X("长截图已结束\n")

X("截图已取消\n")


/* ---- preferences: opening sniplite for one capture (settings.c) ---- */
X("打开即截图，截完退出")

X("打开 sniplite 就直接截图，截完（贴图也都关掉后）自动退出。\n开机启动的 sniplite 仍然驻留托盘。\n按住 Shift 打开 sniplite 进入首选项。")


X("后缀：")

X("压缩：")


#endif

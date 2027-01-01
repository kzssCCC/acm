# 比赛模板管理与增量打印

在 Linux 或 WSL 的 UTF-8 终端中运行。将解压后的 printkit 目录作为仓库根目录，或把其中的工具文件放到已有仓库根目录，合并 .gitignore。首次运行会给缺少编号的源文件写入 YAML 字段，请先保存编辑中的内容。只处理自己信任的模板。

## 安装和启动

需要 Python 3.10+、PyYAML、Pandoc 3.7、XeLaTeX、pdfinfo、Git 和中文字体。Ubuntu 可用以下命令安装依赖，若系统 Pandoc 版本较早，请使用 Pandoc 3.7。

```bash
sudo apt install python3 python3-yaml git pandoc poppler-utils texlive-xetex texlive-lang-chinese texlive-latex-extra fonts-noto-cjk fonts-dejavu-core
python3 printkit.py
```

将每份模板保存为 src/ 下的一个 .md，允许子目录。优先用 YAML title，省略时取文件名。要让改名后页眉保持一致，请提前写好 title。编号自动分配，复制为新模板时请删除副本的 template-id。图片用相对路径，保存在 src/ 内，建议 PNG、JPEG 或 PDF。支持 Pandoc Markdown、数学公式和围栏代码块，正文关闭原始 HTML 和 TeX。示例文件 src/数据结构/线段树.md 如下。

~~~~markdown
---
title: 线段树
---

区间查询的时间复杂度为 $O(\log n)$。

```cpp
int left(int i) {
    return i * 2;
}
```
~~~~

## 赛前操作

1. 方向键移动，空格勾选，a 全选或取消本栏，r 重新扫描，i 查看错误、版本摘要、PDF 指纹和页数。首次扫描只写编号与编号表。
2. 按 g 生成勾选的整份 PDF。自行打开 pdf/ 中的文件，在打印对话框选择 A4、实际大小和双面翻页方式。每份文件单独开始打印。替换时取出整份旧版。
3. 重新勾选已换好的文件，按 p 核对路径、页数和指纹，按 y 登记。若源码又有更新，仍可确认本机最后生成的那份 PDF，新版继续待打印。重新生成会覆盖同路径 PDF，请先确认手中的版本。
4. 待撤下栏按上次登记的页数取出旧纸，勾选后按 d 和 y。磁盘文件自行处理。按 m 查看已确认模板，可按需重建缺失 PDF 或使用新版排版。
5. 按 s 将 src/ 全部变更、ids.json 和 printed.json 提交并推送到 origin 当前分支。需要预先配置 Git 身份、远端和凭据。推送包含当前分支已有的本地提交。失败时检查 Git 提示，解决后重试。按 q 退出。

新仓库首次需自行提交工具和排版文件。已有仓库请先拉取最新记录。多台电脑按顺序同步，避免同时分配相同编号。编号冲突时先核实哪份是原件，去掉新副本的编号再刷新。请保留 src/.gitkeep，避免全部撤下后克隆时丢失空目录。

## 记录和验证

printed.json 保存已确认的编号、标题、内容摘要、PDF 指纹、路径和页数。ids.json 保留历史编号。pdf/ 与 .print-cache/ 仅供本机使用。扫描按 Pandoc 正文结构、标题及图片字节比较，保留图片显示属性和代码缩进。修改 layout.tex 不触发全量换印。缺图、编译错误或 PDF 指纹不符时请查看详情并重新生成。

可运行 `python3 printkit.py list` 查看 JSON 清单，或运行 `python3 printkit.py build 001 002` 按编号生成。确认只在交互菜单中进行。

运行 `python3 verify.py` 可在临时目录复测，需额外安装 python3-pil。测试使用本地临时 Git 远端和模拟确认。实机双面打印时请检查页边、长行换行、中文、公式、图片和每份首页。

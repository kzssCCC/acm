"""比赛散页管理。所有路径相对于脚本所在仓库。"""
import argparse
import curses
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile
import unicodedata
from urllib.parse import unquote
import yaml

ROOT = Path(__file__).resolve().parent
os.chdir(ROOT)
SRC = Path("src")
IMAGES = Path("images")
CACHE = Path(".print-cache")
BOOK = Path("printed.json")
IDS = Path("ids.json")
FIELD = "template-id"


def run(*args, data=None, cwd=None):
    p = subprocess.run(args, input=data, cwd=cwd, capture_output=True)
    if p.returncode:
        raise RuntimeError((p.stderr or p.stdout).decode(errors="replace")[-1400:])
    return p.stdout


def read(path):
    return json.loads(path.read_text()) if path.exists() else {}


def save(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        f.write(data)
    tmp = Path(f.name)
    if path.exists():
        tmp.chmod(path.stat().st_mode & 0o777)
    tmp.replace(path)


def write(path, obj):
    save(path, (json.dumps(obj, ensure_ascii=False, indent=2, sort_keys=True) + "\n").encode())


def digest(data):
    return hashlib.sha256(data).hexdigest()


def inspect_source(path):
    raw = path.read_bytes()
    source = raw.decode("utf-8-sig")
    head = re.match(r"^---[ \t]*\r?\n(.*?)(?:^---|^\.\.\.)[ \t]*\r?$", source, re.M | re.S)
    if not head:
        return None, raw, 0
    meta = yaml.compose(head[1], Loader=yaml.SafeLoader)
    fields = [] if meta is None else [v.value for k, v in meta.value if k.value == FIELD]
    if fields and (len(fields) != 1 or not re.fullmatch('[0-9]+', str(fields[0]))):
        raise ValueError(f"{path} 编号无效")
    return int(fields[0]) if fields else None, raw, head.start(1)


def identify(book):
    if not SRC.is_dir():
        raise ValueError("缺少 src/，停止扫描")
    paths = []
    for base, dirs, files in os.walk(SRC, onerror=throw):
        for name in dirs + files:
            path = Path(base, name)
            if path.is_symlink():
                raise ValueError(f"请移除符号链接 {path}")
            if name.endswith(".md") and name in files:
                paths.append(path)
    used = set(read(IDS).get("issued", [])) | set(book)
    found = {}
    missing = []
    for path in sorted(paths):
        number, raw, pos = inspect_source(path)
        if number is None:
            missing.append((path, raw, pos))
            continue
        key = f"{number:03}"
        if key in found:
            raise ValueError(f"编号冲突 {key}  {found[key]} 与 {path}")
        found[key] = path
        used.add(key)
    number = max(map(int, used), default=0)
    for path, raw, pos in missing:
        number += 1
        key = f"{number:03}"
        nl = "\r\n" if b"\r\n" in raw else "\n"
        line = f'{FIELD}: "{key}"{nl}'
        source = raw.decode("utf-8-sig")
        prefix = raw[:len(raw)-len(source.encode())]
        updated = source[:pos] + line + source[pos:] if pos else f"---{nl}{line}---{nl}{nl}{source}"
        if path.read_bytes() != raw:
            raise ValueError(f"{path} 扫描时发生变化，请刷新")
        save(path, prefix + updated.encode())
        found[key] = path
        used.add(key)
    if used and sorted(used) != read(IDS).get("issued"):
        write(IDS, {"issued": sorted(used)})
    return found


def throw(error):
    raise error


def nodes(obj):
    if isinstance(obj, dict):
        yield obj
        for val in obj.values():
            yield from nodes(val)
    elif isinstance(obj, list):
        for val in obj:
            yield from nodes(val)


def parse(path, key, folder=None):
    number, raw, _ = inspect_source(path)
    if number != int(key):
        raise ValueError(f"{path} 编号变化，请刷新")
    doc = json.loads(run("pandoc", "-f", "markdown-raw_tex-raw_html", "-t", "json",
                         data=raw))
    title = path.stem
    if "title" in doc["meta"]:
        single = dict(doc, blocks=[])
        meta = doc["meta"]["title"]
        if meta["t"] == "MetaInlines":
            single["blocks"] = [dict(t="Plain", c=meta["c"])]
        elif meta["t"] == "MetaBlocks":
            single["blocks"] = meta["c"]
        else:
            raise ValueError("请使用文本标题")
        title = " ".join(run("pandoc","-f","json","-t","plain","--wrap=none",
                             data=json.dumps(single).encode()).decode().split())
    if not title:
        title = path.stem
    doc["meta"] = {}
    resources = []
    for node in nodes(doc["blocks"]):
        if node.get("t") != "Image":
            continue
        target = node["c"][2]
        name = unquote(target[0])
        if re.match(r"^(?:[a-zA-Z][\w+.-]*:|/)", name):
            raise ValueError(f"请改用本地相对图片路径 {name}")
        image = path.parent / name
        if not any(image.resolve().is_relative_to(root.resolve())
                   for root in (SRC, IMAGES) if not root.is_symlink()):
            raise ValueError(f"图片必须位于 src/ 或 images/ 内 {image}")
        content = image.read_bytes()
        token = digest(content)
        target[0] = token
        resources.append((target, image.suffix.lower(), content))
    version = digest(json.dumps([title, doc["blocks"]], sort_keys=True).encode())
    if folder:
        for target, suffix, content in resources:
            target[0] += suffix
            (folder / target[0]).write_bytes(content)
    return dict(id=key, title=title, version=version,
                path=str(Path("pdf") / path.relative_to(SRC).with_suffix(".pdf"))), doc


def build(path, key):
    CACHE.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=CACHE) as temp:
        folder = Path(temp).resolve()
        record, doc = parse(path, key, folder)
        body = run("pandoc", "-f", "json", "-t", "latex", "--no-highlight",
                   data=json.dumps(doc).encode()).decode()
        title_node = dict(t="Str", c=record["title"])
        title_doc = dict(doc, blocks=[dict(t="Plain", c=[title_node])])
        header = run("pandoc", "-f", "json", "-t", "latex",
                     data=json.dumps(title_doc).encode()).decode().strip()
        tex = Path("layout.tex").read_text().replace("BODY", body).replace("HEADER", header+" · "+key,1)
        (folder/"main.tex").write_text(tex)
        for _ in range(2):
            log = run("xelatex", "-no-shell-escape", "-halt-on-error", "-interaction=nonstopmode",
                "-file-line-error", "main.tex", cwd=folder)
        warnings = [line for line in log.decode(errors="replace").splitlines()
                    if "Missing character:" in line or r"Overfull \hbox" in line]
        if warnings:
            raise ValueError("请检查字体或超宽内容 " + " ".join(warnings[:3]))
        pdf = folder/"main.pdf"
        info = run("pdfinfo", pdf).decode()
        record["pages"] = int(re.search(r"Pages:\s+(\d+)", info)[1])
        if not record["pages"]:
            raise ValueError("没有可打印正文")
        record["sha256"] = digest(pdf.read_bytes())
        dest = Path(record["path"])
        dest.parent.mkdir(parents=True, exist_ok=True)
        pdf.replace(dest)
        return record


def scan():
    book = read(BOOK)
    found = identify(book)
    rows = []
    for key, path in sorted(found.items()):
        old = book.get(key)
        cached = read(CACHE / (key+".json"))
        row = dict(id=key, source=str(path), old=old, status="需生成", ready=None,
                   title=path.stem, path=str(Path("pdf") / path.relative_to(SRC).with_suffix(".pdf")))
        try:
            current, _ = parse(path, key)
            row.update(current)
            if cached.get("error") and cached.get("version") == current["version"]:
                row.update(status="生成失败", error=cached["error"])
            elif cached and not cached.get("error"):
                pdf = Path(cached["path"])
                if pdf.is_file() and digest(pdf.read_bytes()) == cached["sha256"]:
                    row["ready"] = cached
                    if cached["version"] == current["version"] and cached["path"] == current["path"]:
                        row["status"] = "可打印"
        except Exception as e:
            row.update(status="生成失败", error=str(e))
        row["pending"] = not old or old["version"] != row.get("version")
        rows.append(row)
    return rows, [v for k,v in book.items() if k not in found]


def operate(action, selected, snapshot):
    rows, removed = scan()
    previous = {r["id"]:r for group in snapshot for r in group}
    group = removed if action == "remove" else rows
    chosen = [r for r in group if r["id"] in selected]
    if not chosen or len(chosen) != len(selected):
        raise ValueError("请选择同一栏中的有效项目")
    book = read(BOOK)
    messages = []
    for row in chosen:
        key = row["id"]
        if action == "build":
            if previous[key].get("source") != row["source"]:
                raise ValueError("源文件位置变化，请刷新")
            try:
                result = build(Path(row["source"]), key)
                messages.append(f"{key} 已生成 {result['pages']} 页")
            except Exception as e:
                result = dict(error=str(e), version=row.get("version"))
                messages.append(f"{key} 生成失败 {e}")
            write(CACHE / (key+".json"), result)
        elif action == "remove":
            if previous.get(key) != row:
                raise ValueError("撤下清单变化，请刷新")
            del book[key]
        else:
            ready = row["ready"]
            if not ready or ready != previous[key].get("ready") or row["old"] != previous[key]["old"]:
                raise ValueError(f"{key} PDF 不可用或版本变化，请刷新")
            book[key] = ready
    if action != "build":
        write(BOOK, book)
        return "已更新纸质记录，请同步 Git"
    return "\n".join(messages)


def sync():
    paths = ["src", "images", "ids.json", "printed.json"]
    scan()
    paths = [p for p in paths if Path(p).exists() or run("git","ls-files","--",p)]
    if not paths:
        raise ValueError("没有可同步的模板或记录")
    run("git","add","-A","--",*paths)
    if run("git","diff","--cached","--name-only","--",*paths):
        run("git","commit","--only","-m","更新比赛模板与纸质版本","--",*paths)
    run("git","push","-u","origin","HEAD")
    return "已推送"


def label(r):
    if "source" not in r:
        return f"撤下 {r['id']} {r['title']} 旧版 {r['pages']} 页 {r['path']}"
    old = r["old"]
    kind = ("替换" if old else "新增") if r["pending"] else "已确认"
    reminder = f" 换下旧版 {old['pages']} 页" if old and r["pending"] else ""
    return f"{kind} {r['id']} {r['title']} {r['status']} {r['path']}{reminder}"


def wrap(line, width):
    buf = ""
    size = 0
    for char in line.expandtabs():
        n = 2 if unicodedata.east_asian_width(char) in "WFA" else 1
        if size + n > width:
            yield buf
            buf, size = "", 0
        buf += char
        size += n
    yield buf


def menu(win):
    curses.curs_set(0)
    selected = set()
    cursor = 0
    show = False
    message = ""
    snapshot = None

    def draw(lines, offset=0):
        win.erase()
        h,w = win.getmaxyx()
        for i,(s,attr) in enumerate(lines[offset:offset+h]):
            win.addstr(i,0,next(wrap(s,w-1)),attr)
        win.refresh()

    def detail(msg, ask=False):
        offset = 0
        while True:
            h,w = win.getmaxyx()
            lines = [(s,0) for line in msg.splitlines() for s in wrap(line,w-1)]
            hint = "↑↓ 滚动   Y 确认 / 其他键取消" if ask else "↑↓ 滚动   其他键返回"
            draw([(hint,curses.A_REVERSE)] + lines[offset:])
            key = win.getch()
            if key == curses.KEY_DOWN:
                offset = min(max(0,len(lines)-h+1),offset+1)
            elif key == curses.KEY_UP:
                offset = max(0,offset-1)
            else:
                return key in (89,121)

    while True:
        if snapshot is None:
            try:
                snapshot = scan()
            except Exception as e:
                detail(f"扫描失败，暂停所有操作。检查后按任意键重试，返回后可按 q 退出。\n{e}")
                draw([("扫描失败  q 退出 / 其他键重试",0)])
                if win.getch() == 113:
                    return
                continue
        rows, removed = snapshot
        groups = [("待打印",[r for r in rows if r["pending"]]),("待撤下",removed)]
        if show:
            groups.append(("已确认 · 可重新生成或换印",[r for r in rows if not r["pending"]]))
        items = [r for _,group in groups for r in group]
        cursor = min(cursor,max(0,len(items)-1))
        lines = []
        focus = index = 0
        for title, group in groups:
            lines.append((f"{title}（{len(group)} 份）",curses.A_BOLD))
            for row in group:
                if index == cursor:
                    focus = len(lines)
                mark = "[x] " if row["id"] in selected else "[ ] "
                lines.append((mark+label(row),curses.A_REVERSE if index == cursor else 0))
                index += 1
        h,w = win.getmaxyx()
        top = max(0,focus-h+6)
        draw([("比赛模板   ↑↓ 移动  空格勾选  a 全选本栏  i 详情  r 刷新  q 退出",curses.A_BOLD),
              ("g 生成所选 PDF   p 确认已打印   d 确认已撤下",0),
              ("m 显示/隐藏已确认   s 提交并推送 Git",0),
              (message,0)] + lines[top:])
        k = win.getch()
        if k == 113:
            return
        if k in (curses.KEY_UP,curses.KEY_DOWN):
            cursor = max(0,cursor+(1 if k == curses.KEY_DOWN else -1))
        elif k in (109,114):
            if k == 109:
                show = not show
            selected.clear()
            snapshot = None
        elif k == 115:
            if detail("提交 src/ 和 images/ 全部改动、编号表和纸质记录，并将当前分支推送至 origin？",True):
                try:
                    message = sync()
                except Exception as e:
                    detail(str(e))
                snapshot = None
        elif items:
            row = items[cursor]
            if k == 32:
                selected.symmetric_difference_update([row["id"]])
            elif k == 97:
                for _, group in groups:
                    if row in group:
                        keys = {i["id"] for i in group}
                        selected = set() if selected == keys else keys
            elif k == 105:
                detail(label(row)+"\n"+row.get("error","")+"\n"+json.dumps(row,ensure_ascii=False,indent=2))
            elif k in (103,112,100):
                action = {103:"build",112:"confirm",100:"remove"}[k]
                chosen = [r for r in items if r["id"] in selected]
                if not chosen:
                    message = "请先按空格勾选"
                    continue
                if action == "confirm":
                    if any(not r.get("ready") for r in chosen):
                        detail("选项中有不可用的 PDF，请先生成或取消勾选。")
                        continue
                    preview = ["确认已打印并换好以下版本？"]
                    for r in chosen:
                        v = r["ready"]
                        note = "【源码已变，确认后仍需替换】" if v["version"] != r["version"] else ""
                        preview.append(f"{v['id']} {v['title']} {v['pages']} 页 {v['path']} PDF指纹 {v['sha256'][:12]} {note}")
                    if not detail("\n".join(preview),True):
                        continue
                if action == "remove" and not detail("已取出以下纸页？\n"+"\n".join(map(label,chosen)),True):
                    continue
                if action == "build" and any(r.get("ready") for r in chosen):
                    if not detail("将覆盖所选模板现有 PDF。若已打印，请先确认对应版本。继续生成？", True):
                        continue
                draw([("正在处理，请稍候…",0)])
                try:
                    message = operate(action,selected,snapshot)
                    if action == "build":
                        detail(message)
                        message = "生成处理完毕，按 i 查看详情"
                except Exception as e:
                    detail(str(e))
                selected.clear()
                snapshot = None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("action",nargs="?",choices=["list","build","sync","menu"],default="menu")
    parser.add_argument("ids",nargs="*")
    args = parser.parse_args()
    CACHE.mkdir(exist_ok=True)
    import fcntl
    with (CACHE/"lock").open("w") as lock:
        fcntl.flock(lock,fcntl.LOCK_EX | fcntl.LOCK_NB)
        if args.action == "menu":
            curses.wrapper(menu)
        elif args.action == "sync":
            print(sync())
        elif args.action == "build":
            print(operate("build",set(args.ids),scan()))
        else:
            print(json.dumps(scan(),ensure_ascii=False,indent=2))


if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        raise SystemExit(str(error))

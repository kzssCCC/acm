from pathlib import Path
import sys, shutil, subprocess, os
from PIL import Image
base=Path(__file__).resolve().parent
import tempfile
sandbox = tempfile.TemporaryDirectory()
area = Path(sandbox.name)
repo=area/'case'
repo.mkdir()
(repo/"src").mkdir()
for name in ["printkit.py", "layout.tex", ".gitignore"]:
    shutil.copy2(base/name, repo/name)
sys.path.insert(0,str(repo))
import printkit as t
def git(*args):
    return t.run("git",*args)
git("init","-b","main")
git("config","user.name","Tester")
git("config","user.email","test@example.org")
remote=area/'remote.git'
git("init","--bare","-b","main",remote)
git("remote","add","origin",remote)
git("add",".")
git("commit","-m","initial")
a=Path("src/A.md")
b=Path("src/B.md")
img=Path('src/tree.png')
Image.new("RGB",(320,100),"green").save(img)
s='---\ntitle: 线段树\ntags: [a,b]\n---\n中文 **示例** $x^2$\n\n![树](tree.png){width=40%}\n\n~~~cpp\n'+'    int example = 123; // '+ 'abc'*45+'\n'+'    int value;\n'*80+'~~~\n'
a.write_text(s)
b.write_text(s.replace('线段树','最短路'))
def counts(n,m=0):
    rows,removed=t.scan()
    assert sum(r['pending'] for r in rows)==n and len(removed)==m,rows
    return rows
def op(action,*ids):
    msg=t.operate(action,set(ids),t.scan())
    print(msg.splitlines()[0][:65],flush=True)
    return msg
A,B='001','002'
assert [r['id'] for r in counts(2)]==[A,B]
assert not Path('pdf').exists() and not t.read(t.BOOK)
op('build',A)
assert counts(2)[0]['status']=='可打印' and not Path("pdf/B.pdf").exists()
op('confirm',A)
counts(1)
op('build',B)
op('confirm',B)
counts(0)
t.sync()
git("clone",remote,area/'clone')
import json
assert all(not r['pending'] for r in json.loads(subprocess.check_output(['python3',str(area/'clone/printkit.py'),'list']))[0])
original=a.read_text()
a.write_text(original.replace('**示例**','__示例__'))
counts(0)
a.rename('src/C.md')
counts(0)
Path('src/C.md').rename(a)
img.rename('src/new.png')
for p in (a,b): p.write_text(p.read_text().replace('tree.png','new.png'))
counts(0)
img=Path('src/new.png')
data=img.read_bytes()
Image.new('RGB',(320,100),'blue').save(img)
counts(2)
img.unlink()
assert all(r['status']=='生成失败' and not r['ready'] for r in counts(2))
img.write_bytes(data)
counts(0)
original=a.read_text()
a.write_text(original+'\n第二版')
counts(1)
op('build',A)
v2=counts(1)[0]['version']
a.write_text(original+'\n第三版')
op('confirm',A)
assert counts(1)[0]['old']['version']==v2
op('build',A)
op('confirm',A)
counts(0)
a.write_text(original+'\n$\\badcommandxyz$')
assert '生成失败' in op('build',A)
assert not counts(1)[0]['ready']
a.write_text(original+'\n第三版')
counts(0)
b.unlink()
Path('pdf/B.pdf').unlink()
counts(0,1)
op('remove',B)
counts(0)
Path('pdf/A.pdf').unlink()
assert counts(0)[0]['status']=='需生成'
b.write_text(a.read_text())
try:
    t.scan()
except ValueError as error:
    assert "编号冲突" in str(error)
else:
    raise AssertionError("未检测到重复编号")
assert A in t.read(t.BOOK)
os.chdir(base)
sandbox.cleanup()
print("PASS")

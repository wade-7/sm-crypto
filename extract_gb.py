# 临时脚本：提取 GB/T 32905-2016 PDF 文本，核对章节编号
import re
import traceback
import pypdf

LOG = r"C:\Users\27300\Desktop\sm-crypto\gb_text.txt"

try:
    r = pypdf.PdfReader(r"C:\Users\27300\Desktop\sm-crypto\GB_T_32905_2016 .pdf")
    n = len(r.pages)
    full = ""
    for p in r.pages:
        t = p.extract_text()
        full += (t if t else "") + "\n"

    with open(LOG, "w", encoding="utf-8") as f:
        f.write(f"PAGES: {n}\n")
        f.write(full)

    # 找章节标题
    for kw in ["概述", "消息填充", "消息扩展", "压缩函数", "迭代", "附录", "测试"]:
        hit = False
        for m in re.finditer(kw, full):
            line_start = full.rfind("\n", 0, m.start())
            line_end = full.find("\n", m.end())
            line = full[line_start + 1 : line_end].strip()
            if re.match(r"^\s*\d", line) or not hit:
                with open(LOG, "a", encoding="utf-8") as f:
                    f.write(f"KW {kw} -> {line[:70]}\n")
                hit = True
                break
    print("DONE")
except Exception as e:
    with open(LOG, "w", encoding="utf-8") as f:
        f.write("ERROR: " + repr(e) + "\n" + traceback.format_exc())
    print("ERROR:", e)

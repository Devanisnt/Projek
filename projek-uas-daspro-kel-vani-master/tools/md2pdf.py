"""Konversi markdown dokumen docs/ menjadi PDF Times New Roman 12 (isi) / 14 (judul).

Dipakai sekali pakai: python tools/md2pdf.py docs/PRD.md docs/PRD.pdf
"""

import re
import sys
from xml.sax.saxutils import escape

from reportlab.lib import colors
from reportlab.lib.enums import TA_JUSTIFY
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.units import cm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import (BaseDocTemplate, Frame, PageTemplate, Paragraph,
                                Preformatted, Spacer, Table, TableStyle)

FONT_DIR = "C:/Windows/Fonts/"
pdfmetrics.registerFont(TTFont("TimesID", FONT_DIR + "times.ttf"))
pdfmetrics.registerFont(TTFont("TimesID-Bold", FONT_DIR + "timesbd.ttf"))
pdfmetrics.registerFont(TTFont("TimesID-Italic", FONT_DIR + "timesi.ttf"))
pdfmetrics.registerFont(TTFont("TimesID-BoldItalic", FONT_DIR + "timesbi.ttf"))
pdfmetrics.registerFontFamily("TimesID", normal="TimesID", bold="TimesID-Bold",
                              italic="TimesID-Italic", boldItalic="TimesID-BoldItalic")
pdfmetrics.registerFont(TTFont("MonoID", FONT_DIR + "consola.ttf"))
pdfmetrics.registerFont(TTFont("MonoID-Bold", FONT_DIR + "consolab.ttf"))

BODY_SIZE = 12
HEAD_SIZE = 14

S = {
    "body": ParagraphStyle("body", fontName="TimesID", fontSize=BODY_SIZE, leading=BODY_SIZE * 1.5,
                           alignment=TA_JUSTIFY, spaceAfter=6),
    "h1": ParagraphStyle("h1", fontName="TimesID-Bold", fontSize=HEAD_SIZE, leading=HEAD_SIZE * 1.4,
                         spaceBefore=6, spaceAfter=10),
    "h2": ParagraphStyle("h2", fontName="TimesID-Bold", fontSize=HEAD_SIZE, leading=HEAD_SIZE * 1.4,
                         spaceBefore=12, spaceAfter=6, keepWithNext=1),
    "h3": ParagraphStyle("h3", fontName="TimesID-Bold", fontSize=BODY_SIZE, leading=BODY_SIZE * 1.4,
                         spaceBefore=10, spaceAfter=4, keepWithNext=1),
    "li": ParagraphStyle("li", parent=None, fontName="TimesID", fontSize=BODY_SIZE,
                         leading=BODY_SIZE * 1.5, leftIndent=1.0 * cm, bulletIndent=0.3 * cm,
                         bulletFontName="TimesID", bulletFontSize=BODY_SIZE,
                         spaceAfter=3, alignment=TA_JUSTIFY),
    "cell": ParagraphStyle("cell", fontName="TimesID", fontSize=BODY_SIZE,
                           leading=BODY_SIZE * 1.25),
    "cellhead": ParagraphStyle("cellhead", fontName="TimesID-Bold", fontSize=BODY_SIZE,
                               leading=BODY_SIZE * 1.25),
    "code": ParagraphStyle("code", fontName="MonoID", fontSize=BODY_SIZE - 3,
                           leading=(BODY_SIZE - 3) * 1.25, leftIndent=0.4 * cm,
                           spaceBefore=4, spaceAfter=8),
}


def inline(text):
    """Ubah markup inline markdown menjadi markup Paragraph reportlab."""
    slots = []

    def stash(html):
        slots.append(html)
        return "\x00%d\x00" % (len(slots) - 1)

    text = re.sub(r"`([^`]+)`",
                  lambda m: stash('<font name="MonoID" size="%d">%s</font>'
                                  % (BODY_SIZE, escape(m.group(1)))), text)
    text = re.sub(r"\*\*([^*]+)\*\*",
                  lambda m: stash("<b>%s</b>" % escape(m.group(1))), text)
    text = re.sub(r"(?<!\*)\*([^*]+)\*(?!\*)",
                  lambda m: stash("<i>%s</i>" % escape(m.group(1))), text)
    text = re.sub(r"\[([^\]]+)\]\(([^)]+)\)",
                  lambda m: stash('%s <font size="%d">(%s)</font>'
                                  % (escape(m.group(1)), BODY_SIZE - 3, escape(m.group(2)))), text)
    text = escape(text)
    return re.sub(r"\x00(\d+)\x00", lambda m: slots[int(m.group(1))], text)


def table_blocks(lines):
    """Baris tabel pipa menjadi Table reportlab."""
    rows = [[c.strip() for c in ln.strip().strip("|").split("|")] for ln in lines]
    head, data = rows[0], rows[1:]
    if data and all(re.fullmatch(r":?-{2,}:?", c) for c in data[0]):
        data = data[1:]
    ncol = len(head)
    body = [[Paragraph(inline(c), S["cellhead"]) for c in head]]
    for row in data:
        row = (row + [""] * ncol)[:ncol]
        body.append([Paragraph(inline(c), S["cell"]) for c in row])
    width = (A4[0] - 4 * cm) / ncol
    t = Table(body, colWidths=[width] * ncol, repeatRows=1)
    t.setStyle(TableStyle([
        ("GRID", (0, 0), (-1, -1), 0.5, colors.HexColor("#555555")),
        ("BACKGROUND", (0, 0), (-1, 0), colors.HexColor("#eeeeee")),
        ("VALIGN", (0, 0), (-1, -1), "TOP"),
        ("LEFTPADDING", (0, 0), (-1, -1), 4),
        ("RIGHTPADDING", (0, 0), (-1, -1), 4),
    ]))
    return t


def convert(src, dst):
    lines = open(src, encoding="utf-8").read().splitlines()
    story, i = [], 0
    while i < len(lines):
        line = lines[i]
        raw = line.rstrip()

        if raw.startswith("```"):
            buf, i = [], i + 1
            while i < len(lines) and not lines[i].startswith("```"):
                buf.append(lines[i].replace("\t", "    "))
                i += 1
            i += 1
            story.append(Preformatted("\n".join(buf), S["code"]))
            story.append(Spacer(1, 6))
            continue

        if raw.startswith("|"):
            buf = []
            while i < len(lines) and lines[i].startswith("|"):
                buf.append(lines[i])
                i += 1
            story.append(table_blocks(buf))
            story.append(Spacer(1, 8))
            continue

        m = re.match(r"^(#{1,6})\s+(.*)$", raw)
        if m:
            level = len(m.group(1))
            style = "h1" if level == 1 else "h2" if level == 2 else "h3"
            story.append(Paragraph(inline(m.group(2)), S[style]))
            i += 1
            continue

        if raw.strip() in ("", "---"):
            i += 1
            continue

        m = re.match(r"^\s*[-*]\s+(.*)$", raw)
        if m:
            buf = []
            while i < len(lines) and (re.match(r"^\s*[-*]\s+", lines[i]) or lines[i].startswith("  ")):
                cur = lines[i]
                sub = re.match(r"^\s*[-*]\s+(.*)$", cur)
                if sub:
                    buf.append(sub.group(1).strip())
                elif buf:
                    buf[-1] += " " + cur.strip()
                i += 1
            for item in buf:
                item = item.replace("[ ]", "[   ]") if item.startswith("[ ]") else item
                story.append(Paragraph(inline(item), S["li"], bulletText="\u2022"))
            continue

        m = re.match(r"^\s*(\d+)\.\s+(.*)$", raw)
        if m:
            buf = []
            while i < len(lines) and re.match(r"^\s*\d+\.\s+", lines[i]):
                buf.append(re.match(r"^\s*\d+\.\s+(.*)$", lines[i]).group(1).strip())
                i += 1
                while i < len(lines) and lines[i].startswith("   ") and lines[i].strip():
                    buf[-1] += " " + lines[i].strip()
                    i += 1
            for n, item in enumerate(buf, 1):
                story.append(Paragraph(inline(item), S["li"], bulletText="%d." % n))
            continue

        para = [raw.strip()]
        i += 1
        while i < len(lines) and lines[i].strip() and not re.match(r"^(#{1,6}\s|```|\||\s*[-*]\s|\s*\d+\.\s|>)", lines[i]):
            para.append(lines[i].strip())
            i += 1
        story.append(Paragraph(inline(" ".join(para)), S["body"]))

    doc = BaseDocTemplate(dst, pagesize=A4, title=src.split("/")[-1],
                          leftMargin=2 * cm, rightMargin=2 * cm,
                          topMargin=2 * cm, bottomMargin=2 * cm)
    frame = Frame(doc.leftMargin, doc.bottomMargin, doc.width, doc.height, id="normal")

    def footer(canvas, doc_):
        canvas.setFont("TimesID", 10)
        canvas.drawCentredString(A4[0] / 2, 1.2 * cm, "halaman %d" % doc_.page)

    doc.addPageTemplates([PageTemplate(id="all", frames=[frame], onPage=footer)])
    doc.build(story)
    print(dst)


if __name__ == "__main__":
    convert(sys.argv[1], sys.argv[2])

#!/usr/bin/env python3
"""Build the Easy and Medium interview print editions from the parent collection."""
from collections import Counter
from dataclasses import replace
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / 'tools'))

from reportlab.lib.pagesizes import A4
from reportlab.pdfgen import canvas
from docx import Document
import build_array_string_print as base
from build_print_editions import OUTPUT_NAMES

# Differences found by comparing the original collection against LeetCode's catalog.
DIFFICULTY = {
    67: 'Medium', 222: 'Medium', 235: 'Medium', 253: 'Medium',
    316: 'Medium', 669: 'Medium', 786: 'Medium', 2642: 'Hard',
}
OVERRIDES = HERE / 'interview_solutions.cpp'
SUPPLEMENT = HERE / 'supplemental_problems.md'
ADDITIONS = [
    [724, 167, 680, 643],
    [771, 1282],
    [1290, 1836, 2046],
    [844, 1475, 1598, 682, 1441, 1381, 1673, 1003],
    [1302, 515, 1161],
    [863, 997, 463, 1976, 1334, 1462],
    [374, 744, 1608, 2389, 1385, 1283, 1060, 1539, 2529],
    [113, 257, 401, 291, 254, 320, 267, 1087, 1774, 2002, 247, 2212],
    [509, 1137, 119, 264, 787, 1696, 790, 2140, 1043],
    [1405, 1005, 1717, 1024],
    [786, 1090, 1405, 1705, 1845, 2530, 3275, 3264, 1801, 2406, 1786, 1976, 2054, 1337],
    [405],
]
SUMMARY = 'PRINT_VALIDATION_SUMMARY.json'

# Give Word room for its page-break paragraph and minor font metric differences.
base.PAGE_SAFETY = 9
base.PROBLEM_GAP = 8


def read_overrides():
    pieces = re.split(r'^// LC (\d+)[ \t]*$', OVERRIDES.read_text(), flags=re.M)
    pairs = list(zip(pieces[1::2], pieces[2::2]))
    overrides = {int(number): code.strip() for number, code in pairs}
    assert len(overrides) == len(pairs)
    overrides[117] = overrides[116]
    return overrides


def read_supplement():
    heading = r'^## LC (\d+) — ([^\n]+) \((Easy|Medium)\)\n'
    sections = re.split(heading, SUPPLEMENT.read_text(), flags=re.M)[1:]
    supplemental = {}
    for i in range(0, len(sections), 4):
        number, title, difficulty, text = sections[i:i + 4]
        number = int(number)
        assert number not in supplemental
        description = text.split('### Problem description\n\n')[1].split('\n\n')[0]
        limits = text.split('### Constraints\n\n')[1].split('\n\n')[0]
        constraints = '; '.join(line.removeprefix('- ') for line in limits.splitlines())
        code = re.search(r'```cpp\n(.*?)\n```', text, re.S)[1]
        supplemental[number] = base.Problem(0, number, title, description,
                                            constraints, code, difficulty)
    assert supplemental
    return supplemental


def render_pdf(path, pages, width, category, count):
    pdf = canvas.Canvas(str(path), pagesize=A4, pageCompression=1)
    pdf.setTitle(category + ' — C++20 interview print edition')
    pdf.setAuthor('HZL LeetCode study collection; adapted from Doocs contributors')
    pdf.setSubject(f'{count} Easy and Medium problems with solutions')
    pdf.setKeywords('Doocs LeetCode; https://github.com/doocs/leetcode; CC BY-SA 4.0')
    for columns in pages:
        for column, lines in enumerate(columns):
            x = base.MARGIN + column * (width + base.GUTTER)
            y = A4[1] - base.TOP
            for line in lines:
                if line.kind == 'title':
                    pdf.setFillColorRGB(.92, .92, .92)
                    pdf.rect(x, y - line.leading + 1, width, line.leading, stroke=0, fill=1)
                if line.kind != 'gap':
                    font = {'title': 'Bold', 'code': 'Code'}.get(line.kind, 'Body')
                    pdf.setFillColorRGB(0, 0, 0)
                    pdf.setFont(font, line.size)
                    pdf.drawString(x, y - line.size, line.text)
                y -= line.leading
        pdf.showPage()
    pdf.save()


def validate(pdf, docx, problems, pages, width):
    placements = {}
    document = Document(docx)
    assert len(document.tables) == len(pages)
    section = document.sections[0]
    assert abs(section.page_width.pt - A4[0]) < 0.05
    assert abs(section.page_height.pt - A4[1]) < 0.05
    for page_index, (page, table) in enumerate(zip(pages, document.tables), 1):
        assert len(table.rows) == 1 and len(table.columns) == 3
        assert table.rows[0]._tr.xpath('./w:trPr/w:cantSplit')
        for column_index, lines in enumerate(page, 1):
            cell = table.cell(0, (column_index - 1) * 2)
            actual = [p.text for p in cell.paragraphs]
            assert actual == ([line.text or ' ' for line in lines] or [''])
            for paragraph, line in zip(cell.paragraphs, lines):
                assert paragraph.runs[0].font.size.pt == line.size
                if line.kind != 'gap':
                    location = (page_index, column_index)
                    assert placements.setdefault(line.problem, location) == location
    assert set(placements) == {p.number for p in problems}
    assert len(document.element.xpath('.//w:br[@w:type="page"]')) == len(pages) - 1

    ns = {'h': 'http://www.w3.org/1999/xhtml'}
    raw = subprocess.check_output(['pdftotext', '-raw', str(pdf), '-'], text=True)
    assert raw.count('Problem:') == raw.count('Constraints:') == len(problems)
    assert len(re.findall(r'\((?:Easy|Medium)\)', raw)) == len(problems)
    assert '(Hard)' not in raw
    rendered = subprocess.check_output(['pdftotext', '-bbox', str(pdf), '-'])
    pdf_pages = ET.fromstring(rendered).findall('.//h:page', ns)
    assert len(pdf_pages) == len(pages)
    words = 0
    for page, columns in zip(pdf_pages, pages):
        assert abs(float(page.attrib['width']) - A4[0]) < 0.05
        assert abs(float(page.attrib['height']) - A4[1]) < 0.05
        expected_by_column = [
            [word for line in lines if line.kind != 'gap' for word in line.text.split()]
            for lines in columns
        ]
        actual_by_column = [[], []]
        for word in page.findall('.//h:word', ns):
            x1, y1, x2, y2 = (float(word.attrib[k]) for k in ('xMin', 'yMin', 'xMax', 'yMax'))
            column = int(x1 > A4[0] / 2)
            left = base.MARGIN + column * (width + base.GUTTER)
            assert left - .25 <= x1 < x2 <= left + width, (pdf.name, word.text, word.attrib)
            assert base.TOP - 2 <= y1 < y2 <= A4[1] - base.BOTTOM_RESERVE
            actual_by_column[column].append(word.text)
            words += 1
        # Poppler may split adjacent characters into separate words. Comparing
        # without whitespace still checks every rendered character by column.
        for expected, actual in zip(expected_by_column, actual_by_column):
            assert ''.join(expected) == ''.join(actual), (pdf.name, 'PDF column text changed')
    return placements, words


def build(source, original, preamble, output, name, overrides, candidates, added):
    problems = []
    excluded = {}
    for problem in original:
        difficulty = DIFFICULTY.get(problem.number, problem.difficulty)
        if difficulty == 'Hard':
            excluded[problem.rank] = problem.number
            continue
        problems.append(replace(problem, difficulty=difficulty))
    assert len(excluded) == len(added)
    for rank, number in zip(sorted(excluded), added):
        problems.append(replace(candidates[number], rank=rank))
    problems = sorted(problems, key=lambda problem: problem.rank)
    problems = [replace(p, code=overrides.get(p.number, p.code)) for p in problems]
    assert len(problems) == len({p.number for p in problems}) == 50
    assert all(p.difficulty in ('Easy', 'Medium') for p in problems)
    assert [p.rank for p in problems] == list(range(1, 51))

    category = source.read_text().splitlines()[0].removeprefix('# ').split(' — ')[0]
    pages, heights, width, capacity = base.layout(problems, A4, 2)
    assert max(heights) <= capacity
    pdf, docx = (output / f'{name}.{ext}' for ext in ('pdf', 'docx'))
    render_pdf(pdf, pages, width, category, len(problems))
    base.render_docx(docx, pages, A4, width, category)
    # Replace the source renderer's fixed 50-problem metadata.
    document = Document(docx)
    document.core_properties.title = category + ' — C++20 interview print edition'
    document.core_properties.subject = f'{len(problems)} Easy and Medium problems with solutions'
    document.save(docx)
    checked = base.verify_code(problems, pages, preamble)
    placements, words = validate(pdf, docx, problems, pages, width)
    report = {
        'category': category,
        'source': str(source.relative_to(ROOT)),
        'source_sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
        'problems': len(problems),
        'pages': len(pages),
        'layout': 'A4 portrait, two columns',
        'font_size_pt': base.BODY_SIZE,
        'line_spacing_pt': base.BODY_LEADING,
        'difficulty_counts': dict(Counter(p.difficulty for p in problems)),
        'excluded_hard_problem_ids': list(excluded.values()),
        'added_problem_ids': added,
        'interview_solution_overrides': [p.number for p in problems if p.number in overrides],
        'solutions_kept_in_one_column': len(placements),
        'split_solutions': [],
        'solution_placements': placements,
        'column_heights_pt': heights,
        'column_capacity_pt': round(capacity, 2),
        'code_submissions_token_matched_and_compiled': checked,
        'pdf_words_verified': words,
        'word_page_tables_verified': len(pages),
        'native_word_renderer_used': False,
    }
    (output / f'{name}.layout.json').write_text(json.dumps(report, indent=2) + '\n')
    print(f'{category}: {len(problems)} entries, {len(pages)} pages', flush=True)
    return report


def write_index(output, reports, overrides):
    summary = {
        'categories': len(reports),
        'entries': sum(r['problems'] for r in reports),
        'distinct_problem_ids': len({i for r in reports for i in r['solution_placements']}),
        'difficulty_counts': {
            d: sum(r['difficulty_counts'].get(d, 0) for r in reports)
            for d in ('Easy', 'Medium', 'Hard')
        },
        'excluded_hard_entries': sum(len(r['excluded_hard_problem_ids']) for r in reports),
        'added_entries': sum(len(r['added_problem_ids']) for r in reports),
        'new_distinct_problems': len(read_supplement()),
        'distinct_interview_solution_overrides': len(overrides),
        'total_pdf_pages': sum(r['pages'] for r in reports),
        'compiled_token_preserved_submissions': sum(
            r['code_submissions_token_matched_and_compiled'] for r in reports
        ),
        'split_solutions': sum(len(r['split_solutions']) for r in reports),
        'native_word_renderer_used': False,
    }
    intro = (HERE / 'interview_editions_notes.md').read_text()
    rows = ['| Category | Easy | Medium | Pages | Print files |',
            '|---|---:|---:|---:|---|']
    for name, report in zip(OUTPUT_NAMES, reports):
        counts = report['difficulty_counts']
        rows.append(f'| {report["category"]} | {counts.get("Easy", 0)} | '
                    f'{counts.get("Medium", 0)} | {report["pages"]} | '
                    f'[PDF]({name}.pdf) · [Word]({name}.docx) |')
    totals = f'**{summary["entries"]} entries across {summary["distinct_problem_ids"]} distinct problems and {summary["total_pdf_pages"]} PDF pages.**'
    readme = intro.replace('<!-- category index -->', '\n'.join([totals, '', *rows]))
    (output / 'README.md').write_text(readme)
    (output / SUMMARY).write_text(json.dumps(summary, indent=2) + '\n')


def main():
    overrides = read_overrides()
    sources = sorted((ROOT / 'solutions').glob('[0-9][0-9]_*.md'))
    originals = [base.read_problems(source) for source in sources]
    assert len(sources) == len(OUTPUT_NAMES) == len(ADDITIONS) == 12
    supplemental = read_supplement()
    candidates = dict(supplemental)
    for problems, _ in originals:
        for problem in problems:
            difficulty = DIFFICULTY.get(problem.number, problem.difficulty)
            if difficulty in ('Easy', 'Medium'):
                candidates.setdefault(problem.number, replace(problem, difficulty=difficulty))
    assert supplemental.keys() <= {number for category in ADDITIONS for number in category}
    with tempfile.TemporaryDirectory(prefix='hzl-interview-editions-') as folder:
        output = Path(folder)
        reports = [
            build(source, problems, preamble + '\nint guess(int);', output, name,
                  overrides, candidates, added)
            for source, (problems, preamble), name, added
            in zip(sources, originals, OUTPUT_NAMES, ADDITIONS)
        ]
        assert set(overrides) == {i for r in reports for i in r['interview_solution_overrides']}
        write_index(output, reports, overrides)
        for file in output.iterdir():
            shutil.copyfile(file, HERE / file.name)


if __name__ == '__main__':
    main()

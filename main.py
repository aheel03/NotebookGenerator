import sys
import subprocess
import shutil
from time import time
from pathlib import Path

def benchmark(func):
  def timer():
    start = time()
    func()
    stop = time()
    print('Time taken : %.3fs' %(stop - start))
    return
  return timer


section = ['section', 'subsection', 'subsubsection', 'paragraph']
text = ''
included_files = []

SOURCE_TYPES = {
  '.cpp': 'cpp',
  '.java': 'java',
  '.py': 'py',
  '.sh': 'bash',
  '.tex': None,
}

UNICODE_REPLACEMENTS = {
  '\u2018': "'",
  '\u2019': "'",
  '\u201c': '"',
  '\u201d': '"',
  '\u2013': '-',
  '\u2014': '-',
  '\u2212': '-',
  '\u00d7': 'x',
  '\u2192': '->',
  '\u2190': '<-',
  '\u21d2': '=>',
  '\u2264': '<=',
  '\u2265': '>=',
  '\u2260': '!=',
  '\u2026': '...',
  '\ufeff': '',
}

def latex_escape_title(value):
  replacements = {
    '\\': r'\textbackslash{}',
    '&': r'\&',
    '%': r'\%',
    '$': r'\$',
    '#': r'\#',
    '_': r'\_',
    '{': r'\{',
    '}': r'\}',
    '~': r'\textasciitilde{}',
    '^': r'\textasciicircum{}',
  }
  return ''.join(replacements.get(ch, ch) for ch in value)

def tex_path(path):
  return path.as_posix()

def heading(level, title):
  return '\\' + section[min(level, len(section) - 1)] + '{' + latex_escape_title(title) + '}\n'

def decode_source(path):
  data = path.read_bytes()
  for encoding in ['utf-8', 'cp1252', 'latin-1']:
    try:
      return data.decode(encoding)
    except UnicodeDecodeError:
      pass
  return data.decode('utf-8', errors='replace')

def sanitize_code(text):
  for src, dst in UNICODE_REPLACEMENTS.items():
    text = text.replace(src, dst)
  return text.encode('ascii', errors='replace').decode('ascii')

def sanitize_tex(text):
  begin = text.find(r'\begin{document}')
  if begin != -1:
    text = text[begin + len(r'\begin{document}'):]

  end = text.rfind(r'\end{document}')
  if end != -1:
    text = text[:end]

  lines = []
  for line in text.splitlines():
    stripped = line.strip()
    if stripped.startswith(r'\documentclass') or stripped.startswith(r'\usepackage'):
      continue
    lines.append(line)

  text = '\n'.join(lines) + '\n'
  for src, dst in UNICODE_REPLACEMENTS.items():
    text = text.replace(src, dst)
  return text.encode('ascii', errors='replace').decode('ascii')

def sanitized_copy(path):
  relative_path = path.relative_to(code_dir)
  target = generated_dir / relative_path
  target.parent.mkdir(parents=True, exist_ok=True)

  content = decode_source(path).replace('\r\n', '\n').replace('\r', '\n')
  if path.suffix == '.tex':
    content = sanitize_tex(content)
  else:
    content = sanitize_code(content)

  target.write_text(content, encoding='utf-8', newline='\n')
  return target

def gen(path, level):
  
  global text, included_files

  folders = [x for x in path.iterdir() if x.is_dir()]
  files = [x for x in path.iterdir() if x.is_file() and x.suffix in SOURCE_TYPES]
  
  folders.sort(key=lambda x: x.name.lower())
  files.sort(key=lambda x: x.name.lower())

  for folder in folders:
    text += heading(level, folder.name)
    gen(folder, level + 1)

  for file in files:
    name = file.stem
    safe_file = sanitized_copy(file)
    include_path = tex_path(safe_file.relative_to(template_dir))

    text += heading(level, name)
    if file.suffix == '.tex':
      text += '\\input{"' + include_path + '"}\n'
    else:
      text += '\\' + SOURCE_TYPES[file.suffix] + '{"' + include_path + '"}\n'
    included_files.append(str(file.relative_to(code_dir)))

@benchmark
def main():

  global text, code_dir, template_dir, generated_dir

  main_dir = Path.cwd()
  code_dir = main_dir / 'code'
  template_dir = main_dir / 'template'

  if not code_dir.is_dir():
    print("Error!\nFolder \'code\' not found!")
    sys.exit()

  if not template_dir.is_dir():
    print("Error!\nFolder \'template\' not found!")
    sys.exit()

  generated_dir = template_dir / '_notebook_sources'
  shutil.rmtree(generated_dir, ignore_errors=True)

  gen(code_dir, 0)

  text = text + '\\end{multicols}\n'
  text = text + '\\end{document}'

  notebook_tex = template_dir / 'notebook.tex'
  notebook_pdf = template_dir / 'notebook.pdf'
  output_pdf = main_dir / 'notebook.pdf'
  manifest = template_dir / 'notebook-files.txt'

  text = (template_dir / 'template.tex').read_text(encoding='utf-8') + text
  notebook_tex.write_text(text, encoding='utf-8')
  manifest.write_text('\n'.join(included_files) + '\n', encoding='utf-8')

  print("Generating Notebook...")
  print("Included %d source files. See template/notebook-files.txt for the full list." % len(included_files))
  print("This may take a while. Please wait...")

  if shutil.which('pdflatex') is None:
    print("Error!\npdflatex was not found in PATH. Generated template/notebook.tex only.")
    sys.exit(1)

  for i in range(2):
    result = subprocess.run(
      ['pdflatex', '-interaction=nonstopmode', '--shell-escape', 'notebook.tex'],
      cwd=template_dir,
      text=True,
      encoding='utf-8',
      errors='replace',
      stdout=subprocess.PIPE,
      stderr=subprocess.STDOUT
    )
    if result.returncode != 0:
      print(result.stdout)
      print("Error!\npdflatex failed. Keeping template/notebook.tex and template/notebook.log for debugging.")
      sys.exit(result.returncode)

  shutil.rmtree(template_dir / '_minted-notebook', ignore_errors=True)
  if output_pdf.exists():
    output_pdf.unlink()
  shutil.move(str(notebook_pdf), str(output_pdf))
  for file in template_dir.glob('notebook.*'):
    if file.suffix not in {'.tex', '.log'}:
      file.unlink()
  print('Done!')

main()

project = 'Wi-SUN Physical Layer (PHY) and Radio Transmission'
# Configuration file for the Sphinx documentation builder.
#
# For the full list of built-in configuration values, see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Project information -----------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#project-information

project = 'Wi-SUN Physical Layer (PHY) and Radio Transmission'
copyright = '2026, '
author = ''
release = '1.0'

# -- General configuration ---------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#general-configuration

extensions = []

templates_path = ['_templates']
exclude_patterns = []

language = 'en'

# -- Options for HTML output -------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#options-for-html-output

html_theme = 'sphinx_rtd_theme'
html_static_path = ['_static']

html_title = 'Wi-SUN Physical Layer (PHY) and Radio Transmission'

html_logo = '_static/project_logo.svg'

# Logo size adjustment
html_css_files = ['custom_logo_scale.css', 'custom_overrides.css']

# Generated RST files: rstfile1

html_js_files = ['spx_pdf_download.js', 'spx_img_click.js']

latex_engine = 'pdflatex'

latex_toplevel_sectioning = 'section'

# Ensure LaTeX assets are copied to build directory
try:
    latex_additional_files
except NameError:
    latex_additional_files = []
for _p in ['_static/header.png', '_static/footer.png']:
    if _p not in latex_additional_files:
        latex_additional_files.append(_p)

# SPX_ENSURE_BABEL
latex_elements = globals().get('latex_elements', {})
_spx_lang = globals().get('language', 'en') or 'en'
if not isinstance(_spx_lang, str) or not _spx_lang.strip():
    _spx_lang = 'en'
_spx_lang_norm = _spx_lang.strip().lower().replace('_', '-')
_spx_lang_map = {'en': 'english', 'en-us': 'english', 'en-gb': 'british'}
_spx_lang_final = _spx_lang_map.get(_spx_lang_norm, _spx_lang_norm or 'english')
if not latex_elements.get('babel'):
    latex_elements['babel'] = r'\usepackage[' + _spx_lang_final + ']{babel}'

# Prevent even-page blanks and simplify Sphinx maketitle

# Keep the printable guide at the filename used by the project's download route.
pdf_basename = 'Wi-SUN_Physical_Layer_PHY_and_Radio_Transmission'
latex_documents = [('index', pdf_basename + '.tex', project, author, 'howto')]
latex_show_urls = 'footnote'
latex_elements.update({
    'papersize': 'a4paper',
    'pointsize': '10pt',
    'extraclassoptions': 'oneside',
    'sphinxsetup': 'hmargin={19mm,19mm},vmargin={28mm,25mm},verbatimwithframe=false',
    'maketitle': r'''\begin{flushleft}
        {\color{GuideTeal}\sffamily\bfseries\large Technical Documentation Series}\par\vspace{4mm}
        {\sffamily\bfseries\huge Wi-SUN Physical Layer (PHY) and Radio Transmission}\par
        \end{flushleft}''',
    'tableofcontents': '',
    'printindex': '',
    'preamble': r'''
\hypersetup{pdftitle={Wi-SUN Physical Layer (PHY) and Radio Transmission}}
\definecolor{GuideTeal}{HTML}{006E70}
\DeclareUnicodeCharacter{2212}{\ensuremath{-}}
\DeclareUnicodeCharacter{0394}{\ensuremath{\Delta}}
\DeclareUnicodeCharacter{2248}{\ensuremath{\approx}}
\setcounter{tocdepth}{1}
\setcounter{secnumdepth}{1}
\fancypagestyle{guide}{
  \fancyhf{}
  \fancyhead[C]{\includegraphics[width=\textwidth,height=13mm,keepaspectratio]{header.png}}
  \fancyfoot[C]{\includegraphics[width=.78\textwidth]{footer.png}}
  \fancyfoot[R]{\sffamily\small\thepage}
  \renewcommand{\headrulewidth}{0pt}
  \renewcommand{\footrulewidth}{0pt}
}
\setlength{\headheight}{15mm}
\AddToHook{cmd/section/before}{\clearpage}
''',
})

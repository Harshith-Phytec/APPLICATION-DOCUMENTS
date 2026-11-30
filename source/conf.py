project = 'Wi-SUN IPv6 and 6LoWPAN Networking'
# Configuration file for the Sphinx documentation builder.
#
# For the full list of built-in configuration values, see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Project information -----------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#project-information

project = 'Wi-SUN IPv6 and 6LoWPAN Networking'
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

html_title = 'Wi-SUN IPv6 and 6LoWPAN Networking'

# Generated RST files: rstfile1

html_css_files = ['custom_overrides.css']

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

guide_filename = 'Wi-SUN_IPv6_and_6LoWPAN_Networking'
latex_documents = [('index', guide_filename + '.tex', project, author, 'howto')]
html_css_files.append('networking.css')
html_show_sourcelink = False
html_show_copyright = False
latex_elements.update({
    'papersize': 'a4paper',
    'pointsize': '11pt',
    'extraclassoptions': 'oneside',
    'sphinxsetup': 'hmargin={23mm,23mm},vmargin={23mm,22mm},TitleColor={HTML}{183B50},verbatimwithframe=false',
    'maketitle': r'''\pagestyle{normal}\thispagestyle{normal}
        {\noindent\sffamily\bfseries\Huge Wi-SUN IPv6 and\\6LoWPAN Networking\par}
        \vspace{4mm}''',
    'tableofcontents': '',
    'printindex': '',
    'preamble': r'''
\hypersetup{pdftitle={Wi-SUN IPv6 and 6LoWPAN Networking}}
\definecolor{GuideInk}{HTML}{126963}
\setcounter{tocdepth}{1}
\setcounter{secnumdepth}{1}
\fancypagestyle{normal}{
    \fancyhf{}
    \fancyhead[L]{\sffamily\small\color{GuideInk}Wi-SUN\quad /\quad Field Area Network}
    \fancyfoot[L]{\sffamily\small IPv6 and 6LoWPAN Networking}
    \fancyfoot[R]{\sffamily\small\thepage}
}
\AddToHook{cmd/section/before}{\clearpage}
''',
})

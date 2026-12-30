import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "src"))

project = 'stb | C/C++ libraries'
author = "Sean Barrett and stb contributors; fork by Juan Manuel Lombardi"
release = '0.1.0'
extensions = ['sphinx.ext.mathjax', 'sphinx.ext.viewcode']
html_theme = "sphinx_rtd_theme"
html_theme_options = {"style_nav_header_background": "#2c3e50"}
html_static_path = ["_static"]
html_css_files = ["custom.css"]
exclude_patterns = []

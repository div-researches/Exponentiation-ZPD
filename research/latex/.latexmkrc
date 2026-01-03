# cd to main.tex directory
$do_cd = 1;

# Engine: XeLaTeX
$pdf_mode = 5;

# Mode
$interaction = 'nonstopmode';
$recorder    = 1;

# Output directory
$out_dir = 'build';
$aux_dir = 'build';

# XeLaTeX options
$xelatex = 'xelatex -file-line-error -synctex=1 %O %S';

# Bibliography (biblatex)
$bibtex = 'biber %O %B';

$max_repeat  = 5;
$diagnostics = 1;

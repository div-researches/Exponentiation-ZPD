FROM mcr.microsoft.com/devcontainers/base:ubuntu-24.04

RUN apt-get update && apt-get install -y --no-install-recommends \
    latexmk \
    biber \
    texlive-xetex \
    texlive-fonts-recommended \
    texlive-latex-extra \
    texlive-lang-european \
    texlive-lang-cyrillic \
    fonts-texgyre-math \
    texlive-science \
    && rm -rf /var/lib/apt/lists/*

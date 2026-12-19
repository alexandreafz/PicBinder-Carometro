# PicBinder Photo Roster · PicBinder Carômetro

🇺🇸 [English](#english) · 🇧🇷 [Português](#português)

<p align="center"><img src="docs/img/pc-en-2-pronto.png" alt="PicBinder Photo Roster window with a class preview" width="820"></p>

---

## English

Creates **class photo rosters in PDF** (one file per class) from a **student list** and the
**photos** you took with your phone. Each photo is matched by the **student ID**.

- **List:** Excel (`.xlsx`), LibreOffice Calc (`.ods`) or `.csv`, with student ID, name and class.
  The columns are found by their titles, in any order. One sheet per class also works.
- **Photos:** any folder (subfolders too) with the student ID in the file name: `904136.jpg`,
  `1A_904136.jpg`. That is how [PicBinder][play] saves them in **List mode**.
- **PDF:** landscape A4, eight photos per page, with the name below each photo.
- Shows **who still has no photo** and saves that list to finish on the phone.
- Windows and Linux, in English and Portuguese. Works offline: nothing leaves your computer.

### 📥 Download

Get it from the [latest release][release]:

| File | For |
|---|---|
| `…-Windows-Setup.exe` | Windows 10/11: installer (no administrator password needed) |
| `…-Windows-portable.zip` | Windows 10/11: no installation, just unzip |
| `…_amd64.deb` | Debian 13 or newer |
| `…-Linux-x86_64.AppImage` | Other Linux distributions |

### 📖 Tutorial

Step by step, with pictures, from the phone to the PDF:
**[read online](docs/tutorial.en.md)** · [PDF](docs/PicBinder-Photo-Roster-Tutorial.pdf)

### Command line

```
picbinder-carometro --list students.xlsx --photos Photos --output PDFs --generate
```

### Building

Qt 6.4 or newer and CMake:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DTESTES=ON
cmake --build build
ctest --test-dir build
```

### ☕ Support the project

<a href="https://buymeacoffee.com/alexandreafz"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy me a coffee" height="60" width="217"></a>

**Author:** Alexandre Ferreira — [github.com/alexandreafz](https://github.com/alexandreafz/alexandreafz) · <picbinder.app@gmail.com>

**Project page:** [PicBinder-Carometro](https://github.com/alexandreafz/PicBinder-Carometro) · **See also:**
[PicBinder](https://github.com/alexandreafz/picbinder), the photo app for Android ([app page](https://alexandreafz.github.io/picbinder/app/)), and
[PicBinder Auto](https://github.com/alexandreafz/PicBinderAuto), hands-free multi-page scanning

**License:** [MIT](LICENSE). Embedded font: Liberation Sans Bold ([SIL OFL 1.1](recursos/LICENCA-FONTE.txt)).
The students in the pictures and in `testes/dados` are fictional.

---

## Português

Gera o **carômetro das turmas em PDF** (um arquivo por turma) a partir da **lista dos alunos** e das
**fotos** tiradas no celular. Cada foto é encontrada pela **matrícula (RE)**.

- **Lista:** Excel (`.xlsx`), LibreOffice Calc (`.ods`) ou `.csv`, com matrícula, nome e turma.
  As colunas são achadas pelos títulos, em qualquer ordem. Uma aba por turma também serve.
- **Fotos:** qualquer pasta (com as subpastas) com a matrícula no nome do arquivo: `904136.jpg`,
  `1A_904136.jpg`. É assim que o [PicBinder][play] salva no **modo Lista**.
- **PDF:** A4 deitado, oito fotos por página, com o nome embaixo de cada foto.
- Mostra **quem ainda está sem foto** e salva essa lista para completar no celular.
- Windows e Linux, em português e inglês. Funciona sem internet: nada sai do seu computador.

### 📥 Baixar

Na [versão mais recente][release]:

| Arquivo | Para |
|---|---|
| `…-Windows-Setup.exe` | Windows 10/11: instalador (não pede senha de administrador) |
| `…-Windows-portable.zip` | Windows 10/11: sem instalar, é só descompactar |
| `…_amd64.deb` | Debian 13 ou mais novo |
| `…-Linux-x86_64.AppImage` | Outras distribuições Linux |

### 📖 Tutorial

Passo a passo, com imagens, do celular ao PDF:
**[ler aqui](docs/tutorial.pt-BR.md)** · [PDF](docs/PicBinder-Carometro-Tutorial.pdf)

### Linha de comando

```
picbinder-carometro --lista alunos.xlsx --fotos Fotos --saida PDFs --gerar
```

### Compilar

Qt 6.4 ou mais novo e CMake:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DTESTES=ON
cmake --build build
ctest --test-dir build
```

### ☕ Apoie o projeto

<a href="https://buymeacoffee.com/alexandreafz"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Me pague um café" height="60" width="217"></a>

**Autor:** Alexandre Ferreira — [github.com/alexandreafz](https://github.com/alexandreafz/alexandreafz) · <picbinder.app@gmail.com>

**Página do projeto:** [PicBinder-Carometro](https://github.com/alexandreafz/PicBinder-Carometro) · **Veja também:**
o [PicBinder](https://github.com/alexandreafz/picbinder), o app de fotos para Android ([página do app](https://alexandreafz.github.io/picbinder/app/)), e o
[PicBinder Auto](https://github.com/alexandreafz/PicBinderAuto), que digitaliza várias páginas sem tocar na tela

**Licença:** [MIT](LICENSE). Fonte embutida: Liberation Sans Bold ([SIL OFL 1.1](recursos/LICENCA-FONTE.txt)).
Os alunos das imagens e de `testes/dados` são fictícios.

[play]: https://play.google.com/store/apps/details?id=com.alexandre.picbinder
[release]: https://github.com/alexandreafz/PicBinder-Carometro/releases/latest

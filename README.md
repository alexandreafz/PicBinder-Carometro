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

### About

**Author:** Alexandre Ferreira — [github.com/alexandreafz](https://github.com/alexandreafz/alexandreafz) · <picbinder.app@gmail.com>

**Project page:** [PicBinder-Carometro](https://github.com/alexandreafz/PicBinder-Carometro) · **See also:**
[PicBinder](https://github.com/alexandreafz/picbinder), the photo app for Android ([app page](https://alexandreafz.github.io/picbinder/app/))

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

### 🔁 Nos anos seguintes: só os alunos novos

Você fotografa a escola inteira **uma vez só**. Como a foto é ligada ao aluno pela **matrícula (RE)**, e não pela turma, ela continua valendo quando ele passa de série ou muda de turma. A partir do segundo ano, só é preciso fotografar:

- **Os alunos da série de ingresso** na escola (por exemplo, a 1ª série do Ensino Médio).
- **Os alunos novos nas outras séries**, como os que vieram transferidos.

Exemplo: a foto `1A_904195.jpg`, tirada quando a aluna estava no 1A, aparece sozinha no carômetro do 2A no ano seguinte e no do 3A no outro. Não é preciso renomear nem mudar a foto de pasta.

**Como fazer a cada ano:**

1. Guarde as fotos de todos os anos no computador, dentro de uma mesma pasta. Pode ter subpastas, como `2026` e `2027`.
2. No começo do ano, abra no PicBinder Carômetro a **lista nova**, com as turmas do ano, e escolha essa pasta das fotos.
3. Veja a aba **Sem foto**: ela mostra só quem falta, ou seja, os ingressantes e os alunos novos.
4. Clique em **Salvar esta lista…**, importe o arquivo num botão novo do PicBinder e fotografe só esses alunos.
5. Copie as fotos novas para a mesma pasta e gere os carômetros de todas as turmas.

> **Atenção:** Isso vale enquanto o aluno mantém o mesmo RE. Se a foto de alguém ficou muito antiga, tire outra e apague a anterior da pasta.

### 📋 Como usar a planilha de chamada (`Planilha-EM_….csv`)

Esta ajuda é para quem tem a planilha de chamada em `.csv`, um arquivo por turma, com as colunas
**QUADRO AULA**, **RE**, **NOME** e, da coluna D em diante, as datas das aulas. Ela é assim
(dados fictícios):

| A | B | C | D | E | F… |
|---|---|---|---|---|---|
| **QUADRO AULA** | **RE** | **NOME** | **02/03 07:30** | **04/03 08:15** | **09/03 07:30…** |
| 5810234 | 204115 | FERNANDA MONTENEGRO | | | |
| 5810247 | 204128 | LÁZARO RAMOS | | | |
| 5810259 | 204133 | TAÍS ARAÚJO | | | |
| 5810266 | 204147 | WAGNER MOURA | | | |
| 5810278 | 204152 | SÔNIA BRAGA | | | |
| 5810283 | 204169 | SELTON MELLO | | | |
| 5810291 | 204174 | GLÓRIA PIRES | | | |
| 5810305 | 204186 | TONY RAMOS | | | |
| 5810312 | 204191 | DIRA PAES | | | |
| 5810326 | 204203 | RODRIGO SANTORO | | | |

#### 1. Deixar só o RE e o NOME

Abra o arquivo no Excel ou no LibreOffice Calc e apague as colunas **nesta ordem**:

1. **Da coluna D em diante** (as datas): clique na letra **D**, vá até a última coluna, clique na letra dela
   com **Shift** apertado, clique com o botão direito e escolha **Excluir** (ou **Excluir colunas**).
2. **A primeira coluna, a A** (QUADRO AULA): clique com o botão direito na letra **A** e escolha **Excluir**.

> **Importante:** o PicBinder usa a **primeira coluna** como código da foto. Se a QUADRO AULA ficar, as fotos
> saem com o número errado, e o PicBinder Carômetro não acha os alunos.

Salve **em `.csv`** com o nome da turma, por exemplo `2M1A.csv`. No Excel, escolha o tipo
**CSV UTF-8**, para não estragar os acentos. O arquivo fica assim:

```
RE;NOME
204115;FERNANDA MONTENEGRO
204128;LÁZARO RAMOS
204133;TAÍS ARAÚJO
204147;WAGNER MOURA
204152;SÔNIA BRAGA
204169;SELTON MELLO
204174;GLÓRIA PIRES
204186;TONY RAMOS
204191;DIRA PAES
204203;RODRIGO SANTORO
```

#### 2. No PicBinder (celular)

1. Mande o `2M1A.csv` para o celular (cabo USB, Google Drive ou e-mail) e salve em **Downloads**.
2. No PicBinder, toque em **Nova pasta** e dê o nome da turma, por exemplo `2M1A`.
3. Em **Modo**, ligue **Lista** (faz parte do Pro), toque em **Importar arquivo** e escolha o `2M1A.csv`.
4. Confira os primeiros nomes: o número ao lado de cada um tem que ser o **RE**.
5. Deixe **Usar o nome da pessoa** desligado e toque em **Criar**.
6. Fotografe os alunos, um toque para cada um. As fotos saem com o RE: `204115.jpg`, `204128.jpg`…

Para outra turma, repita com o arquivo dela: um botão para cada turma.

#### 3. No PicBinder Carômetro (computador)

1. Copie do celular para o computador a pasta das fotos: **Pictures › PicBinder › 2M1A**.
2. Clique em **Abrir lista…** e escolha **o mesmo** `2M1A.csv`. Como o arquivo não tem a coluna da turma,
   o programa usa o nome do arquivo: **2M1A**.
3. Clique em **Escolher pasta…** e escolha a pasta das fotos.
4. Confira a **Prévia** e clique em **Gerar carômetros**. Sai o `2M1A.pdf`.

Para mais detalhes, com imagens, veja o [tutorial](docs/tutorial.pt-BR.md).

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

### Sobre

**Autor:** Alexandre Ferreira — [github.com/alexandreafz](https://github.com/alexandreafz/alexandreafz) · <picbinder.app@gmail.com>

**Página do projeto:** [PicBinder-Carometro](https://github.com/alexandreafz/PicBinder-Carometro) · **Veja também:**
o [PicBinder](https://github.com/alexandreafz/picbinder), o app de fotos para Android ([página do app](https://alexandreafz.github.io/picbinder/app/))

**Licença:** [MIT](LICENSE). Fonte embutida: Liberation Sans Bold ([SIL OFL 1.1](recursos/LICENCA-FONTE.txt)).
Os alunos das imagens e de `testes/dados` são fictícios.

[play]: https://play.google.com/store/apps/details?id=com.alexandre.picbinder
[release]: https://github.com/alexandreafz/PicBinder-Carometro/releases/latest

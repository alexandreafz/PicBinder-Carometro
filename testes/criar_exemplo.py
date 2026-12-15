#!/usr/bin/env python3
"""Cria o exemplo com alunos fictícios (retratos desenhados) usado nos testes e
no tutorial: testes/dados/{alunos.xlsx,alunos.ods,alunos.csv,students.xlsx,abas.xlsx,fotos/}."""
import os, random, subprocess, sys
import openpyxl
from PIL import Image, ImageDraw

AQUI = os.path.dirname(os.path.abspath(__file__))
D = os.path.join(AQUI, 'dados')
TURMAS = {
    '1A': ['Alice Monteiro', 'Bernardo Falcão', 'Camila Duarte Prado', 'Davi Antunes', 'Eduarda Sampaio Reis', 'Felipe Nogueira',
           'Gabriela Torres', 'Heitor Vasconcelos', 'Isabela Fontes de Andrade', 'João Miguel Siqueira', 'Karina Bastos', 'Leonardo Peixoto'],
    '1B': ['Amanda Queiroz', 'Breno Carvalhal', 'Clara Figueira', 'Diego Montenegro Alves', 'Elisa Brandão', 'Fábio Guimarães',
           'Giovana Lacerda', 'Hugo Medeiros', 'Inês Cavalcante', 'Júlio Rezende'],
    '2A': ['Aurora Campelo', 'Benício Tavares', 'Cecília Maciel', 'Danilo Ferraz', 'Estela Vidigal do Nascimento', 'Francisco Arruda',
           'Helena Pontes', 'Igor Salgado', 'Lívia Trindade'],
}
SEM_FOTO = {'João Miguel Siqueira', 'Fábio Guimarães'}
PELES = ['#f2cfb3', '#e3b08a', '#c68a5f', '#9a6440', '#6f4529', '#eec1a0']
CABELOS = ['#1d1512', '#3b2416', '#5a3820', '#8a5a2b', '#2b2b30', '#b98544']
FEM = set('Alice Camila Eduarda Gabriela Isabela Karina Amanda Clara Elisa Giovana Inês Aurora Cecília Estela Helena Lívia'.split())


def retrato(nome, L=900):
    r = random.Random(nome)
    k = 2
    W, H = L * k, L * 4 // 3 * k
    im = Image.new('RGB', (W, H), '#d9dcdd')
    d = ImageDraw.Draw(im)
    for y in range(H):
        c = 226 - int(26 * y / H)
        d.line([(0, y), (W, y)], fill=(c, c + 1, c))
    u = W / 100
    def e(cx, cy, rx, ry, cor, **kw): d.ellipse([(cx - rx) * u, (cy - ry) * u, (cx + rx) * u, (cy + ry) * u], fill=cor, **kw)
    pele, cab = r.choice(PELES), r.choice(CABELOS)
    sombra = '#%02x%02x%02x' % tuple(int(int(pele[i:i + 2], 16) * .86) for i in (1, 3, 5))
    fem, longo = nome.split()[0] in FEM, r.random() < .75
    if fem and longo:
        e(50, 62, 27, 34, cab)
        d.rounded_rectangle([23 * u, 62 * u, 77 * u, 112 * u], 10 * u, fill=cab)
    elif fem:
        e(50, 58, 27, 27, cab)
    # uniforme
    e(50, 136, 42, 34, '#6db3dd')
    d.rectangle([8 * u, 134 * u, 92 * u, 140 * u], fill='#6db3dd')
    e(50, 106, 15, 10, '#1f4f9e'); 
    d.rounded_rectangle([41 * u, 80 * u, 59 * u, 106 * u], 8 * u, fill=sombra)
    e(50, 104, 11.5, 7, sombra)
    # rosto
    e(28.5, 64, 3.5, 5.5, pele); e(71.5, 64, 3.5, 5.5, pele)
    e(50, 62, 21, 27, pele)
    # cabelo
    if fem:
        d.chord([27 * u, 31 * u, 73 * u, 75 * u], 180 + r.randint(-8, 4), 360 + r.randint(-4, 8), fill=cab)
    elif r.random() < .4:
        for i in range(11):
            e(30 + i * 4, 40 + abs(i - 5) ** 1.6 * .9 + r.random() * 2, 6, 6, cab)
        d.chord([28 * u, 33 * u, 72 * u, 66 * u], 185, 355, fill=cab)
    else:
        d.chord([28 * u, 32 * u, 72 * u, 72 * u], 190, 350, fill=cab)
        e(50 + r.choice([-6, 6]), 38, 14, 6, cab)
    for x in (41.5, 58.5):
        e(x, 63, 3.6, 2.3, '#ffffff'); e(x, 63, 1.9, 2.1, '#2c1c14'); e(x + .6, 62.3, .5, .5, '#ffffff')
        d.arc([(x - 5) * u, 55 * u, (x + 5) * u, 62 * u], 205, 335, fill=cab, width=int(1.2 * u))
    d.arc([46.5 * u, 66 * u, 53.5 * u, 73 * u], 25, 155, fill=sombra, width=int(1.1 * u))
    d.chord([42 * u, 70 * u, 58 * u, 81 * u], 15, 165, fill='#b4504f' if fem else '#a8635a')
    if r.random() < .3:
        for x in (41.5, 58.5):
            d.ellipse([(x - 7) * u, 56.5 * u, (x + 7) * u, 69.5 * u], outline='#22262c', width=int(.9 * u))
        d.line([48.5 * u, 62 * u, 51.5 * u, 62 * u], fill='#22262c', width=int(.9 * u))
    return im.resize((L, L * 4 // 3), Image.LANCZOS)


def main(largura=360):
    fotos = os.path.join(D, 'fotos')
    os.makedirs(fotos, exist_ok=True)
    linhas, mat = [], 904117
    for turma, nomes in TURMAS.items():
        for n in nomes:
            mat += random.Random(n + 'm').randint(13, 97)
            linhas.append((mat, n.upper(), turma))
            if n not in SEM_FOTO:
                retrato(n, largura).save(f'{fotos}/{turma}_{mat}.jpg', quality=88)
    w = openpyxl.Workbook(); s = w.active; s.title = 'Alunos'
    s.append(['RE', 'NOME', 'Turma'])
    for l in linhas: s.append(l)
    s.column_dimensions['B'].width = 38
    w.save(f'{D}/alunos.xlsx')
    s['A1'], s['B1'], s['C1'] = 'Student ID', 'Name', 'Class'
    w.save(f'{D}/students.xlsx')
    with open(f'{D}/alunos.csv', 'w', encoding='utf-8-sig', newline='') as f:
        f.write('RE;NOME;Turma\r\n' + ''.join(f'{a};{b};{c}\r\n' for a, b, c in linhas))
    # Uma aba por turma, colunas em outra ordem e linha de título da escola
    w = openpyxl.Workbook(); w.remove(w.active)
    for turma in TURMAS:
        s = w.create_sheet(turma); s.append(['Escola Modelo - ' + turma]); s.append([])
        s.append(['Nº', 'Nome do estudante', 'Matrícula'])
        for i, l in enumerate([x for x in linhas if x[2] == turma], 1): s.append([i, l[1], l[0]])
    w.save(f'{D}/abas.xlsx')
    subprocess.run(['soffice', '--headless', '--convert-to', 'ods', '--outdir', D, f'{D}/alunos.xlsx'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


if __name__ == '__main__':
    main(*map(int, sys.argv[1:]))

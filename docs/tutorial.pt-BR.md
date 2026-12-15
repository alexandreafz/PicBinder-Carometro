# Carômetro passo a passo

Do celular ao PDF, com o PicBinder e o PicBinder Carômetro

🇺🇸 [English](tutorial.en.md) · 📄 [PDF](PicBinder-Carometro-Tutorial.pdf)

O carômetro é a folha com a foto e o nome de cada aluno da turma. Este tutorial mostra o caminho inteiro:

1. **Preparar a lista** dos alunos numa planilha, no computador.
2. **Mandar a lista para o celular** e criar o botão no PicBinder.
3. **Fotografar** os alunos: um toque para cada um.
4. **Copiar as fotos** para o computador.
5. **Gerar os PDFs** no PicBinder Carômetro, um por turma.

O que liga tudo é a **matrícula (RE)**: ela está na planilha e vira o nome da foto. É por ela que o programa sabe de quem é cada foto. Por isso, não é preciso renomear nada à mão.

![O resultado: um PDF por turma, com oito fotos por página. Os alunos deste tutorial são fictícios.](img/pdf-pt.png)

*O resultado: um PDF por turma, com oito fotos por página. Os alunos deste tutorial são fictícios.*

## Antes de começar

- **No celular:** o [PicBinder](https://play.google.com/store/apps/details?id=com.alexandre.picbinder) (Android), numa versão que tenha o **modo Lista**, que faz parte do Pro.
- **No computador:** o [PicBinder Carômetro](https://github.com/alexandreafz/PicBinder-Carometro/releases/latest), gratuito, para Windows ou Linux.
- **A lista dos alunos** em Excel (.xlsx), LibreOffice Calc (.ods) ou .csv.

> **Dica:** Fotos de alunos são dados pessoais, e muitos alunos são menores de idade. Siga as regras da sua escola sobre autorização de uso de imagem, e não publique nem mande os carômetros para quem não precisa deles.

## Parte 1 · No computador: instalar o programa e preparar a lista

### 1.1 Instalar no Windows

1. Abra a [página de download](https://github.com/alexandreafz/PicBinder-Carometro/releases/latest) e baixe o arquivo que termina em `Windows-Setup.exe`.
2. Abra o arquivo baixado e siga o instalador. Ele não pede senha de administrador.
3. Abra **PicBinder Carômetro** pelo menu Iniciar.

> **Dica:** O Windows pode mostrar o aviso “O Windows protegeu o computador”, porque o programa é novo e não tem assinatura paga. Confira se você baixou da página acima, clique em **Mais informações** e depois em **Executar assim mesmo**. Num computador em que não dá para instalar nada, baixe o `Windows-portable.zip`, descompacte e abra o `picbinder-carometro.exe`.

### 1.2 Instalar no Linux

- **Debian 13 ou mais novo:** na [página de download](https://github.com/alexandreafz/PicBinder-Carometro/releases/latest), baixe o arquivo `.deb` e instale com `sudo apt install ./picbinder-carometro_1.0.0_amd64.deb`.
- **Outras distribuições:** baixe o `.AppImage`. Nas propriedades do arquivo, marque que ele pode ser executado (ou use `chmod +x`) e abra com dois cliques.

### 1.3 Preparar a planilha

A planilha precisa de três colunas, com os títulos na primeira linha: a **matrícula** (ou RE), o **nome** e a **turma**. Uma linha para cada aluno, com todas as turmas juntas:

| RE | NOME | Turma |
|---|---|---|
| 904195 | ALICE MONTEIRO | 1A |
| 904231 | BERNARDO FALCÃO | 1A |
| 904896 | AMANDA QUEIROZ | 1B |
| 905462 | AURORA CAMPELO | 2A |

- A ordem das colunas não importa, e pode haver outras colunas: o programa usa só essas três.
- Se cada turma está numa aba separada, também serve: vale o nome da aba como turma.
- O carômetro sai na ordem da lista.

### 1.4 Abrir a lista no programa

No PicBinder Carômetro, clique em **Abrir lista…** e escolha a planilha (ou arraste a planilha para a janela). Confira embaixo quantos alunos e turmas o programa encontrou. Se ele errar alguma coluna, troque nas caixas **Matrícula/RE**, **Nome** e **Turma**.

![A janela ao abrir, no Windows. Os três passos ficam à esquerda; a prévia, à direita.](img/pc-pt-1-vazio.png)

*A janela ao abrir, no Windows. Os três passos ficam à esquerda; a prévia, à direita.*

### 1.5 Salvar a lista para o celular

Clique em **Salvar lista para o celular…**. O programa cria o arquivo `lista-celular.csv`, já no formato do PicBinder. Mande esse arquivo para o celular do jeito que preferir: pelo cabo USB, pelo Google Drive ou por e-mail para você mesmo. No celular, salve o arquivo em **Downloads**.

## Parte 2 · No celular: criar o botão da escola

Você só faz isto uma vez. Um único botão serve para todas as turmas.

<table>
<tr>
<td width="33%" valign="top"><img src="img/cel-pt-01-inicio.png" alt="1. Abra o PicBinder e toque em Nova pasta."><br>1. Abra o PicBinder e toque em <b>Nova pasta</b>.</td>
<td width="33%" valign="top"><img src="img/cel-pt-02-nome.png" alt="2. Dê um nome ao botão, por exemplo Escola."><br>2. Dê um nome ao botão, por exemplo Escola.</td>
<td width="33%" valign="top"><img src="img/cel-pt-03-modo.png" alt="3. Role até Modo e ligue Lista."><br>3. Role até <b>Modo</b> e ligue <b>Lista</b>.</td>
</tr>
<tr>
<td width="33%" valign="top"><img src="img/cel-pt-04-arquivo.png" alt="4. Toque em Importar arquivo e escolha a lista-celular.csv."><br>4. Toque em <b>Importar arquivo</b> e escolha a <code>lista-celular.csv</code>.</td>
<td width="33%" valign="top"><img src="img/cel-pt-05-lista.png" alt="5. Confira a quantidade e os primeiros nomes da lista."><br>5. Confira a quantidade e os primeiros nomes da lista.</td>
<td width="33%" valign="top"><img src="img/cel-pt-06-agrupar.png" alt="6. Em Nome da foto, toque em Agrupar por e escolha Turma."><br>6. Em <b>Nome da foto</b>, toque em <b>Agrupar por</b> e escolha <b>Turma</b>.</td>
</tr>
<tr>
<td width="33%" valign="top"><img src="img/cel-pt-07-exemplo.png" alt="7. O exemplo mostra a turma e a matrícula: 1A_904195.jpg. Toque em Criar."><br>7. O exemplo mostra a turma e a matrícula: <code>1A_904195.jpg</code>. Toque em <b>Criar</b>.</td>
<td width="33%" valign="top"><img src="img/cel-pt-08-pasta.png" alt="8. Só na primeira vez: toque em Escolher pasta…"><br>8. Só na primeira vez: toque em <b>Escolher pasta</b>…</td>
<td width="33%" valign="top"><img src="img/cel-pt-09-usar.png" alt="9. …depois em Usar esta pasta e em Permitir."><br>9. …depois em <b>Usar esta pasta</b> e em <b>Permitir</b>.</td>
</tr>
</table>

> **Dica:** Deixe **Usar o nome da pessoa** desligado. Assim a foto sai com a matrícula, que não se repete. Dois alunos podem ter o mesmo nome.

## Parte 3 · No celular: fotografar os alunos

<table>
<tr>
<td width="33%" valign="top"><img src="img/cel-pt-10-rapido.png" alt="1. Toque em ⏩ para ligar o modo rápido: a foto é salva na hora, sem abrir outra tela."><br>1. Toque em ⏩ para ligar o <b>modo rápido</b>: a foto é salva na hora, sem abrir outra tela.</td>
<td width="33%" valign="top"><img src="img/cel-pt-11-primeiro.png" alt="2. Toque no botão Escola. O primeiro toque só mostra quem está na vez."><br>2. Toque no botão <b>Escola</b>. O primeiro toque só mostra quem está na vez.</td>
<td width="33%" valign="top"><img src="img/cel-pt-12-vez.png" alt="3. Chame o aluno pelo nome e toque no botão para tirar a foto. O app já passa para o próximo."><br>3. Chame o aluno pelo nome e toque no botão para tirar a foto. O app já passa para o próximo.</td>
</tr>
<tr>
<td width="33%" valign="top"><img src="img/cel-pt-13-faltou.png" alt="4. O aluno faltou? Toque em Pular."><br>4. O aluno faltou? Toque em <b>Pular</b>.</td>
<td width="33%" valign="top"><img src="img/cel-pt-14-grupo.png" alt="5. No fim da turma, o app avisa quantos foram pulados e passa para a próxima."><br>5. No fim da turma, o app avisa quantos foram pulados e passa para a próxima.</td>
<td width="33%" valign="top"><img src="img/cel-pt-15-lista.png" alt="6. Toque no nome para ver a lista. ir leva a uma turma; tocar num aluno leva a ele."><br>6. Toque no nome para ver a lista. <b>ir</b> leva a uma turma; tocar num aluno leva a ele.</td>
</tr>
</table>

- **A foto ficou ruim?** Toque em **Voltar** e fotografe de novo: a nova substitui a antiga.
- **Pode parar e continuar outro dia.** O app reconhece quem já tem foto.
- **Para um bom resultado:** celular em pé, aluno de frente, rosto no centro e um pouco de espaço acima da cabeça. Um fundo claro e liso, com luz de frente, deixa todas as fotos parecidas.

## Parte 4 · Copiar as fotos para o computador

As fotos ficam no celular, na pasta **Pictures › PicBinder › Escola** (em alguns celulares, a pasta Pictures aparece como Imagens).

### Windows, pelo cabo USB

1. Ligue o celular ao computador pelo cabo e desbloqueie a tela.
2. Na notificação do USB no celular, escolha **Transferência de arquivos**.
3. No Explorador de Arquivos, abra **Este Computador**, o celular, **Armazenamento interno**, **Pictures** e **PicBinder**.
4. Copie a pasta **Escola** para o computador, por exemplo para Documentos.

### Linux, pelo cabo USB

1. Ligue o cabo, desbloqueie a tela e escolha **Transferência de arquivos** na notificação do USB.
2. O celular aparece na lateral do gerenciador de arquivos (Dolphin, Arquivos, Nemo…). Abra **Pictures › PicBinder**.
3. Copie a pasta **Escola** para o computador.

> **Dica:** Copie a pasta antes de abrir no programa. Escolher as fotos direto no celular ligado pelo cabo pode não funcionar. Se você usa o backup do PicBinder no Google Drive, também pode baixar a pasta **PicBinder › Escola** pelo site do Drive e descompactar.

## Parte 5 · Gerar os carômetros

O programa é igual no Windows e no Linux.

1. Clique em **Abrir lista…** e escolha a planilha dos alunos.
2. Clique em **Escolher pasta…** e escolha a pasta das fotos. O programa mostra quantos alunos têm foto.
3. Veja a **Prévia** de cada turma clicando nela na lista. Desmarque as turmas que você não quer gerar agora.
4. Se quiser, mude o título, a ordem dos alunos e a pasta em **Salvar em**.
5. Clique em **Gerar carômetros**.

![No Windows: lista e fotos abertas, com a prévia do 1A.](img/pc-pt-2-pronto.png)

*No Windows: lista e fotos abertas, com a prévia do 1A.*

![No Linux, a mesma janela.](img/lin-pt-2-pronto.png)

*No Linux, a mesma janela.*

No fim, clique em **Abrir a pasta**: há um PDF para cada turma (`1A.pdf`, `1B.pdf`, `2A.pdf`…), prontos para imprimir em A4 ou para mandar aos professores.

![Carômetros prontos.](img/pc-pt-4-gerado.png)

*Carômetros prontos.*

## Quem ficou sem foto

A aba **Sem foto** mostra quem falta. No PDF, esses alunos aparecem com um quadro cinza; para deixá-los de fora, desligue **Mostrar quem está sem foto**.

![A aba “Sem foto”, com a turma e a matrícula de cada um.](img/pc-pt-3-semfoto.png)

*A aba “Sem foto”, com a turma e a matrícula de cada um.*

Para completar, o mais simples é abrir a mesma lista no PicBinder e fotografar quem faltou: toque no nome, na faixa, e depois no aluno. Você também pode clicar em **Salvar esta lista…** e importar no celular uma lista só com quem falta. Depois, copie as fotos de novo e gere outra vez: o programa pergunta antes de substituir os PDFs.

## Se algo der errado

- **“0 alunos com foto”.** Veja se a pasta é a certa e se o nome das fotos tem a matrícula (`1A_904195.jpg` ou `904195.jpg`). Confira também se a coluna escolhida em **Matrícula/RE** é mesmo a da matrícula.
- **A foto é de outro aluno.** A foto foi tirada na vez errada. Refaça no PicBinder: toque no nome, na faixa, escolha o aluno e fotografe de novo.
- **“Este arquivo é do Excel antigo (.xls) ou tem senha”.** Abra a planilha e salve como .xlsx, sem senha.
- **“Não foi possível gravar”.** O PDF antigo está aberto em outro programa. Feche e gere de novo.
- **Aluno que mudou de turma.** Mude a turma na planilha e gere de novo. A foto continua valendo, mesmo com a turma antiga no nome.

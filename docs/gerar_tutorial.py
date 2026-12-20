#!/usr/bin/env python3
"""Gera o tutorial (tutorial.pt-BR.md, tutorial.en.md e os dois PDFs) a partir
do texto abaixo e das imagens de docs/img. O PDF usa o Chrome sem janela."""
import html, os, re, subprocess, sys

AQUI = os.path.dirname(os.path.abspath(__file__))
REL = 'https://github.com/alexandreafz/PicBinder-Carometro/releases/latest'
PLAY = 'https://play.google.com/store/apps/details?id=com.alexandre.picbinder'

# Blocos: ('h2', título) ('h3', título) ('p', texto) ('ul'/'ol', [itens])
# ('dica', texto) ('cel', [(imagem, legenda)…]) ('pc', imagem, legenda)
# ('tab', [linhas]) ('pre', texto); com '+' na frente ('+p'), só sai no PDF — **negrito**, `código` e [link](url) no texto.
PT = dict(arquivo='tutorial.pt-BR.md', pdf='PicBinder-Carometro-Tutorial.pdf', lang='pt-BR',
 titulo='Carômetro passo a passo', sub='Do celular ao PDF, com o PicBinder e o PicBinder Carômetro',
 outra='🇺🇸 [English](tutorial.en.md)', dica='Dica', blocos=[
 ('p', 'O carômetro é a folha com a foto e o nome de cada aluno da turma. Este tutorial mostra o caminho inteiro:'),
 ('ol', ['**Preparar a lista** dos alunos numa planilha, no computador.',
         '**Mandar a lista para o celular** e criar o botão no PicBinder.',
         '**Fotografar** os alunos: um toque para cada um.',
         '**Copiar as fotos** para o computador.',
         '**Gerar os PDFs** no PicBinder Carômetro, um por turma.']),
 ('p', 'O que liga tudo é a **matrícula (RE)**: ela está na planilha e vira o nome da foto. É por ela que o programa sabe de quem é cada foto. Por isso, não é preciso renomear nada à mão.'),
 ('pc', 'pdf-pt.png', 'O resultado: um PDF por turma, com oito fotos por página. Os alunos deste tutorial são fictícios.'),
 ('h2', 'Antes de começar'),
 ('ul', [f'**No celular:** o [PicBinder]({PLAY}) (Android), numa versão que tenha o **modo Lista**, que faz parte do Pro.',
         f'**No computador:** o [PicBinder Carômetro]({REL}), gratuito, para Windows ou Linux.',
         '**A lista dos alunos** em Excel (.xlsx), LibreOffice Calc (.ods) ou .csv.']),
 ('dica', 'Fotos de alunos são dados pessoais, e muitos alunos são menores de idade. Siga as regras da sua escola sobre autorização de uso de imagem, e não publique nem mande os carômetros para quem não precisa deles.'),
 ('h2', 'Parte 1 · No computador: instalar o programa e preparar a lista'),
 ('h3', '1.1 Instalar no Windows'),
 ('ol', [f'Abra a [página de download]({REL}) e baixe o arquivo que termina em `Windows-Setup.exe`.',
         'Abra o arquivo baixado e siga o instalador. Ele não pede senha de administrador.',
         'Abra **PicBinder Carômetro** pelo menu Iniciar.']),
 ('dica', 'O Windows pode mostrar o aviso “O Windows protegeu o computador”, porque o programa é novo e não tem assinatura paga. Confira se você baixou da página acima, clique em **Mais informações** e depois em **Executar assim mesmo**. Num computador em que não dá para instalar nada, baixe o `Windows-portable.zip`, descompacte e abra o `picbinder-carometro.exe`.'),
 ('h3', '1.2 Instalar no Linux'),
 ('ul', [f'**Debian 13 ou mais novo:** na [página de download]({REL}), baixe o arquivo `.deb` e instale com `sudo apt install ./picbinder-carometro_1.0.1_amd64.deb`.',
         '**Outras distribuições:** baixe o `.AppImage`. Nas propriedades do arquivo, marque que ele pode ser executado (ou use `chmod +x`) e abra com dois cliques.']),
 ('h3', '1.3 Preparar a planilha'),
 ('p', 'A planilha precisa de três colunas, com os títulos na primeira linha: a **matrícula** (ou RE), o **nome** e a **turma**. Uma linha para cada aluno, com todas as turmas juntas:'),
 ('tab', [['RE', 'NOME', 'Turma'], ['904195', 'ALICE MONTEIRO', '1A'], ['904231', 'BERNARDO FALCÃO', '1A'], ['904896', 'AMANDA QUEIROZ', '1B'], ['905462', 'AURORA CAMPELO', '2A']]),
 ('ul', ['A ordem das colunas não importa, e pode haver outras colunas: o programa usa só essas três.',
         'Se cada turma está numa aba separada, também serve: vale o nome da aba como turma.',
         'O carômetro sai na ordem da lista.']),
 ('+dica', 'A sua planilha é a de chamada, com QUADRO AULA, RE, NOME e as datas das aulas? Veja a parte **Extra**, no fim deste tutorial.'),
 ('h3', '1.4 Abrir a lista no programa'),
 ('p', 'No PicBinder Carômetro, clique em **Abrir lista…** e escolha a planilha (ou arraste a planilha para a janela). Confira embaixo quantos alunos e turmas o programa encontrou. Se ele errar alguma coluna, troque nas caixas **Matrícula/RE**, **Nome** e **Turma**.'),
 ('pc', 'pc-pt-1-vazio.png', 'A janela ao abrir, no Windows. Os três passos ficam à esquerda; a prévia, à direita.'),
 ('h3', '1.5 Salvar a lista para o celular'),
 ('p', 'Clique em **Salvar lista para o celular…**. O programa cria o arquivo `lista-celular.csv`, já no formato do PicBinder. Mande esse arquivo para o celular do jeito que preferir: pelo cabo USB, pelo Google Drive ou por e-mail para você mesmo. No celular, salve o arquivo em **Downloads**.'),
 ('h2', 'Parte 2 · No celular: criar o botão da escola'),
 ('p', 'Você só faz isto uma vez. Um único botão serve para todas as turmas.'),
 ('cel', [('cel-pt-01-inicio.png', '1. Abra o PicBinder e toque em **Nova pasta**.'),
          ('cel-pt-02-nome.png', '2. Dê um nome ao botão, por exemplo Escola.'),
          ('cel-pt-03-modo.png', '3. Role até **Modo** e ligue **Lista**.'),
          ('cel-pt-04-arquivo.png', '4. Toque em **Importar arquivo** e escolha a `lista-celular.csv`.'),
          ('cel-pt-05-lista.png', '5. Confira a quantidade e os primeiros nomes da lista.'),
          ('cel-pt-06-agrupar.png', '6. Em **Nome da foto**, toque em **Agrupar por** e escolha **Turma**.'),
          ('cel-pt-07-exemplo.png', '7. O exemplo mostra a turma e a matrícula: `1A_904195.jpg`. Toque em **Criar**.'),
          ('cel-pt-08-pasta.png', '8. Só na primeira vez: toque em **Escolher pasta**…'),
          ('cel-pt-09-usar.png', '9. …depois em **Usar esta pasta** e em **Permitir**.')]),
 ('dica', 'Deixe **Usar o nome da pessoa** desligado. Assim a foto sai com a matrícula, que não se repete. Dois alunos podem ter o mesmo nome.'),
 ('h2', 'Parte 3 · No celular: fotografar os alunos'),
 ('cel', [('cel-pt-10-rapido.png', '1. Toque em ⏩ para ligar o **modo rápido**: a foto é salva na hora, sem abrir outra tela.'),
          ('cel-pt-11-primeiro.png', '2. Toque no botão **Escola**. O primeiro toque só mostra quem está na vez.'),
          ('cel-pt-12-vez.png', '3. Chame o aluno pelo nome e toque no botão para tirar a foto. O app já passa para o próximo.'),
          ('cel-pt-13-faltou.png', '4. O aluno faltou? Toque em **Pular**.'),
          ('cel-pt-14-grupo.png', '5. No fim da turma, o app avisa quantos foram pulados e passa para a próxima.'),
          ('cel-pt-15-lista.png', '6. Toque no nome para ver a lista. **ir** leva a uma turma; tocar num aluno leva a ele.')]),
 ('ul', ['**A foto ficou ruim?** Toque em **Voltar** e fotografe de novo: a nova substitui a antiga.',
         '**Pode parar e continuar outro dia.** O app reconhece quem já tem foto.',
         '**Para um bom resultado:** celular em pé, aluno de frente, rosto no centro e um pouco de espaço acima da cabeça. Um fundo claro e liso, com luz de frente, deixa todas as fotos parecidas.']),
 ('h2', 'Parte 4 · Copiar as fotos para o computador'),
 ('p', 'As fotos ficam no celular, na pasta **Pictures › PicBinder › Escola** (em alguns celulares, a pasta Pictures aparece como Imagens).'),
 ('h3', 'Windows, pelo cabo USB'),
 ('ol', ['Ligue o celular ao computador pelo cabo e desbloqueie a tela.',
         'Na notificação do USB no celular, escolha **Transferência de arquivos**.',
         'No Explorador de Arquivos, abra **Este Computador**, o celular, **Armazenamento interno**, **Pictures** e **PicBinder**.',
         'Copie a pasta **Escola** para o computador, por exemplo para Documentos.']),
 ('h3', 'Linux, pelo cabo USB'),
 ('ol', ['Ligue o cabo, desbloqueie a tela e escolha **Transferência de arquivos** na notificação do USB.',
         'O celular aparece na lateral do gerenciador de arquivos (Dolphin, Arquivos, Nemo…). Abra **Pictures › PicBinder**.',
         'Copie a pasta **Escola** para o computador.']),
 ('dica', 'Copie a pasta antes de abrir no programa. Escolher as fotos direto no celular ligado pelo cabo pode não funcionar. Se você usa o backup do PicBinder no Google Drive, também pode baixar a pasta **PicBinder › Escola** pelo site do Drive e descompactar.'),
 ('h2', 'Parte 5 · Gerar os carômetros'),
 ('p', 'O programa é igual no Windows e no Linux.'),
 ('ol', ['Clique em **Abrir lista…** e escolha a planilha dos alunos.',
         'Clique em **Escolher pasta…** e escolha a pasta das fotos. O programa mostra quantos alunos têm foto.',
         'Veja a **Prévia** de cada turma clicando nela na lista. Desmarque as turmas que você não quer gerar agora.',
         'Se quiser, mude o título, a ordem dos alunos e a pasta em **Salvar em**.',
         'Clique em **Gerar carômetros**.']),
 ('pc', 'pc-pt-2-pronto.png', 'No Windows: lista e fotos abertas, com a prévia do 1A.'),
 ('pc', 'lin-pt-2-pronto.png', 'No Linux, a mesma janela.'),
 ('p', 'No fim, clique em **Abrir a pasta**: há um PDF para cada turma (`1A.pdf`, `1B.pdf`, `2A.pdf`…), prontos para imprimir em A4 ou para mandar aos professores.'),
 ('pc', 'pc-pt-4-gerado.png', 'Carômetros prontos.'),
 ('h2', 'Quem ficou sem foto'),
 ('p', 'A aba **Sem foto** mostra quem falta. No PDF, esses alunos aparecem com um quadro cinza; para deixá-los de fora, desligue **Mostrar quem está sem foto**.'),
 ('pc', 'pc-pt-3-semfoto.png', 'A aba “Sem foto”, com a turma e a matrícula de cada um.'),
 ('p', 'Para completar, o mais simples é abrir a mesma lista no PicBinder e fotografar quem faltou: toque no nome, na faixa, e depois no aluno. Você também pode clicar em **Salvar esta lista…** e importar no celular uma lista só com quem falta. Depois, copie as fotos de novo e gere outra vez: o programa pergunta antes de substituir os PDFs.'),
 ('+h2', 'Nos anos seguintes: só os alunos novos'),
 ('+p', 'Você fotografa a escola inteira **uma vez só**. Como a foto é ligada ao aluno pela **matrícula (RE)**, e não pela turma, ela continua valendo quando ele passa de série ou muda de turma. A partir do segundo ano, só é preciso fotografar:'),
 ('+ul', ['**Os alunos da série de ingresso** na escola (por exemplo, a 1ª série do Ensino Médio).', '**Os alunos novos nas outras séries**, como os que vieram transferidos.']),
 ('+p', 'Exemplo: a foto `1A_904195.jpg`, tirada quando a aluna estava no 1A, aparece sozinha no carômetro do 2A no ano seguinte e no do 3A no outro. Não é preciso renomear nem mudar a foto de pasta.'),
 ('+h3', 'Como fazer a cada ano'),
 ('+ol', ['Guarde as fotos de todos os anos no computador, dentro de uma mesma pasta. Pode ter subpastas, como `2026` e `2027`.', 'No começo do ano, abra no PicBinder Carômetro a **lista nova**, com as turmas do ano, e escolha essa pasta das fotos.', 'Veja a aba **Sem foto**: ela mostra só quem falta, ou seja, os ingressantes e os alunos novos.', 'Clique em **Salvar esta lista…**, importe o arquivo num botão novo do PicBinder e fotografe só esses alunos.', 'Copie as fotos novas para a mesma pasta e gere os carômetros de todas as turmas.']),
 ('+dica', 'Isso vale enquanto o aluno mantém o mesmo RE. Se a foto de alguém ficou muito antiga, tire outra e apague a anterior da pasta.'),
 ('h2', 'Se algo der errado'),
 ('ul', ['**“0 alunos com foto”.** Veja se a pasta é a certa e se o nome das fotos tem a matrícula (`1A_904195.jpg` ou `904195.jpg`). Confira também se a coluna escolhida em **Matrícula/RE** é mesmo a da matrícula.',
         '**A foto é de outro aluno.** A foto foi tirada na vez errada. Refaça no PicBinder: toque no nome, na faixa, escolha o aluno e fotografe de novo.',
         '**“Este arquivo é do Excel antigo (.xls) ou tem senha”.** Abra a planilha e salve como .xlsx, sem senha.',
         '**“Não foi possível gravar”.** O PDF antigo está aberto em outro programa. Feche e gere de novo.',
         '**Aluno que mudou de turma.** Mude a turma na planilha e gere de novo. A foto continua valendo, mesmo com a turma antiga no nome.']),
 ('+h2', 'Extra · Como usar a planilha de chamada (Planilha-EM_….csv)'),
 ('+p', 'Esta parte é para quem tem a planilha de chamada em `.csv`, um arquivo por turma, com as colunas **QUADRO AULA**, **RE**, **NOME** e, da coluna D em diante, as datas das aulas. Ela é assim (dados fictícios):'),
 ('+tab', [['A', 'B', 'C', 'D', 'E', 'F…'],
          ['QUADRO AULA', 'RE', 'NOME', '02/03 07:30', '04/03 08:15', '09/03 07:30…'],
          ['5810234', '204115', 'FERNANDA MONTENEGRO', '', '', ''],
          ['5810247', '204128', 'LÁZARO RAMOS', '', '', ''],
          ['5810259', '204133', 'TAÍS ARAÚJO', '', '', ''],
          ['5810266', '204147', 'WAGNER MOURA', '', '', ''],
          ['5810278', '204152', 'SÔNIA BRAGA', '', '', ''],
          ['5810283', '204169', 'SELTON MELLO', '', '', ''],
          ['5810291', '204174', 'GLÓRIA PIRES', '', '', ''],
          ['5810305', '204186', 'TONY RAMOS', '', '', ''],
          ['5810312', '204191', 'DIRA PAES', '', '', ''],
          ['5810326', '204203', 'RODRIGO SANTORO', '', '', '']]),
 ('+h3', '1. Deixar só o RE e o NOME'),
 ('+p', 'Abra o arquivo no Excel ou no LibreOffice Calc e apague as colunas **nesta ordem**:'),
 ('+ol', ['**Da coluna D em diante** (as datas): clique na letra **D**, vá até a última coluna, clique na letra dela com **Shift** apertado, clique com o botão direito e escolha **Excluir** (ou **Excluir colunas**).',
         '**A primeira coluna, a A** (QUADRO AULA): clique com o botão direito na letra **A** e escolha **Excluir**.']),
 ('+dica', 'O PicBinder usa a **primeira coluna** como código da foto. Se a QUADRO AULA ficar, as fotos saem com o número errado, e o PicBinder Carômetro não acha os alunos.'),
 ('+p', 'Salve **em .csv** com o nome da turma, por exemplo `2M1A.csv`. No Excel, escolha o tipo **CSV UTF-8**, para não estragar os acentos. O arquivo fica assim:'),
 ('+pre', 'RE;NOME\n204115;FERNANDA MONTENEGRO\n204128;LÁZARO RAMOS\n204133;TAÍS ARAÚJO\n204147;WAGNER MOURA\n204152;SÔNIA BRAGA\n204169;SELTON MELLO\n204174;GLÓRIA PIRES\n204186;TONY RAMOS\n204191;DIRA PAES\n204203;RODRIGO SANTORO'),
 ('+h3', '2. No PicBinder (celular)'),
 ('+ol', ['Mande o `2M1A.csv` para o celular (cabo USB, Google Drive ou e-mail) e salve em **Downloads**.',
         'No PicBinder, toque em **Nova pasta** e dê o nome da turma, por exemplo `2M1A`.',
         'Em **Modo**, ligue **Lista** (faz parte do Pro), toque em **Importar arquivo** e escolha o `2M1A.csv`.',
         'Confira os primeiros nomes: o número ao lado de cada um tem que ser o **RE**.',
         'Deixe **Usar o nome da pessoa** desligado e toque em **Criar**.',
         'Fotografe os alunos, um toque para cada um. As fotos saem com o RE: `204115.jpg`, `204128.jpg`…']),
 ('+p', 'Para outra turma, repita com o arquivo dela: um botão para cada turma.'),
 ('+h3', '3. No PicBinder Carômetro (computador)'),
 ('+ol', ['Copie do celular para o computador a pasta das fotos: **Pictures › PicBinder › 2M1A**.',
         'Clique em **Abrir lista…** e escolha **o mesmo** `2M1A.csv`. Como o arquivo não tem a coluna da turma, o programa usa o nome do arquivo: **2M1A**.',
         'Clique em **Escolher pasta…** e escolha a pasta das fotos.',
         'Confira a **Prévia** e clique em **Gerar carômetros**. Sai o `2M1A.pdf`.']),
 ])

EN = dict(arquivo='tutorial.en.md', pdf='PicBinder-Photo-Roster-Tutorial.pdf', lang='en',
 titulo='Class photo rosters, step by step', sub='From the phone to the PDF, with PicBinder and PicBinder Photo Roster',
 outra='🇧🇷 [Português](tutorial.pt-BR.md)', dica='Tip', blocos=[
 ('p', 'A photo roster is a sheet with the photo and name of each student in a class. This tutorial shows the whole path:'),
 ('ol', ['**Prepare the student list** in a spreadsheet, on the computer.',
         '**Send the list to the phone** and create the button in PicBinder.',
         '**Photograph** the students: one tap each.',
         '**Copy the photos** to the computer.',
         '**Create the PDFs** in PicBinder Photo Roster, one per class.']),
 ('p', 'What ties it all together is the **student ID**: it is in the spreadsheet and becomes the photo name. That is how the program knows whose photo it is, so you never rename anything by hand.'),
 ('pc', 'pdf-en.png', 'The result: one PDF per class, with eight photos per page. The students in this tutorial are fictional.'),
 ('h2', 'Before you start'),
 ('ul', [f'**On the phone:** [PicBinder]({PLAY}) (Android), in a version that has **List mode**, which is part of Pro.',
         f'**On the computer:** [PicBinder Photo Roster]({REL}), free, for Windows or Linux.',
         '**The student list** in Excel (.xlsx), LibreOffice Calc (.ods) or .csv.']),
 ('dica', 'Student photos are personal data, and many students are minors. Follow your school’s rules on photo consent, and do not publish the rosters or send them to people who do not need them.'),
 ('h2', 'Part 1 · On the computer: install the program and prepare the list'),
 ('h3', '1.1 Install on Windows'),
 ('ol', [f'Open the [download page]({REL}) and get the file ending in `Windows-Setup.exe`.',
         'Open the downloaded file and follow the installer. It does not ask for an administrator password.',
         'Open **PicBinder Photo Roster** from the Start menu.']),
 ('dica', 'Windows may show “Windows protected your PC”, because the program is new and has no paid signature. Make sure you downloaded it from the page above, click **More info** and then **Run anyway**. On a computer where you cannot install anything, download `Windows-portable.zip`, unzip it and open `picbinder-carometro.exe`.'),
 ('h3', '1.2 Install on Linux'),
 ('ul', [f'**Debian 13 or newer:** on the [download page]({REL}), get the `.deb` file and install it with `sudo apt install ./picbinder-carometro_1.0.1_amd64.deb`.',
         '**Other distributions:** download the `.AppImage`. In the file properties, allow it to run as a program (or use `chmod +x`) and double-click it.']),
 ('h3', '1.3 Prepare the spreadsheet'),
 ('p', 'The spreadsheet needs three columns, with titles in the first row: the **student ID**, the **name** and the **class**. One row per student, with all the classes together:'),
 ('tab', [['Student ID', 'Name', 'Class'], ['904195', 'ALICE MONTEIRO', '1A'], ['904231', 'BERNARDO FALCÃO', '1A'], ['904896', 'AMANDA QUEIROZ', '1B'], ['905462', 'AURORA CAMPELO', '2A']]),
 ('ul', ['The column order does not matter, and there can be other columns: the program uses only these three.',
         'One sheet per class also works: the sheet name is used as the class.',
         'The roster follows the order of the list.']),
 ('h3', '1.4 Open the list in the program'),
 ('p', 'In PicBinder Photo Roster, click **Open list…** and choose the spreadsheet (or drag it into the window). Below, check how many students and classes were found. If a column is wrong, change it in the **Student ID**, **Name** and **Class** boxes.'),
 ('pc', 'pc-en-1-vazio.png', 'The window when it opens, on Windows. The three steps are on the left; the preview is on the right.'),
 ('h3', '1.5 Save the list for the phone'),
 ('p', 'Click **Save list for the phone…**. The program creates the file `phone-list.csv`, ready for PicBinder. Send it to the phone any way you like: USB cable, Google Drive or an e-mail to yourself. On the phone, save the file in **Downloads**.'),
 ('h2', 'Part 2 · On the phone: create the school button'),
 ('p', 'You only do this once. A single button covers every class.'),
 ('cel', [('cel-en-01-inicio.png', '1. Open PicBinder and tap **New folder**.'),
          ('cel-en-02-nome.png', '2. Name the button, for example School.'),
          ('cel-en-03-modo.png', '3. Scroll to **Mode** and turn on **List**.'),
          ('cel-en-04-arquivo.png', '4. Tap **Import file** and choose `phone-list.csv`.'),
          ('cel-en-05-lista.png', '5. Check the count and the first names on the list.'),
          ('cel-en-06-agrupar.png', '6. Under **Photo name**, tap **Group by** and choose **Class**.'),
          ('cel-en-07-exemplo.png', '7. The example shows the class and the student ID: `1A_904195.jpg`. Tap **Create**.'),
          ('cel-en-08-pasta.png', '8. First time only: tap **Choose folder**…'),
          ('cel-en-09-usar.png', '9. …then **Use this folder** and **Allow**.')]),
 ('dica', 'Leave **Use the person’s name** off. The photo is then named with the student ID, which is unique. Two students can have the same name.'),
 ('h2', 'Part 3 · On the phone: photograph the students'),
 ('cel', [('cel-en-10-rapido.png', '1. Tap ⏩ to turn on **quick mode**: the photo is saved right away, without opening another screen.'),
          ('cel-en-11-primeiro.png', '2. Tap the **School** button. The first tap only shows whose turn it is.'),
          ('cel-en-12-vez.png', '3. Call the student by name and tap the button to take the photo. The app moves on to the next one.'),
          ('cel-en-13-faltou.png', '4. Is the student absent? Tap **Skip**.'),
          ('cel-en-14-grupo.png', '5. At the end of a class, the app tells you how many were skipped and moves to the next class.'),
          ('cel-en-15-lista.png', '6. Tap the name to see the list. **go** takes you to a class; tapping a student takes you to them.')]),
 ('ul', ['**Bad photo?** Tap **Back** and take it again: the new one replaces the old one.',
         '**You can stop and continue another day.** The app recognizes who already has a photo.',
         '**For good results:** phone upright, student facing the camera, face in the center and some space above the head. A plain light background with light from the front makes all the photos look alike.']),
 ('h2', 'Part 4 · Copy the photos to the computer'),
 ('p', 'The photos are on the phone, in the folder **Pictures › PicBinder › School**.'),
 ('h3', 'Windows, with the USB cable'),
 ('ol', ['Connect the phone to the computer and unlock the screen.',
         'In the USB notification on the phone, choose **File transfer**.',
         'In File Explorer, open **This PC**, the phone, **Internal storage**, **Pictures** and **PicBinder**.',
         'Copy the **School** folder to the computer, for example to Documents.']),
 ('h3', 'Linux, with the USB cable'),
 ('ol', ['Connect the cable, unlock the screen and choose **File transfer** in the USB notification.',
         'The phone shows up in the side panel of the file manager (Dolphin, Files, Nemo…). Open **Pictures › PicBinder**.',
         'Copy the **School** folder to the computer.']),
 ('dica', 'Copy the folder before opening it in the program. Choosing the photos directly on the connected phone may not work. If you use PicBinder’s Google Drive backup, you can also download the **PicBinder › School** folder from the Drive website and unzip it.'),
 ('h2', 'Part 5 · Create the photo rosters'),
 ('p', 'The program is the same on Windows and Linux.'),
 ('ol', ['Click **Open list…** and choose the student spreadsheet.',
         'Click **Choose folder…** and choose the photo folder. The program shows how many students have a photo.',
         'Click a class in the list to see its **Preview**. Clear the classes you do not want to create now.',
         'If you like, change the title, the student order and the **Save to** folder.',
         'Click **Create photo rosters**.']),
 ('pc', 'pc-en-2-pronto.png', 'On Windows: list and photos open, with the preview of 1A.'),
 ('pc', 'lin-en-2-pronto.png', 'On Linux, the same window.'),
 ('p', 'When it finishes, click **Open folder**: there is one PDF per class (`1A.pdf`, `1B.pdf`, `2A.pdf`…), ready to print on A4 or send to the teachers.'),
 ('pc', 'pc-en-4-gerado.png', 'Photo rosters ready.'),
 ('h2', 'Students with no photo'),
 ('p', 'The **No photo** tab shows who is missing. In the PDF these students appear with a gray box; to leave them out, turn off **Show students with no photo**.'),
 ('pc', 'pc-en-3-semfoto.png', 'The “No photo” tab, with each student’s class and ID.'),
 ('p', 'To finish, the easiest way is to open the same list in PicBinder and photograph whoever is missing: tap the name on the strip, then the student. You can also click **Save this list…** and import a list with only those students on the phone. Then copy the photos again and create the rosters once more: the program asks before replacing the PDFs.'),
 ('h2', 'If something goes wrong'),
 ('ul', ['**“0 students with a photo”.** Check that it is the right folder and that the photo names contain the student ID (`1A_904195.jpg` or `904195.jpg`). Also check that the column chosen in **Student ID** really is the ID.',
         '**The photo is of another student.** It was taken on the wrong turn. Redo it in PicBinder: tap the name on the strip, choose the student and take the photo again.',
         '**“This file is from an old Excel version (.xls) or has a password”.** Open the spreadsheet and save it as .xlsx, with no password.',
         '**“Could not save”.** The old PDF is open in another program. Close it and try again.',
         '**A student changed classes.** Change the class in the spreadsheet and create the rosters again. The photo still counts, even with the old class in its name.']),
 ])

CSS = '''
@page { size: A4; margin: 16mm 15mm 17mm; @bottom-center { content: counter(page); font: 9pt "Liberation Sans"; color: #667 } }
body { font: 10.8pt/1.5 "Liberation Sans", Arial, sans-serif; color: #1d232b; margin: 0 }
h1 { font-size: 25pt; line-height: 1.15; margin: 0 0 2mm; color: #174a85 } .sub { font-size: 12.5pt; color: #55606e; margin: 0 0 7mm }
h2 { font-size: 16pt; line-height: 1.25; color: #174a85; border-bottom: 2px solid #1f5fa8; padding-bottom: 1.5mm; margin: 9mm 0 4mm; break-after: avoid }
h3 { font-size: 12.5pt; margin: 6mm 0 2mm; break-after: avoid } p { margin: 0 0 3mm } li { margin: 0 0 1.5mm } ul, ol { margin: 0 0 4mm; padding-left: 6mm }
code { font: 9.6pt "Liberation Mono", monospace; background: #eef1f5; padding: 0 1mm; border-radius: 3px } a { color: #1f5fa8 }
.dica { background: #fdf4e7; border-left: 4px solid #e8912d; padding: 3mm 4mm; margin: 4mm 0; break-inside: avoid }
table { border-collapse: collapse; margin: 2mm 0 4mm } td, th { border: 1px solid #c5ccd6; padding: 1.2mm 4mm; text-align: left } th { background: #e8eef6 }
tr { break-inside: avoid } pre { font: 9.6pt/1.4 "Liberation Mono", monospace; background: #eef1f5; padding: 3mm 4mm; border-radius: 3px; break-inside: avoid }
figure { margin: 4mm 0 5mm; break-inside: avoid; text-align: center } figure img { max-width: 84%; border: 1px solid #c5ccd6 } figcaption { font-size: 9.5pt; color: #55606e; margin-top: 1.5mm }
.cels { display: grid; grid-template-columns: repeat(3, 1fr); gap: 4mm 4mm; margin: 3mm 0 5mm } .cels figure { margin: 0; text-align: left } .cels img { width: 76%; border-radius: 8px } .cels figcaption { color: #1d232b; font-size: 10pt; line-height: 1.35 }
'''


def em_html(t):
    t = html.escape(t, quote=False)
    t = re.sub(r'`([^`]+)`', r'<code>\1</code>', t)
    t = re.sub(r'\*\*([^*]+)\*\*', r'<b>\1</b>', t)
    return re.sub(r'\[([^\]]+)\]\(([^)]+)\)', r'<a href="\2">\1</a>', t)


def gerar(d):
    md = [f"# {d['titulo']}", d['sub'], d['outra'] + f" · 📄 [PDF]({d['pdf']})"]
    ht = [f"<h1>{d['titulo']}</h1><p class=sub>{d['sub']}</p>"]
    for tipo, *r in d['blocos']:
        n_md, so_pdf, tipo = len(md), tipo[0] == '+', tipo.lstrip('+')
        if tipo in ('h2', 'h3'):
            md.append({'h2': '## ', 'h3': '### '}[tipo] + r[0]); ht.append(f'<{tipo}>{em_html(r[0])}</{tipo}>')
        elif tipo == 'p':
            md.append(r[0]); ht.append(f'<p>{em_html(r[0])}</p>')
        elif tipo in ('ul', 'ol'):
            md.append('\n'.join((f'{i}. ' if tipo == 'ol' else '- ') + x for i, x in enumerate(r[0], 1)))
            ht.append(f'<{tipo}>' + ''.join(f'<li>{em_html(x)}</li>' for x in r[0]) + f'</{tipo}>')
        elif tipo == 'dica':
            md.append(f"> **{d['dica']}:** {r[0]}"); ht.append(f"<div class=dica><b>{d['dica']}:</b> {em_html(r[0])}</div>")
        elif tipo == 'pre':
            md.append(f'```\n{r[0]}\n```'); ht.append(f'<pre>{html.escape(r[0])}</pre>')
        elif tipo == 'tab':
            l = r[0]
            md.append('\n'.join(['| ' + ' | '.join(l[0]) + ' |', '|' + '---|' * len(l[0])] + ['| ' + ' | '.join(x) + ' |' for x in l[1:]]))
            ht.append('<table>' + ''.join('<tr>' + ''.join(f'<{c}>{v}</{c}>' for v in x) + '</tr>' for c, x in [('th', l[0])] + [('td', x) for x in l[1:]]) + '</table>')
        elif tipo == 'pc':
            md.append(f'![{r[1]}](img/{r[0]})\n\n*{r[1]}*'); ht.append(f'<figure><img src="img/{r[0]}"><figcaption>{em_html(r[1])}</figcaption></figure>')
        elif tipo == 'cel':
            linhas = [r[0][i:i + 3] for i in range(0, len(r[0]), 3)]
            md.append('<table>\n' + '\n'.join('<tr>\n' + '\n'.join(f'<td width="33%" valign="top"><img src="img/{i}" alt="{html.escape(re.sub(r"[*`]", "", t))}"><br>{em_html(t)}</td>' for i, t in l) + '\n</tr>' for l in linhas) + '\n</table>')
            ht.append('<div class=cels>' + ''.join(f'<figure><img src="img/{i}"><figcaption>{em_html(t)}</figcaption></figure>' for i, t in r[0]) + '</div>')
        if so_pdf: del md[n_md:]
        for i in ([r[0]] if tipo == 'pc' else [x[0] for x in r[0]] if tipo == 'cel' else []):
            if not os.path.exists(f'{AQUI}/img/{i}'): print('falta a imagem', i)
    open(f"{AQUI}/{d['arquivo']}", 'w').write('\n\n'.join(md) + '\n')
    pagina = f'{AQUI}/_{d["lang"]}.html'
    open(pagina, 'w').write(f'<!doctype html><html lang="{d["lang"]}"><meta charset=utf-8><title>{d["titulo"]}</title><style>{CSS}</style>' + '\n'.join(ht))
    subprocess.run(['google-chrome', '--headless', '--disable-gpu', '--no-pdf-header-footer', f"--print-to-pdf={AQUI}/{d['pdf']}", 'file://' + pagina], check=True, stderr=subprocess.DEVNULL)
    os.remove(pagina)


# Sem argumento gera os dois; "pt-BR" ou "en" gera só um.
for d in (PT, EN):
    if len(sys.argv) < 2 or d['lang'] in sys.argv[1:]:
        gerar(d)

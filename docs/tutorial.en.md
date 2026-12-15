# Class photo rosters, step by step

From the phone to the PDF, with PicBinder and PicBinder Photo Roster

🇧🇷 [Português](tutorial.pt-BR.md) · 📄 [PDF](PicBinder-Photo-Roster-Tutorial.pdf)

A photo roster is a sheet with the photo and name of each student in a class. This tutorial shows the whole path:

1. **Prepare the student list** in a spreadsheet, on the computer.
2. **Send the list to the phone** and create the button in PicBinder.
3. **Photograph** the students: one tap each.
4. **Copy the photos** to the computer.
5. **Create the PDFs** in PicBinder Photo Roster, one per class.

What ties it all together is the **student ID**: it is in the spreadsheet and becomes the photo name. That is how the program knows whose photo it is, so you never rename anything by hand.

![The result: one PDF per class, with eight photos per page. The students in this tutorial are fictional.](img/pdf-en.png)

*The result: one PDF per class, with eight photos per page. The students in this tutorial are fictional.*

## Before you start

- **On the phone:** [PicBinder](https://play.google.com/store/apps/details?id=com.alexandre.picbinder) (Android), in a version that has **List mode**, which is part of Pro.
- **On the computer:** [PicBinder Photo Roster](https://github.com/alexandreafz/PicBinder-Carometro/releases/latest), free, for Windows or Linux.
- **The student list** in Excel (.xlsx), LibreOffice Calc (.ods) or .csv.

> **Tip:** Student photos are personal data, and many students are minors. Follow your school’s rules on photo consent, and do not publish the rosters or send them to people who do not need them.

## Part 1 · On the computer: install the program and prepare the list

### 1.1 Install on Windows

1. Open the [download page](https://github.com/alexandreafz/PicBinder-Carometro/releases/latest) and get the file ending in `Windows-Setup.exe`.
2. Open the downloaded file and follow the installer. It does not ask for an administrator password.
3. Open **PicBinder Photo Roster** from the Start menu.

> **Tip:** Windows may show “Windows protected your PC”, because the program is new and has no paid signature. Make sure you downloaded it from the page above, click **More info** and then **Run anyway**. On a computer where you cannot install anything, download `Windows-portable.zip`, unzip it and open `picbinder-carometro.exe`.

### 1.2 Install on Linux

- **Debian 13 or newer:** on the [download page](https://github.com/alexandreafz/PicBinder-Carometro/releases/latest), get the `.deb` file and install it with `sudo apt install ./picbinder-carometro_1.0.1_amd64.deb`.
- **Other distributions:** download the `.AppImage`. In the file properties, allow it to run as a program (or use `chmod +x`) and double-click it.

### 1.3 Prepare the spreadsheet

The spreadsheet needs three columns, with titles in the first row: the **student ID**, the **name** and the **class**. One row per student, with all the classes together:

| Student ID | Name | Class |
|---|---|---|
| 904195 | ALICE MONTEIRO | 1A |
| 904231 | BERNARDO FALCÃO | 1A |
| 904896 | AMANDA QUEIROZ | 1B |
| 905462 | AURORA CAMPELO | 2A |

- The column order does not matter, and there can be other columns: the program uses only these three.
- One sheet per class also works: the sheet name is used as the class.
- The roster follows the order of the list.

### 1.4 Open the list in the program

In PicBinder Photo Roster, click **Open list…** and choose the spreadsheet (or drag it into the window). Below, check how many students and classes were found. If a column is wrong, change it in the **Student ID**, **Name** and **Class** boxes.

![The window when it opens, on Windows. The three steps are on the left; the preview is on the right.](img/pc-en-1-vazio.png)

*The window when it opens, on Windows. The three steps are on the left; the preview is on the right.*

### 1.5 Save the list for the phone

Click **Save list for the phone…**. The program creates the file `phone-list.csv`, ready for PicBinder. Send it to the phone any way you like: USB cable, Google Drive or an e-mail to yourself. On the phone, save the file in **Downloads**.

## Part 2 · On the phone: create the school button

You only do this once. A single button covers every class.

<table>
<tr>
<td width="33%" valign="top"><img src="img/cel-en-01-inicio.png" alt="1. Open PicBinder and tap New folder."><br>1. Open PicBinder and tap <b>New folder</b>.</td>
<td width="33%" valign="top"><img src="img/cel-en-02-nome.png" alt="2. Name the button, for example School."><br>2. Name the button, for example School.</td>
<td width="33%" valign="top"><img src="img/cel-en-03-modo.png" alt="3. Scroll to Mode and turn on List."><br>3. Scroll to <b>Mode</b> and turn on <b>List</b>.</td>
</tr>
<tr>
<td width="33%" valign="top"><img src="img/cel-en-04-arquivo.png" alt="4. Tap Import file and choose phone-list.csv."><br>4. Tap <b>Import file</b> and choose <code>phone-list.csv</code>.</td>
<td width="33%" valign="top"><img src="img/cel-en-05-lista.png" alt="5. Check the count and the first names on the list."><br>5. Check the count and the first names on the list.</td>
<td width="33%" valign="top"><img src="img/cel-en-06-agrupar.png" alt="6. Under Photo name, tap Group by and choose Class."><br>6. Under <b>Photo name</b>, tap <b>Group by</b> and choose <b>Class</b>.</td>
</tr>
<tr>
<td width="33%" valign="top"><img src="img/cel-en-07-exemplo.png" alt="7. The example shows the class and the student ID: 1A_904195.jpg. Tap Create."><br>7. The example shows the class and the student ID: <code>1A_904195.jpg</code>. Tap <b>Create</b>.</td>
<td width="33%" valign="top"><img src="img/cel-en-08-pasta.png" alt="8. First time only: tap Choose folder…"><br>8. First time only: tap <b>Choose folder</b>…</td>
<td width="33%" valign="top"><img src="img/cel-en-09-usar.png" alt="9. …then Use this folder and Allow."><br>9. …then <b>Use this folder</b> and <b>Allow</b>.</td>
</tr>
</table>

> **Tip:** Leave **Use the person’s name** off. The photo is then named with the student ID, which is unique. Two students can have the same name.

## Part 3 · On the phone: photograph the students

<table>
<tr>
<td width="33%" valign="top"><img src="img/cel-en-10-rapido.png" alt="1. Tap ⏩ to turn on quick mode: the photo is saved right away, without opening another screen."><br>1. Tap ⏩ to turn on <b>quick mode</b>: the photo is saved right away, without opening another screen.</td>
<td width="33%" valign="top"><img src="img/cel-en-11-primeiro.png" alt="2. Tap the School button. The first tap only shows whose turn it is."><br>2. Tap the <b>School</b> button. The first tap only shows whose turn it is.</td>
<td width="33%" valign="top"><img src="img/cel-en-12-vez.png" alt="3. Call the student by name and tap the button to take the photo. The app moves on to the next one."><br>3. Call the student by name and tap the button to take the photo. The app moves on to the next one.</td>
</tr>
<tr>
<td width="33%" valign="top"><img src="img/cel-en-13-faltou.png" alt="4. Is the student absent? Tap Skip."><br>4. Is the student absent? Tap <b>Skip</b>.</td>
<td width="33%" valign="top"><img src="img/cel-en-14-grupo.png" alt="5. At the end of a class, the app tells you how many were skipped and moves to the next class."><br>5. At the end of a class, the app tells you how many were skipped and moves to the next class.</td>
<td width="33%" valign="top"><img src="img/cel-en-15-lista.png" alt="6. Tap the name to see the list. go takes you to a class; tapping a student takes you to them."><br>6. Tap the name to see the list. <b>go</b> takes you to a class; tapping a student takes you to them.</td>
</tr>
</table>

- **Bad photo?** Tap **Back** and take it again: the new one replaces the old one.
- **You can stop and continue another day.** The app recognizes who already has a photo.
- **For good results:** phone upright, student facing the camera, face in the center and some space above the head. A plain light background with light from the front makes all the photos look alike.

## Part 4 · Copy the photos to the computer

The photos are on the phone, in the folder **Pictures › PicBinder › School**.

### Windows, with the USB cable

1. Connect the phone to the computer and unlock the screen.
2. In the USB notification on the phone, choose **File transfer**.
3. In File Explorer, open **This PC**, the phone, **Internal storage**, **Pictures** and **PicBinder**.
4. Copy the **School** folder to the computer, for example to Documents.

### Linux, with the USB cable

1. Connect the cable, unlock the screen and choose **File transfer** in the USB notification.
2. The phone shows up in the side panel of the file manager (Dolphin, Files, Nemo…). Open **Pictures › PicBinder**.
3. Copy the **School** folder to the computer.

> **Tip:** Copy the folder before opening it in the program. Choosing the photos directly on the connected phone may not work. If you use PicBinder’s Google Drive backup, you can also download the **PicBinder › School** folder from the Drive website and unzip it.

## Part 5 · Create the photo rosters

The program is the same on Windows and Linux.

1. Click **Open list…** and choose the student spreadsheet.
2. Click **Choose folder…** and choose the photo folder. The program shows how many students have a photo.
3. Click a class in the list to see its **Preview**. Clear the classes you do not want to create now.
4. If you like, change the title, the student order and the **Save to** folder.
5. Click **Create photo rosters**.

![On Windows: list and photos open, with the preview of 1A.](img/pc-en-2-pronto.png)

*On Windows: list and photos open, with the preview of 1A.*

![On Linux, the same window.](img/lin-en-2-pronto.png)

*On Linux, the same window.*

When it finishes, click **Open folder**: there is one PDF per class (`1A.pdf`, `1B.pdf`, `2A.pdf`…), ready to print on A4 or send to the teachers.

![Photo rosters ready.](img/pc-en-4-gerado.png)

*Photo rosters ready.*

## Students with no photo

The **No photo** tab shows who is missing. In the PDF these students appear with a gray box; to leave them out, turn off **Show students with no photo**.

![The “No photo” tab, with each student’s class and ID.](img/pc-en-3-semfoto.png)

*The “No photo” tab, with each student’s class and ID.*

To finish, the easiest way is to open the same list in PicBinder and photograph whoever is missing: tap the name on the strip, then the student. You can also click **Save this list…** and import a list with only those students on the phone. Then copy the photos again and create the rosters once more: the program asks before replacing the PDFs.

## If something goes wrong

- **“0 students with a photo”.** Check that it is the right folder and that the photo names contain the student ID (`1A_904195.jpg` or `904195.jpg`). Also check that the column chosen in **Student ID** really is the ID.
- **The photo is of another student.** It was taken on the wrong turn. Redo it in PicBinder: tap the name on the strip, choose the student and take the photo again.
- **“This file is from an old Excel version (.xls) or has a password”.** Open the spreadsheet and save it as .xlsx, with no password.
- **“Could not save”.** The old PDF is open in another program. Close it and try again.
- **A student changed classes.** Change the class in the spreadsheet and create the rosters again. The photo still counts, even with the old class in its name.

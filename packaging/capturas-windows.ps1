# Capturas do programa no Windows, com os alunos fictícios de testes/dados.
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
Add-Type @"
using System; using System.Runtime.InteropServices;
public class W {
  [StructLayout(LayoutKind.Sequential)] public struct R { public int L, T, Ri, B; }
  [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("dwmapi.dll")] public static extern int DwmGetWindowAttribute(IntPtr h, int a, out R r, int n);
  [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
}
"@
[W]::SetProcessDPIAware() | Out-Null
try { Set-DisplayResolution -Width 1600 -Height 900 -Force } catch { }
Start-Sleep 2
New-Item -ItemType Directory -Force capturas | Out-Null
function Foto($nome, $h) {
  $r = New-Object W+R
  [W]::DwmGetWindowAttribute($h, 9, [ref]$r, 16) | Out-Null
  $b = New-Object Drawing.Bitmap ($r.Ri - $r.L), ($r.B - $r.T)
  $g = [Drawing.Graphics]::FromImage($b)
  $g.CopyFromScreen($r.L, $r.T, 0, 0, $b.Size)
  $b.Save("$PWD\capturas\$nome.png")
}
foreach ($l in 'pt', 'en') {
  $doc = if ($l -eq 'pt') { 'C:\Escola' } else { 'C:\School' }
  $fotos = if ($l -eq 'pt') { "$doc\Fotos" } else { "$doc\Photos" }
  $lista = if ($l -eq 'pt') { "$doc\alunos.xlsx" } else { "$doc\students.xlsx" }
  New-Item -ItemType Directory -Force $fotos | Out-Null
  Copy-Item $(if ($l -eq 'pt') { 'testes\dados\alunos.xlsx' } else { 'testes\dados\students.xlsx' }) $lista
  Copy-Item testes\dados\fotos\*.jpg $fotos
  $exe = "$PWD\PicBinder-Carometro\picbinder-carometro.exe"
  # 1: vazio; 2: com a lista e as fotos; 3: aba "Sem foto"; 4: pronto
  $casos = @(
    @{ n = '1-vazio'; a = @('--lang', $l) },
    @{ n = '2-pronto'; a = @('--lang', $l, '--lista', $lista, '--fotos', $fotos) },
    @{ n = '3-semfoto'; a = @('--lang', $l, '--lista', $lista, '--fotos', $fotos, '--aba', '1') })
  foreach ($c in $casos) {
    $p = Start-Process $exe -ArgumentList $c.a -PassThru
    Start-Sleep 5
    $p.Refresh(); [W]::SetForegroundWindow($p.MainWindowHandle) | Out-Null; Start-Sleep 1
    Foto "win-$l-$($c.n)" $p.MainWindowHandle
    if ($c.n -eq '2-pronto') {
      # Clica em Gerar pela acessibilidade do Windows.
      Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
      $raiz = [Windows.Automation.AutomationElement]::FromHandle($p.MainWindowHandle)
      $botoes = $raiz.FindAll('Descendants', (New-Object Windows.Automation.PropertyCondition([Windows.Automation.AutomationElement]::ControlTypeProperty, [Windows.Automation.ControlType]::Button)))
      foreach ($b in $botoes) {
        if ($b.Current.Name -match '^(Gerar|Create) \d') { $b.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke(); break }
      }
      Start-Sleep 6
      Foto "win-$l-4-gerado" $p.MainWindowHandle
      Get-ChildItem "$doc" -Recurse -Filter *.pdf | ForEach-Object { $_.FullName }
    }
    Stop-Process $p -Force
  }
}

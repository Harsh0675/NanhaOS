# test.ps1 - boot NanhaOS in an invisible QEMU, type commands, check the output.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
& .\build.ps1        # always test the current code

$qemu = 'C:\Program Files\qemu\qemu-system-i386.exe'
if (-not (Test-Path $qemu)) { $qemu = 'qemu-system-i386' }
Remove-Item serial.log -ErrorAction SilentlyContinue

$info = New-Object System.Diagnostics.ProcessStartInfo
$info.FileName = $qemu
$info.Arguments = '-kernel nanhaos.elf -display none -serial file:serial.log -monitor stdio'
$info.WorkingDirectory = $PSScriptRoot
$info.UseShellExecute = $false
$info.RedirectStandardInput = $true
$info.RedirectStandardOutput = $true
$vm = [System.Diagnostics.Process]::Start($info)
$null = $vm.StandardOutput.ReadToEndAsync()   # keep the output pipe empty

# Press one key in the virtual PC.
function Send-Key($name) {
    $vm.StandardInput.WriteLine("sendkey $name 10")
    Start-Sleep -Milliseconds 30
}

# Type a string, character by character.
function Send-Text($text) {
    foreach ($ch in $text.ToCharArray()) {
        if ($ch -ceq ' ') { Send-Key 'spc' }
        elseif ($ch -ceq '-') { Send-Key 'minus' }
        elseif ($ch -ceq '+') { Send-Key 'shift-equal' }
        elseif ($ch -ceq '*') { Send-Key 'shift-8' }
        elseif ($ch -ceq '/') { Send-Key 'slash' }
        elseif ([char]::IsUpper($ch)) { Send-Key ("shift-" + "$ch".ToLower()) }
        else { Send-Key "$ch" }
    }
}

function Send-Line($text) { Send-Text $text; Send-Key 'ret'; Start-Sleep -Milliseconds 100 }

Start-Sleep -Seconds 3                      # let it boot
$vm.StandardInput.WriteLine('')            # soaks up PowerShell's invisible first-line marker
Send-Line 'help'
Send-Line 'echo Hi There'
Send-Line 'about'
Send-Line 'time'
Send-Line 'xyz'
Send-Line ''
Send-Key 'backspace'; Send-Key 'backspace'; Send-Line 'echo prompt-ok'
Send-Text 'ecj'; Send-Key 'backspace'; Send-Line 'ho fixed'
Send-Line ('echo ' + ('a' * 195))
1..30 | ForEach-Object { Send-Line 'help' }
# calculator: each line has its own expected answer below
$sums = [ordered]@{
    'calc 12 + 30'        = '= 42'
    'calc 5 - 9'          = '= -4'
    'calc 2 + 3 * 4'      = '= 14'
    'calc 20 - 8 / 2 - 1' = '= 15'
    'calc 7/2'            = '= 3'
    'calc -6 * -7'        = '= 42'
    'calc 2147483647'     = '= 2147483647'
    'calc -2147483647 - 1' = '= -2147483648'
    'calc 1 / 0'          = 'Cannot divide by zero'
    'calc 2147483647 + 1' = 'Number too big'
    'calc 99999 * 99999'  = 'Number too big'
    'calc 9999999999'     = 'Number too big'
    'calc'                = 'Usage: calc 2 + 3 * 4'
    'calc 2 +'            = 'Usage: calc 2 + 3 * 4'
    'calc two'            = 'Usage: calc 2 + 3 * 4'
}
$sums.Keys | ForEach-Object { Send-Line $_ }
Send-Line '  echo spaced'
Send-Line 'clear'
Send-Line 'echo after clear'
Send-Line 'reboot'
Start-Sleep -Seconds 3
$vm.StandardInput.WriteLine('quit')
if (-not $vm.WaitForExit(5000)) { $vm.Kill() }

$log = "$(Get-Content serial.log -Raw)" -replace "`r", ''   # always a string, even if empty
$failed = 0
function Check($name, $ok) {
    if ($ok) { Write-Host "PASS  $name" }
    else     { Write-Host "FAIL  $name"; $script:failed++ }
}
function Count($pattern) { [regex]::Matches($log, $pattern).Count }

Check 'welcome screen'          ($log -match 'Welcome to NanhaOS')
Check 'help lists 7 commands'   (-not (@('help','clear','time','about','echo','calc','reboot') | Where-Object { $log -notmatch "  $_ +- " }))
Check 'echo keeps capitals'     ($log -cmatch "\nHi There\n")
Check 'about'                   ($log -match 'NanhaOS 1\.0')
Check 'time'                    ($log -match 'The time is \d\d:\d\d:\d\d')
Check 'unknown command'         ($log -match "Unknown command: xyz\n")
Check 'empty line'              ($log -match "\n> \n> ")
Check 'backspace keeps prompt'  ($log -match "\n> echo prompt-ok\nprompt-ok\n")
Check 'backspace edits a line'  ($log -match "\nfixed\n")
Check 'long line cut to 127'    ($log -match "\n> echo a{122}\na{122}\n> ")
Check 'still works after scroll' ((Count 'Commands:') -eq 31)
Check 'spaces before command'   ($log -match "\nspaced\n")
Check 'clear then echo'         ($log -match "\nafter clear\n")
Check 'reboot'                  ((Count 'Welcome to NanhaOS') -eq 2)
foreach ($s in $sums.GetEnumerator()) {
    $want = "\n> " + [regex]::Escape($s.Key) + "\n" + [regex]::Escape($s.Value) + "\n"
    Check "$($s.Key)  ->  $($s.Value)" ($log -match $want)
}

if ($failed) { Write-Host "$failed check(s) failed"; exit 1 }
Write-Host 'All checks passed'

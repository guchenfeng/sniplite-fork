# Build sniplite.exe: x86-64 assembly where speed matters (capture, composition, drawing,
# the capture overlay, images: src\*.S, GNU as through gcc) and C for the rest
# (src\*.c). No C runtime: src\crt.c has the few library functions the C uses.
# Each program carries its texts in every language (src\lang.c, locales\*.h).
# Needs MinGW-w64 binutils and gcc on PATH (e.g. w64devkit). Output goes to build\.
#
#   powershell -ExecutionPolicy Bypass -File build.ps1
#
# Only the portable exe is built; there is no installer in this fork.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
if (-not (Get-Command gcc -ErrorAction SilentlyContinue)) { throw 'gcc not found: put MinGW-w64 (e.g. w64devkit) on PATH' }
New-Item -ItemType Directory -Force build | Out-Null

# The exe's file name comes from src\appinfo.h (APP_EXE_A), the one place to rebrand.
$hdr = Get-Content src\appinfo.h -Raw
$exeName = [regex]::Match($hdr, 'APP_EXE_A\s+"([^"]+)"').Groups[1].Value
if (-not $exeName) { throw 'APP_EXE_A not found in src\appinfo.h' }
$exe = "build\$exeName"

$SRC = @('src\start.S', 'src\main.c', 'src\ov_base.S', 'src\ov_edit.S', 'src\ov_paint.S',
         'src\ov_show.S', 'src\ov_input.S', 'src\present.S', 'src\shot.S', 'src\draw.S',
         'src\pin.c', 'src\image.S', 'src\config.c', 'src\settings.c', 'src\update.c',
         'src\uninstall.c', 'src\util.c', 'src\ipc.c', 'src\lang.c', 'src\crt.c',
         'src\ocr.c', 'src\scroll.c', 'src\snap.c', 'build\sniplite.res')
$CFLAGS = @('-Isrc', '-Ires', '-std=c11', '-Os', '-Wall', '-Wextra', '-Wno-unused-parameter',
           '-Wno-missing-field-initializers', '-D_WIN32_WINNT=0x0A00', '-DWINVER=0x0A00',
           '-fno-math-errno', '-ffunction-sections', '-fdata-sections', '-fno-ident')
$LDFLAGS = @('-nostdlib', '-nostartfiles', '-e', 'start', '-s', '-Wl,--gc-sections',
            '-Wl,--nxcompat', '-Wl,--dynamicbase', '-Wl,--high-entropy-va',
            '-lkernel32', '-luser32', '-lgdi32', '-ldwmapi', '-limm32', '-luuid', '-lgcc')

windres --input-format=rc -O coff -I res -I src res\sniplite.rc build\sniplite.res
if ($LASTEXITCODE) { exit $LASTEXITCODE }

& gcc @CFLAGS '-Wl,--subsystem,windows' '-o' $exe @SRC @LDFLAGS
if ($LASTEXITCODE) { exit $LASTEXITCODE }

Get-Item $exe | ForEach-Object { "$($_.Name)  $($_.Length) bytes" }

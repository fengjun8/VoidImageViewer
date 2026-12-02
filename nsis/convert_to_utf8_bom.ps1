#
# Copyright 2026 hesphoros
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
# Convert NSIS files to the encodings required by NSIS 3 (Unicode):
#   - installer.nsi                -> UTF-8 with BOM (makensis accepts UTF-8 BOM)
#   - installer_license_*.txt      -> UTF-16 LE with BOM (LicenseData)
#   - InstallOptions*.ini          -> UTF-16 LE with BOM (InstallOptions plugin)
# UTF-8 BOM ini/license files are read as ANSI by the Unicode plugin and the
# Chinese text turns into mojibake, so UTF-16 LE is required for those.

$utf8_files = @(
    "installer.nsi"
)

$utf16_files = @(
    "installer_license_Chinese.txt",
    "installer_license_English.txt",
    "InstallOptions_Chinese.ini",
    "InstallOptions.ini",
    "InstallOptions2_Chinese.ini",
    "InstallOptions2.ini"
)

foreach ($file in $utf8_files) {
    $filePath = Join-Path $PSScriptRoot $file
    if (Test-Path $filePath) {
        Write-Host "Converting $file to UTF-8 with BOM..."
        $content = Get-Content $filePath -Raw -Encoding UTF8
        # strip any existing BOM so repeated runs do not accumulate BOMs
        $content = $content.TrimStart([char]0xFEFF)
        [System.IO.File]::WriteAllText($filePath, $content, [System.Text.UTF8Encoding]::new($true))
        Write-Host "  Done: $file" -ForegroundColor Green
    } else {
        Write-Host "  Warning: $file not found" -ForegroundColor Yellow
    }
}

foreach ($file in $utf16_files) {
    $filePath = Join-Path $PSScriptRoot $file
    if (Test-Path $filePath) {
        Write-Host "Converting $file to UTF-16 LE with BOM..."
        $content = Get-Content $filePath -Raw -Encoding UTF8
        [System.IO.File]::WriteAllText($filePath, $content, [System.Text.Encoding]::Unicode)
        Write-Host "  Done: $file" -ForegroundColor Green
    } else {
        Write-Host "  Warning: $file not found" -ForegroundColor Yellow
    }
}

Write-Host "`nConversion completed!" -ForegroundColor Green

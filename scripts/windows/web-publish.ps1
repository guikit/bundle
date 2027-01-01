<#
.SYNOPSIS
    Builds the GuiKit WebAssembly showcase demo and publishes it to GitHub Pages (guikit/demo).

.DESCRIPTION
    1. Configures (if needed) and builds `guikit_showroom_sdl` in `build_wasm` using Emscripten.
    2. Stages `index.html`, `guikit_showroom_sdl.html`, `guikit_showroom_sdl.js`, `guikit_showroom_sdl.wasm`, `.nojekyll`,
       and `README.md` into `dist/gh-pages`.
    3. Commits and force-pushes the static bundle to `git@github.com:guikit/demo.git`
       on both `main` and `gh-pages` branches.

.PARAMETER RemoteUrl
    Target Git repository URL for GitHub Pages deployment.
    Default: git@github.com:guikit/demo.git

.PARAMETER SkipBuild
    If set, skips running CMake build and deploys existing artifacts from `build_wasm/`.
#>
param(
    [string]$RemoteUrl = "git@github.com:guikit/demo.git",
    [switch]$Sdl = $false,
    [switch]$SkipBuild = $false
)

$ErrorActionPreference = "Stop"

$RepoRoot   = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$TargetName = if ($Sdl) { "guikit_showroom_sdl" } else { "guikit_showroom" }
$BuildSdl   = if ($Sdl) { "ON" } else { "OFF" }
$StackDesc  = if ($Sdl) { "Emscripten + Optional SDL3 + ThorVG + WebGL2" } else { "Emscripten + GuiKit Native WebGL2 + keel::font (zero SDL3, zero ThorVG, zero FreeType)" }
$BuildSubDir = if ($Sdl) { "build_wasm" } else { "build_wasm_native" }
$BuildDir    = Join-Path $RepoRoot $BuildSubDir
$StageDir   = Join-Path $RepoRoot "dist\gh-pages"
$EmsdkDir   = Join-Path $RepoRoot ".emsdk"

Write-Host "==> [1/4] Preparing WebAssembly build ($TargetName)..." -ForegroundColor Cyan

if (-not $SkipBuild) {
    # Activate local .emsdk environment if emcmake is not yet in PATH
    if (-not (Get-Command "emcmake" -ErrorAction SilentlyContinue)) {
        $EmsdkEnv = Join-Path $EmsdkDir "emsdk_env.ps1"
        if (Test-Path $EmsdkEnv) {
            Write-Host "    Activating local Emscripten SDK ($EmsdkDir)..." -ForegroundColor Gray
            & $EmsdkEnv | Out-Null
        }
    }

    # Configure build dir if Ninja build file does not exist or stale cache has audiodevice enabled
    $NinjaFile = Join-Path $BuildDir "build.ninja"
    $CacheFile = Join-Path $BuildDir "CMakeCache.txt"
    $NeedConfigure = (-not (Test-Path $NinjaFile)) -or ((Test-Path $CacheFile) -and (Select-String -Path $CacheFile -Pattern '^GUIKIT_INSPECTOR_WITH_AUDIODEVICE:BOOL=ON' -Quiet))
    if ($NeedConfigure) {
        Write-Host "    Configuring CMake in $BuildDir..." -ForegroundColor Gray
        $EmcmakeBat = Join-Path $EmsdkDir "upstream\emscripten\emcmake.bat"
        if (Test-Path $EmcmakeBat) {
            & $EmcmakeBat cmake -S $RepoRoot -B $BuildDir -G Ninja -DCMAKE_BUILD_TYPE=Release "-DGUIKIT_BUNDLE_BUILD_SDL=$BuildSdl" -DGUIKIT_INSPECTOR_WITH_AUDIODEVICE=OFF -DGUIKIT_BUNDLE_BUILD_TESTS=OFF
        } else {
            emcmake cmake -S $RepoRoot -B $BuildDir -G Ninja -DCMAKE_BUILD_TYPE=Release "-DGUIKIT_BUNDLE_BUILD_SDL=$BuildSdl" -DGUIKIT_INSPECTOR_WITH_AUDIODEVICE=OFF -DGUIKIT_BUNDLE_BUILD_TESTS=OFF
        }
        if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed with exit code $LASTEXITCODE" }
    }

    Write-Host "    Building target $TargetName (Release)..." -ForegroundColor Gray
    cmake --build $BuildDir --config Release --target $TargetName --parallel
    if ($LASTEXITCODE -ne 0) { throw "WASM build failed with exit code $LASTEXITCODE" }
} else {
    Write-Host "    Skipping build (-SkipBuild specified)." -ForegroundColor Yellow
}

# Verify required artifacts exist
$HtmlFile = Join-Path $BuildDir "$TargetName.html"
$JsFile   = Join-Path $BuildDir "$TargetName.js"
$WasmFile = Join-Path $BuildDir "$TargetName.wasm"
$DataFile = Join-Path $BuildDir "$TargetName.data"

foreach ($f in @($HtmlFile, $JsFile, $WasmFile)) {
    if (-not (Test-Path $f)) {
        throw "Required WebAssembly artifact not found: $f"
    }
}

Write-Host "==> [2/4] Staging static bundle in $StageDir..." -ForegroundColor Cyan

if (Test-Path $StageDir) {
    Remove-Item -Path $StageDir -Recurse -Force
}
New-Item -ItemType Directory -Path $StageDir -Force | Out-Null

# Copy index.html (for root URL) and target artifacts
Copy-Item $HtmlFile (Join-Path $StageDir "index.html") -Force
Copy-Item $HtmlFile (Join-Path $StageDir "$TargetName.html") -Force
Copy-Item $JsFile   (Join-Path $StageDir "$TargetName.js") -Force
Copy-Item $WasmFile (Join-Path $StageDir "$TargetName.wasm") -Force
if (Test-Path $DataFile) {
    Copy-Item $DataFile (Join-Path $StageDir "$TargetName.data") -Force
}
$OgImageFile = Join-Path $RepoRoot "showroom\web\og-image.png"
if (Test-Path $OgImageFile) {
    Copy-Item $OgImageFile (Join-Path $StageDir "og-image.png") -Force
}

# Create .nojekyll so GitHub Pages serves .wasm and .js without Jekyll filtering
New-Item -ItemType File -Path (Join-Path $StageDir ".nojekyll") -Force | Out-Null

# Resolve source repository commit hash for traceability
$SourceCommit = "unknown"
try {
    $SourceCommit = (git -C $RepoRoot rev-parse --short HEAD 2>$null).Trim()
} catch {}

$WasmSizeMb = [math]::Round((Get-Item $WasmFile).Length / 1MB, 2)
$UtcNow     = (Get-Date).ToUniversalTime().ToString("yyyy-MM-dd HH:mm:ss 'UTC'")

$ReadmeContent = @"
# GuiKit — WebAssembly Interactive Demo

Live WebAssembly build of **GuiKit** (``$TargetName``), compiled with $StackDesc.

## SAST Tools

[![PVS-Studio](https://img.shields.io/badge/PVS--Studio-SAST%20Verified-01a8e5?style=for-the-badge)](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source)

[PVS-Studio](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source) - static code analyzer for Enterprise (C, C++, C#, Go, and Java) and Web (JS and TS) development.

- **Live Demo (GitHub Pages)**: [https://guikit.github.io/demo/](https://guikit.github.io/demo/)
- **Source Repository**: ``guikit/bundle`` (``@$SourceCommit``)
- **Bundle Size**: ``$TargetName.wasm`` ($WasmSizeMb MB uncompressed, embedded fonts + images + S-57/ENC GeoJSON chart)
- **Last Published**: $UtcNow
"@
Set-Content -Path (Join-Path $StageDir "README.md") -Value $ReadmeContent -Encoding UTF8

Write-Host "==> [3/4] Creating deployment commit (source @$SourceCommit)..." -ForegroundColor Cyan

Push-Location $StageDir
try {
    git init -b main | Out-Null
    git add -A
    git commit -m "deploy(wasm): publish $TargetName @$SourceCommit ($UtcNow)" | Out-Null

    Write-Host "==> [4/4] Pushing to $RemoteUrl (branches: main, gh-pages)..." -ForegroundColor Cyan
    git remote add origin $RemoteUrl

    # Retry push up to 3 times in case of transient SSH port 22 timeouts
    $MaxAttempts = 3
    $Pushed = $false
    for ($Attempt = 1; $Attempt -le $MaxAttempts; $Attempt++) {
        git push --force origin HEAD:main HEAD:gh-pages
        if ($LASTEXITCODE -eq 0) {
            $Pushed = $true
            break
        }
        if ($Attempt -lt $MaxAttempts) {
            Write-Host "    Push attempt $Attempt failed, retrying in 2s..." -ForegroundColor Yellow
            Start-Sleep -Seconds 2
        }
    }

    if (-not $Pushed) {
        throw "Failed to push to $RemoteUrl after $MaxAttempts attempts."
    }
} finally {
    Pop-Location
}

Write-Host ""
Write-Host "[OK] Published successfully to $RemoteUrl!" -ForegroundColor Green
Write-Host "     URL: https://guikit.github.io/demo/" -ForegroundColor Green

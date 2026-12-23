# Compila pr2b.exe en <proyecto>\build con Conan 2 + CMake + Ninja + MinGW.
# No modifica el codigo fuente ni cmake-build-debug.
$root  = Split-Path -Parent $PSScriptRoot
$build = Join-Path $root "build"
Set-Location $root

function Stop-Build($msg) { Write-Host "ERROR: $msg" -ForegroundColor Red; exit 1 }
function Check($paso)     { if ($LASTEXITCODE -ne 0) { Stop-Build "ha fallado: $paso" } }

foreach ($t in "gcc", "g++", "cmake", "ninja", "conan") {
    if (-not (Get-Command $t -ErrorAction SilentlyContinue)) { Stop-Build "'$t' no esta en el PATH" }
}
if (-not (Test-Path (Join-Path $root "pr2.cpp"))) {
    Stop-Build "falta pr2.cpp (contiene el main) en $root"
}

# Perfil por defecto de Conan (solo si no existe)
conan profile path default *> $null
if ($LASTEXITCODE -ne 0) { conan profile detect; Check "conan profile detect" }

# Usa tu conanfile.py si esta en el proyecto; si no, el de .vscode
$conanfile = Join-Path $root "conanfile.py"
if (-not (Test-Path $conanfile)) { $conanfile = Join-Path $PSScriptRoot "conanfile.txt" }

$gccMajor = (gcc -dumpversion).Split(".")[0]

# Necesario para compilar freeglut 3.4.0 con CMake 4.x
$env:CMAKE_POLICY_VERSION_MINIMUM = "3.5"

conan install $conanfile "--output-folder=$build" --build=missing -g CMakeDeps `
    -s build_type=Debug -s compiler=gcc "-s" "compiler.version=$gccMajor" `
    -s compiler.libcxx=libstdc++11 -s compiler.cppstd=14 `
    -c "tools.cmake.cmaketoolchain:generator=Ninja"
Check "conan install"

$toolchain = Get-ChildItem $build -Recurse -Filter conan_toolchain.cmake | Select-Object -First 1
if (-not $toolchain) { Stop-Build "Conan no ha generado conan_toolchain.cmake" }
$tc = $toolchain.FullName.Replace("\", "/")

cmake -S $root -B $build -G Ninja "-DCMAKE_TOOLCHAIN_FILE=$tc" "-DCMAKE_BUILD_TYPE=Debug" `
    "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON"
Check "configuracion de CMake"

cmake --build $build
Check "compilacion"

Write-Host "OK: $build\pr2b.exe" -ForegroundColor Green

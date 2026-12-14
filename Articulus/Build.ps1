# Alternative Windows build with the 32-bit compiler from LLVM-MinGW.
param([string]$Compiler = "i686-w64-mingw32-clang++.exe")
$ErrorActionPreference = "Stop"
$common = @("-std=c++11","-O2","-static","-Wall","-Wextra","-ICommon",
    "-DGLUT_DISABLE_ATEXIT_HACK","-DGLUT_NO_LIB_PRAGMA",
    "-Wno-unknown-pragmas","-Wno-dll-attribute-on-redeclaration")
$graphics = @("Common/glut32.lib","-lopengl32","-lglu32","-mwindows")
Push-Location $PSScriptRoot
try {
    New-Item -Path bin,obj -ItemType Directory -Force | Out-Null
    Copy-Item -LiteralPath Common/glut32.dll -Destination bin
    foreach ($unit in "Common/Canvas","Common/Drawing","Problem1/Raster","Problem2/CircleFit","Problem2/EllipseFit") {
        $name = Split-Path $unit -Leaf
        & $Compiler @common -c "$unit.cpp" -o "obj/$name.o"
        if ($LASTEXITCODE) { throw "Compilation failed for $name" }
    }
    $ui = @("obj/Canvas.o","obj/Drawing.o","Common/main.cpp")
    $fits = @("obj/CircleFit.o","obj/EllipseFit.o")
    & $Compiler @common -IProblem1 @ui Problem1/MyCanvas.cpp obj/Raster.o @graphics -o bin/Raster.exe
    if ($LASTEXITCODE) { throw "Raster build failed" }
    & $Compiler @common -IProblem2 @ui Problem2/MyCanvas.cpp @fits @graphics -o bin/Fit.exe
    if ($LASTEXITCODE) { throw "Fit build failed" }
    & $Compiler @common -IProblem1 -IProblem2 Tests/GeometryTests.cpp obj/Raster.o @fits -o bin/GeometryTests.exe
    if ($LASTEXITCODE) { throw "Test build failed" }
    & .\bin\GeometryTests.exe
    if ($LASTEXITCODE) { throw "Test failed" }
} finally {
    Pop-Location
}

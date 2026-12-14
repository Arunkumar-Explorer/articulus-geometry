# Articulus Surgical | C++ geometry assignment

Two independent Windows programs share a 20 by 20 grid. All lengths shown in the window use the distance between adjacent points as one unit.

| Program | Action | Result |
| --- | --- | --- |
| Raster | Hold the left button and drag | Preview a circle from the exact mouse-down position |
| Raster | Release | See blue samples, the thick blue original and thin red radial bounds |
| Raster | Drag again | Discard the last result and start a new circle |
| Fit | Click a point | Toggle selection and remove any old fit |
| Fit | G | Fit a circle through at least three non-collinear samples |
| Fit | E | Fit a rotated ellipse to at least five suitably distributed samples |
| Both | C or Esc | Clear the grid or exit, respectively |

![Rasterization](Documentation/Screenshots/Rasterized.png)

## Build with Visual Studio

1. Extract the entire folder. Open `Articulus.sln` with the Visual C++ desktop tools and a Windows SDK. The project files use the supplied Visual Studio 2013 format. With a newer Visual Studio, accept retargeting to your installed C++ toolset and SDK if prompted.
2. Select **Release** and **Win32** (x86). The supplied GLUT import library and DLL are 32-bit.
3. Choose **Build Solution**. Right-click **Raster** or **Fit**, select **Set as Startup Project**, and press Ctrl+F5.
4. The build places each executable and its copy of `glut32.dll` under `bin/Release/<project>/`. Keep them together when moving the program.

## Alternative Windows build tested with LLVM-MinGW

Open PowerShell in the folder containing this README. With the LLVM-MinGW bin directory on PATH, run `./Build.ps1`. Alternatively, pass the path to the x86 compiler as the `-Compiler` argument.

The script builds both applications, compiles the geometry tests and runs them. Launch `bin/Raster.exe` or `bin/Fit.exe`. Run `bin/GeometryTests.exe` to repeat the numerical checks. No additional package manager or geometry library is required.

## Quick demonstration

- In Raster, press between dots near the middle of the grid, drag across six columns and release. Compare the three radii. Start a new drag near an edge to see clipping.
- In Fit, count columns and rows from zero at the upper left. Select (4, 10), (16, 10), (10, 5) and (10, 15). Press **G**. The fitted radius is 5.50. Click a blue dot to remove it.
- For the extra credit, press **C** and select (3, 6), (4, 5), (7, 5), (10, 6), (14, 8), (16, 11), (16, 13), (14, 14), (11, 14), (7, 12) and (4, 9). Press **E** to see the tilted ellipse. Press **G** to compare the circle on the same points.

## Source and documentation

- `Common/` contains the adapted company canvas, GLUT files, shared entry point, grid transform and renderer. The original GLUT header, library and DLL are unchanged. Windows supplies OpenGL and GLU.
- `Problem1/` contains the drag controller and circle rasterizer.
- `Problem2/` contains the selection controller, least-squares solver, circle fitter and ellipse fitter.
- [Algorithm notes](Documentation/Algorithms.md) explain the geometry, running times and limitations.
- [Test report](Documentation/Testing.md) includes screenshots and the verification scope. Numerical tests are in `Tests/GeometryTests.cpp`.

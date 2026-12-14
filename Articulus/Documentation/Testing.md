# Test report

## Environment and scope

Windows, LLVM-MinGW Clang 23.1.7, 32-bit x86 target, C++11, optimized build. Graphics use the provided GLUT files and Windows OpenGL. The Visual Studio project file references were checked separately. MSVC was unavailable for a build.

## Geometry checks

All 15 checks in `Tests/GeometryTests.cpp` passed. Run `Build.ps1` as described in the README to rebuild and repeat them.

| Input | Observed result |
| --- | --- |
| Fractional center in a rectangular view | Round trip error below 1e-12 grid steps |
| First and last dots | Indices 0 and 399 |
| Halfway click and outside margin | Both ignored |
| Radius 0.1 at (4.2, 5.1) | Only point (4, 5) selected |
| Unit circle at (10, 10) | Eight samples, bounds 1 and square root of 2 |
| Radius 0.5 at a grid point | Five samples including all edge ties |
| Unit circle at the corner | Three in-grid samples |
| Circumference beyond all cells | Empty selection |
| Fractional center and radius 7.19 | Same set as an independent 100,000-angle sweep |
| Insufficient or collinear data | Both fitters rejected the input |
| Right triangle with sides 6, 8 and 10 | Center (3, 4), radius 5 |
| Four axial points at distances 5 and 6 | Center (10, 10), radius 5.5 |
| All 400 grid points | Center (9.5, 9.5) |
| Exact tilted ellipse | Center (10, 9), semi-axes 7 and 3, absolute sine of angle 0.6 |
| Same ellipse rounded to the grid | Center and both semi-axes within 0.6 grid steps |

## Graphics and interaction

A local test harness called the same mouse, motion and keyboard forwarding functions used by GLUT. It read each application's OpenGL back buffer immediately before swapping buffers. These checks exercise the event handlers and renderer. They do not simulate a physical mouse or keyboard.

| Operation | Observed result |
| --- | --- |
| Start each program | Both grids had 400 gray dot centers |
| Drag from (353, 248) to (428, 350) | Preview radius 4.52 with no selected samples |
| Release at (511, 327) | 50 highlighted dots, blue radius 6.31, red bounds 5.67 and 6.97 |
| Start a second drag near the edge | Previous highlights removed, new circle clipped to the viewport |
| G with no selection | Grid stayed gray and a selection hint appeared |
| Select 11 dots, press G, then deselect one | Radius 6.43, followed by 10 selected dots and no stale curve |
| Press E on the tilted sample set | Semi-axes 7.37 and 3.48 |
| Clear each result with C or c | Both reset frames were byte-for-byte identical to their startup frames |

All 13 frame captures returned OpenGL error code zero.

## Screenshots

| Raster | Fit |
| --- | --- |
| [Initial grid](Screenshots/Grid.png) | [Initial grid](Screenshots/FitGrid.png) |
| [Drag preview](Screenshots/Preview.png) | [Point selection](Screenshots/Selection.png) |
| [Rasterized circle](Screenshots/Rasterized.png) | [Best-fit circle](Screenshots/Circle.png) |
| | [Best-fit ellipse](Screenshots/Ellipse.png) |

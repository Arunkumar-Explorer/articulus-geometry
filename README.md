# Grid Lab · C++ geometry

[Try the interactive demo](https://arunkumar-explorer.github.io/articulus-geometry/) · [Windows build and controls](Articulus/README.md) · [Algorithm notes](Articulus/Documentation/Algorithms.md) · [Tests and screenshots](Articulus/Documentation/Testing.md)

Explore two directions of the same geometry problem on a 20 × 20 grid. **Raster** starts with a circle and finds the dots that represent its boundary. **Fit** starts with dots and estimates a circle or rotated ellipse.

| Raster | Fit |
| --- | --- |
| ![Rasterized circle with its two bounds](Articulus/Documentation/Screenshots/Rasterized.png) | ![Tilted ellipse through selected grid points](Articulus/Documentation/Screenshots/Ellipse.png) |

## Try it

- **Draw a circle.** Press between dots and drag. The center stays where you pressed. Release to see the nearest samples, the original circle in blue and both radial bounds in red.
- **Fit points.** Click dots to toggle them. Press **G** to fit a circle. Load the ellipse example, then switch between **G** and **E** to compare both models on exactly the same points. **C** clears the grid.

## Project layout

The Windows applications in [Articulus](Articulus/) extend the supplied OpenGL/GLUT canvas. Open [Articulus.sln](Articulus/Articulus.sln) using the Win32 configuration. The browser version uses HTML Canvas for display and compiles the same C++ rasterizer and fitters to WebAssembly. Its example controls are specific to the browser.

[The Pages workflow](.github/workflows/pages.yml) runs the 15 native geometry checks, compiles [the browser bridge](web/bridge.cpp) with Emscripten and publishes the static demo. All geometry runs locally in the browser.

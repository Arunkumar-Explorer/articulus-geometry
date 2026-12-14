# Geometry and numerical methods

## One coordinate system for the data

Samples have integer coordinates from 0 to 19 in each direction. The canvas uses pixels with a downward y-axis. The view centers the grid and uses the same pitch along both axes. Subtracting the screen origin and dividing by the pitch maps an input pixel back to a fractional grid position. A resize changes only the view.

Only the selection tool rounds a position to the closest index. It accepts a click within 0.34 grid units of that dot. This leaves a gap between targets so a click in empty space has no effect.

## Problem 1 | Which points represent the circumference?

Each dot owns the square extending half a grid step in both directions. Inside that square, the dot is a nearest neighbor. A dot qualifies when any part of the circumference intersects its square. This definition includes both neighbors for an edge tie and all four for a corner tie. The outer row and column have the same half-step extent as every other row and column.

Let x and y be the absolute horizontal and vertical offsets between the circle center and a sample. The squared distances to the nearest and farthest locations in its square are

```text
near² = max(x - 0.5, 0)² + max(y - 0.5, 0)²
far²  = (x + 0.5)² + (y + 0.5)²
```

Every intermediate distance occurs along a continuous path through the square. Therefore the test is simply whether the squared radius lies in this closed interval. A small tolerance covers floating-point rounding at ties. This avoids skipped cells between angular samples.

For each qualifying dot the algorithm updates the minimum and maximum distances from the original center to the dot itself. These give the two concentric red bounds. The user radius is independent of both. With a tiny circle the bounds can coincide, and a zero-radius bound has no visible circumference. An empty intersection has no bounds. Releasing without a drag clears the result.

During motion only the preview radius changes. Release costs O(N) for N grid positions, exactly 400 cell tests here. A fixed bit per position stores the result. The remaining work space is constant.

## Problem 2 | Circle fitting

For a center c and radius r, the signed radial error of sample p is |p - c| - r. The objective is the sum of squared radial errors. This treats a one-unit miss inside and outside the circle equally.

1. Subtract the sample mean from each point. In the resulting coordinates q, expand the circle equation as 2 q·d + k = |q|². Here d is the center relative to the mean and k is a constant.
2. The centered coordinates sum to zero, so the constant cancels from the two normal equations for d. Solve the resulting 2 by 2 system. A rank failure indicates collinear or coincident data.
3. Add the mean back to d. At a fixed center, differentiating the objective with respect to r gives the arithmetic mean of the distances.
4. Refine center and radius together using the geometric residual. At a point exactly at the center, use zero for the undefined center derivative.

Three non-collinear samples determine a circumcircle. For more samples the algebraic estimate supplies a starting point for geometric minimization.

## Extra credit | Rotated ellipse

An ellipse has five parameters, two center coordinates, two positive semi-axes and an angle. The initial centered conic fixes the trace of its quadratic matrix to two. Each point contributes a row [x² - y², 2xy, 2x, 2y, 1] with target -(x² + y²). A rank-deficient system is rejected. Completing the square gives the center. The two eigenvalues and their directions give the axes and rotation. If the conic is open, the sample covariance supplies an alternative starting ellipse.

For refinement, transform a sample to the local frame and reflect into the first quadrant. For semi-axes a ≥ b and absolute coordinates x, y, the nearest boundary point (u, v) satisfies

```text
u = a² x / (t + a² - b²)
v = b² y / t
(u/a)² + (v/b)² = 1
```

These equations follow by requiring the displacement to be normal to the ellipse. The left side of the last equation decreases with t. Bisection on [0, ax + by] finds the root in 55 steps. Points on the major axis use the limiting solution directly to avoid division by zero. Projecting displacement onto the unit normal gives signed geometric error. Only normal motion contributes to its first derivative.

## Shared solver and limits

For each trial, accumulate the small normal equations from the error gradients. Add diagonal damping and solve with partial pivoting. Accept a step only when it lowers the sum of squared errors. Decrease damping after an improvement and increase it after a rejection. Stop on small improvement, negligible error, excessive damping or 60 trials.

For n selected points and k trials, circle fitting costs O(kn). Ellipse fitting costs O(knb) with b bounded at 55 bisections. The input list uses O(n) storage. The largest linear system has five unknowns.

The nonlinear search is local. Sparse arcs, outliers or almost collinear samples may yield large circles or poorly constrained ellipses. A valid fit can extend outside the viewport. The ellipse solver rejects collapsed axes and limits the major semi-axis to ten grid widths to prevent runaway fits. The display rounds measurements to two decimals while the calculations retain double precision.

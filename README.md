# LBM Diffusion (D2Q4)

A real-time 2D diffusion simulation based on the **Lattice Boltzmann Method (LBM)** with the **D2Q4** lattice scheme, written in C++. The simulation is rendered with SFML and parallelized with OpenMP.

A chamber with solid walls is split by a partition with an opening. The left part starts with a higher concentration (C = 1.0) than the right part (C = 0.97). Over time, the substance flows through the opening and the concentrations equalize.

## Model

Each fluid cell stores four real-valued distribution functions, one per direction (right, up, left, down), in three sets:

- `in` – distributions entering the cell,
- `eq` – local equilibrium distributions,
- `out` – distributions leaving the cell.

Unlike lattice gas automata (LGA), the values are continuous, so the result is smooth and free of statistical noise.

One simulation step consists of two phases.

### 1. Collision (local to each cell)

```
C        = Σ f_i^in                          (concentration)
f_i^eq   = w_i · C,   w_i = 1/4              (equilibrium; no flow in pure diffusion)
f_i^out  = f_i^in + (1/τ) · (f_i^eq − f_i^in) (relaxation towards equilibrium)
```

Collision redistributes the substance between directions inside a cell and does not change the total amount.

### 2. Streaming with bounce-back

```
f_i^in(r + c_i, t + Δt) = f_i^out(r, t)       (move to the neighbour)
f_i^in(r, t + Δt)       = f_ī^out(r, t)       (if the neighbour is a wall, reflect)
```

The same bounce-back rule handles the outer boundary and the partition. Everything outside the grid is treated as a wall, so total concentration is conserved.

Separate `in` and `out` buffers mean that collision and streaming never overwrite data that other cells still need, so the loops can safely run in parallel with OpenMP.

## Default parameters

| Parameter | Value |
|---|---|
| Grid size | 100 × 100 cells |
| Cell size on screen | 8 px |
| Relaxation time τ | 1.5 |
| Initial concentration (left / right) | 1.0 / 0.97 |
| Opening width in the partition | 33 cells |
| Wall thickness | 2 cells |

A larger τ means slower relaxation towards equilibrium. Stability requires τ > 0.5. Equalization time grows with the size of the domain, so a smaller grid and a wider opening make the final state reachable quickly.

## Visualization

Concentration is mapped to colour, from white (low) to dark navy (high). Walls are drawn in light grey. The colour range is `[0.95, 1.0]` by default, so even a small difference of 0.03 is clearly visible.

## Project structure

| File | Role |
|---|---|
| `Core.h / Core.cpp` | `Mesh` (grid state) and `Core` (LBM logic: collision, streaming, initial conditions) |
| `Renderer.h / Renderer.cpp` | Drawing the concentration field with SFML |
| `App.h / App.cpp` | Window, input handling and the main loop |
| `main.cpp` | Entry point |


## Controls

| Key | Action |
|---|---|
| `Space` | Pause / resume (the simulation starts paused) |
| `N` or `→` | Advance a single step while paused |
| `↑` / `↓` | Double / halve the number of steps per frame (1–64) |
| `R` | Restart and run |
| `1` | Test: point source in the left chamber |
| `2` | Test: only the left chamber filled with C = 1.0 |
| `3`, `4` | Default scenario (1.0 / 0.97) |
| `Esc` | Quit |

## Results

<img width="398" height="400" alt="image" src="https://github.com/user-attachments/assets/08544a35-0334-4bfc-b5ef-9bcb97072276" />

<img width="404" height="404" alt="image" src="https://github.com/user-attachments/assets/8a2840f3-935c-49cb-a804-aaa1c26bb820" />


The simulation shows the substance flowing from the higher-concentration left chamber through the opening into the right chamber. The front spreads from the opening, and the concentrations gradually level out until the image is nearly uniform.

"""
Benchmark the C A* library via the ctypes wrapper on a 2000x2000 grid.
Tests both pure-Python list input and NumPy array input.
"""

import time
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

try:
    import numpy as np
    HAS_NUMPY = True
except ImportError:
    HAS_NUMPY = False
    print("NumPy not installed — skipping NumPy test.")

from astar_c import find_path


def make_grid_list(rows, cols):
    """Create a flat list (rows*cols) with a horizontal wall + gap."""
    sizeZ = 1
    total = rows * cols * sizeZ
    grid = [0] * total

    mid = rows // 2
    gap_col = cols // 2
    for c in range(cols):
        if c != gap_col:
            grid[(mid * cols + c) * sizeZ + 0] = 1

    grid[(0 * cols + 0) * sizeZ + 0] = 0
    grid[((rows - 1) * cols + (cols - 1)) * sizeZ + 0] = 0
    return grid


def make_grid_numpy(rows, cols):
    """Create a NumPy int16 array with the same wall pattern."""
    if not HAS_NUMPY:
        return None
    sizeZ = 1
    grid = np.zeros(rows * cols * sizeZ, dtype=np.int16)

    mid = rows // 2
    gap_col = cols // 2
    for c in range(cols):
        if c != gap_col:
            grid[(mid * cols + c) * sizeZ + 0] = 1

    grid[(0 * cols + 0) * sizeZ + 0] = 0
    grid[((rows - 1) * cols + (cols - 1)) * sizeZ + 0] = 0
    return grid


def run_benchmark(label, map_data, rows, cols):
    sizeZ = 1
    start = (0, 0, 0)
    goal = (rows - 1, cols - 1, 0)

    print(f"\n--- {label} ---")
    print(f"Grid: {rows}x{cols}x{sizeZ} ({rows*cols:,} cells)")
    print(f"Start: {start[:2]}  Goal: {goal[:2]}")

    t0 = time.perf_counter()
    path = find_path(map_data, (rows, cols, sizeZ), start, goal)
    t1 = time.perf_counter()

    elapsed = t1 - t0
    print(f"Time: {elapsed:.4f}s ({elapsed*1000:.2f} ms)")
    if path:
        print(f"Path found: {len(path)} steps")
        print(f"First 3: {path[:3]}")
        print(f"Last 3:  {path[-3:]}")
    else:
        print("No path found.")
    return elapsed, path


def main():
    rows, cols = 2000, 2000

    print("=" * 50)
    print("C A* Library Benchmark (via ctypes wrapper)")
    print("=" * 50)

    # Pure Python list
    grid_list = make_grid_list(rows, cols)
    run_benchmark("Pure Python list", grid_list, rows, cols)

    # NumPy array
    if HAS_NUMPY:
        grid_np = make_grid_numpy(rows, cols)
        run_benchmark("NumPy int16 array", grid_np, rows, cols)


if __name__ == "__main__":
    main()

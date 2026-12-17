"""
Python bindings for the C A* library via ctypes.

Supports both pure-Python lists and NumPy arrays for the grid map.
Calls FindPathSimple (10 scalar args, all register/stack-passed correctly via ctypes).
"""

import ctypes
import os

# Try to import numpy (optional)
try:
    import numpy as np
    _HAS_NUMPY = True
except ImportError:
    _HAS_NUMPY = False


_LIB_PATH = os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "..", "bin", "libastar.so"
)

_lib = ctypes.CDLL(_LIB_PATH)

# FindPathSimple signature: 10 args (map + 9 longs + 2 output pointers)
# All 10 scalar args fit in x86-64 registers/stack correctly via ctypes.
_lib.FindPathSimple.argtypes = [
    ctypes.POINTER(ctypes.c_short),   # map
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # sizeX, sizeY, sizeZ
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # startX, startY, startZ
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # goalX, goalY, goalZ
    ctypes.POINTER(ctypes.POINTER(ctypes.c_long)),  # outPath (long **)
    ctypes.POINTER(ctypes.c_long),  # outPathLen (long *)
]
_lib.FindPathSimple.restype = ctypes.c_long  # 0 = success

_lib.FreePath.argtypes = [ctypes.POINTER(ctypes.c_long)]
_lib.FreePath.restype = None


def find_path(map_data, size, start, goal):
    """
    Find a path using the C A* library.

    Args:
        map_data: Flat sequence of short values (0 = free, non-zero = blocked).
                  Can be a Python list, array.array, or NumPy array.
                  Indexed as map[(x*sizeY + y)*sizeZ + z].
        size:     (sizeX, sizeY, sizeZ) grid dimensions.
        start:    (x, y, z) start tuple.
        goal:     (x, y, z) goal tuple.

    Returns:
        List of (x, y, z) tuples, or None if no path.
    """
    sizeX, sizeY, sizeZ = size
    startX, startY, startZ = start
    goalX, goalY, goalZ = goal

    # Convert map data to a c_short array
    if _HAS_NUMPY and isinstance(map_data, np.ndarray):
        # Ensure contiguous int16 array
        arr = np.ascontiguousarray(map_data, dtype=np.int16)
        map_ptr = arr.ctypes.data_as(ctypes.POINTER(ctypes.c_short))
        _map_ref = arr  # keep reference so numpy array isn't GC'd during call
    else:
        flat = list(map_data)
        map_arr = (ctypes.c_short * len(flat))(*flat)
        map_ptr = map_arr
        _map_ref = map_arr  # keep reference

    out_path = ctypes.POINTER(ctypes.c_long)()
    out_len = ctypes.c_long(0)

    ret = _lib.FindPathSimple(
        map_ptr,
        sizeX, sizeY, sizeZ,
        startX, startY, startZ,
        goalX, goalY, goalZ,
        ctypes.byref(out_path),
        ctypes.byref(out_len),
    )

    if ret != 0 or out_len.value <= 0:
        return None

    path_len = out_len.value
    raw = ctypes.cast(
        out_path, ctypes.POINTER(ctypes.c_long * (path_len * 3))
    ).contents

    path = []
    for i in range(path_len):
        path.append((raw[i * 3 + 0], raw[i * 3 + 1], raw[i * 3 + 2]))

    _lib.FreePath(out_path)
    return path


__all__ = ["find_path"]

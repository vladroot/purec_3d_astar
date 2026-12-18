import ctypes
import os

# 1. Load the shared library
lib_path = os.path.abspath(os.path.join(os.path.dirname(__file__), "lib", "libastar.so"))
astar = ctypes.CDLL(lib_path)

# 2. Define C function signatures
# int FindPath(
#     const short *map,
#     long sizeX, long sizeY, long sizeZ,
#     long startX, long startY, long startZ,
#     long goalX, long goalY, long goalZ,
#     long **outPath, long *outPathLen);
astar.FindPath.argtypes = [
    ctypes.POINTER(ctypes.c_short),           # const short *map
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # sizeX, sizeY, sizeZ
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # startX, startY, startZ
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # goalX, goalY, goalZ
    ctypes.POINTER(ctypes.POINTER(ctypes.c_long)), # long **outPath
    ctypes.POINTER(ctypes.c_long),            # long *outPathLen
]
astar.FindPath.restype = ctypes.c_int

# void FreePath(long *path);
astar.FreePath.argtypes = [ctypes.POINTER(ctypes.c_long)]
astar.FreePath.restype = None


def find_path_3d(grid_data, size, start, goal):
    """
    Wrapper around FindPath that safely manages C memory.
    
    :param grid_data: Flat list/sequence of ints (length = sizeX * sizeY * sizeZ)
    :param size: Tuple (sizeX, sizeY, sizeZ)
    :param start: Tuple (startX, startY, startZ)
    :param goal: Tuple (goalX, goalY, goalZ)
    :return: Tuple (status_code, python_list_of_path_values)
    """
    sx, sy, sz = size
    expected_len = sx * sy * sz
    if len(grid_data) != expected_len:
        raise ValueError(f"Expected map of size {expected_len}, got {len(grid_data)}")

    # Convert Python list into a C short array
    MapArrayType = ctypes.c_short * expected_len
    c_map = MapArrayType(*grid_data)

    # Prepare output pointers: long *out_path = NULL; long out_len = 0;
    out_path = ctypes.POINTER(ctypes.c_long)()
    out_len = ctypes.c_long(0)

    # Call FindPath, passing references (&out_path, &out_len)
    status = astar.FindPath(
        c_map,
        sx, sy, sz,
        start[0], start[1], start[2],
        goal[0], goal[1], goal[2],
        ctypes.byref(out_path),
        ctypes.byref(out_len),
    )

    path_result = []
    try:
        # Copy data from C pointer into a native Python list before freeing
        if out_path and out_len.value > 0:
            path_result = [out_path[i] for i in range(3 * out_len.value)]
    finally:
        # Always free the C-allocated buffer if it's non-NULL
        if out_path:
            astar.FreePath(out_path)

    return status, path_result


# --- Example Usage ---
if __name__ == "__main__":
    size = (4, 4, 2)  # 32 cells total
    # 0 = walkable, 1 = obstacle
    grid = [0] * (size[0] * size[1] * size[2])
    grid[5] = 1  # Add a sample obstacle

    start_pos = (0, 0, 0)
    goal_pos = (3, 3, 1)

    status, path = find_path_3d(grid, size, start_pos, goal_pos)
    print(f"Status: {status}")
    print(f"Path ({len(path)} elements): {path}")
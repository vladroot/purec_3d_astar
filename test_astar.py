import ctypes
import os

# Load the shared library
lib_path = os.path.join(os.path.dirname(__file__), "bin/", "libastar.so")
print(lib_path)
lib = ctypes.CDLL(lib_path)

# Define argument and return types
lib.FindPathLibrary.argtypes = [
    ctypes.POINTER(ctypes.c_short),  # map
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # sizeX, sizeY, sizeZ
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # startX, startY, startZ
    ctypes.c_long, ctypes.c_long, ctypes.c_long,  # goalX, goalY, goalZ
    ctypes.POINTER(ctypes.POINTER(ctypes.c_long)),  # outPath (long **)
    ctypes.POINTER(ctypes.c_long),  # outPathLen (long *)
]
lib.FindPathLibrary.restype = ctypes.c_long

lib.FreePath.argtypes = [ctypes.POINTER(ctypes.c_long)]
lib.FreePath.restype = None


def find_path(map_3d, size, start, goal):
    """
    Find a 3D path using the A* shared library.

    Args:
        map_3d: 3D list (or flat list) of short values. 0 = free, non-zero = blocked.
                Indexed as map[x][y][z] or flat[(x*sizeY + y)*sizeZ + z].
        size:   (sizeX, sizeY, sizeZ) grid dimensions.
        start:  (x, y, z) start tuple.
        goal:   (x, y, z) goal tuple.

    Returns:
        List of (x, y, z) tuples representing the path, or None if no path.
    """
    sizeX, sizeY, sizeZ = size
    startX, startY, startZ = start
    goalX, goalY, goalZ = goal

    # Flatten the map if it's nested
    if isinstance(map_3d[0], list):
        flat = []
        for x in range(sizeX):
            for y in range(sizeY):
                for z in range(sizeZ):
                    flat.append(map_3d[x][y][z])
    else:
        flat = list(map_3d)

    # Build c_short array
    map_arr = (ctypes.c_short * len(flat))(*flat)

    out_path = ctypes.POINTER(ctypes.c_long)()
    out_len = ctypes.c_long(0)

    result = lib.FindPathLibrary(
        map_arr,
        sizeX, sizeY, sizeZ,
        startX, startY, startZ,
        goalX, goalY, goalZ,
        ctypes.byref(out_path),
        ctypes.byref(out_len),
    )

    if result != 0 or out_len.value <= 0:
        return None

    # Read back the flat long array
    path_len = out_len.value
    raw = ctypes.cast(out_path, ctypes.POINTER(ctypes.c_long * (path_len * 3))).contents

    path = []
    for i in range(path_len):
        path.append((raw[i * 3 + 0], raw[i * 3 + 1], raw[i * 3 + 2]))

    # Free the C-allocated memory
    lib.FreePath(out_path)

    return path


if __name__ == "__main__":
    # Build a 5x5x2 map matching main.c's HashTableTest
    size = (5, 5, 2)
    # Initialize all to 0 (free)
    map_3d = [[[0 for _ in range(size[2])] for _ in range(size[1])] for _ in range(size[0])]

    # Set obstacles (same pattern as main.c: x != 0 && x % 2 == 0 && z == 0 && y < 5 -> 1)
    for x in range(size[0]):
        for y in range(size[1]):
            for z in range(size[2]):
                if x != 0 and x % 2 == 0 and z == 0 and y < size[1]:
                    map_3d[x][y][z] = 1

    # Extra obstacle from main.c
    map_3d[1][1][1] = 1

    start = (0, 0, 0)
    goal = (3, 4, 0)

    path = find_path(map_3d, size, start, goal)
    if path:
        print("Path found:")
        for p in path:
            print(p)
    else:
        print("No path found.")

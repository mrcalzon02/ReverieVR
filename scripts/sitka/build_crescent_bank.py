"""Fit the game's Float 2 gangway and visible bank to the archived land tiles."""
from collections import Counter, defaultdict
from pathlib import Path
import struct

HEADER = struct.Struct("<8sIIdd")
VERTEX = struct.Struct("<fffBBB")
TRIANGLE = struct.Struct("<III")
# Same local bounds as the authored water surface in DressCrescentDeck.
WEST, SOUTH, EAST, NORTH = -180, -65, 345, 252


def shoreline_chain(tile_folder, east, north):
    """Exterior triangle edges connected to the gangway, merging tile seams."""
    edges = Counter()
    for tile in sorted(Path(tile_folder).glob("terrain-*.sitkam")):
        with tile.open("rb") as mesh:
            _, count, _, tile_east, tile_north = HEADER.unpack(mesh.read(HEADER.size))
            dx, dz = tile_east-east, tile_north-north
            if dx > EAST or dx+512 < WEST or dz < SOUTH or dz-512 > NORTH:
                continue
            vertices = [(x+dx, y, z+dz) for x, y, z, *_ in
                        VERTEX.iter_unpack(mesh.read(count*VERTEX.size))]
            inside = [WEST <= x <= EAST and SOUTH <= z <= NORTH for x, _, z in vertices]
            for a, b, c in TRIANGLE.iter_unpack(mesh.read()):
                for p, q in ((a,b), (b,c), (c,a)):
                    if inside[p] and inside[q]:
                        edges[tuple(sorted((vertices[p], vertices[q])))] += 1
    adjacent = defaultdict(set)
    for (a, b), count in edges.items():
        if count == 1:
            adjacent[a].add(b)
            adjacent[b].add(a)
    # Keep the coast connected to the foot of this one municipal gangway.
    # Interior gaps and separate land masses are outside this visual repair.
    start = min(adjacent, key=lambda p: (p[0]-38.7)**2+(p[2]-216.)**2)
    if (start[0]-38.7)**2+(start[2]-216.)**2 > 8**2:
        raise ValueError("No indexed chart-land edge near the Crescent gangway")
    pending, visited = [start], set()
    while pending:
        p = pending.pop()
        if p not in visited:
            visited.add(p)
            pending.extend(adjacent[p]-visited)
    return sorted((p,q) for p in visited for q in adjacent[p] if p < q)


def fit_crescent_scene(deck, tile_folder):
    """Dress the staged mesh only. The municipal and federal sources stay separate."""
    magic, count, _, east, north = HEADER.unpack_from(deck)
    split = HEADER.size+count*VERTEX.size
    vertices = list(VERTEX.iter_unpack(deck[HEADER.size:split]))
    triangles = list(TRIANGLE.iter_unpack(deck[split:]))
    # The source SHA pins municipal feature 31 as the first four top vertices
    # and four side quads. Lift the game deck and sides together along the ramp.
    for i, (x, y, z, *rgb) in enumerate(vertices[:20]):
        # Project onto the line between the two end-edge midpoints.
        run_x, run_z = 2.7025, 25.323
        t = ((x-36.127)*run_x+(z-192.7425)*run_z)/(run_x*run_x+run_z*run_z)
        rise = 2.05*min(1., max(0., t))
        vertices[i] = (x, y+rise, z, *rgb)

    # This vertical face meets the game's water plane at its own masked land
    # edge. It supplies neither a surveyed cliff face nor a depth sounding.
    for a, b in shoreline_chain(tile_folder, east, north):
        first = len(vertices)
        ax, ay, az = a
        bx, by, bz = b
        if ay <= 0 and by <= 0:
            continue
        if ay*by < 0:
            t = ay/(ay-by)
            crossing = (ax+t*(bx-ax), 0., az+t*(bz-az))
            if ay < 0:
                ax, ay, az = crossing
            else:
                bx, by, bz = crossing
        vertices.extend(((ax, ay, az, 113, 109, 89), (bx, by, bz, 113, 109, 89),
                         (bx, 0., bz, 65, 67, 62), (ax, 0., az, 65, 67, 62)))
        if by > 0:
            triangles.append((first, first+1, first+2))
        if ay > 0:
            triangles.append((first, first+2, first+3))
    result = HEADER.pack(magic, len(vertices), len(triangles), east, north)
    result += b"".join(VERTEX.pack(*v) for v in vertices)
    result += b"".join(TRIANGLE.pack(*t) for t in triangles)
    return result

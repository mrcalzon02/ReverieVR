#!/usr/bin/env python3
"""Seat reviewed OSM building polygons on the exact triangles drawn at Crescent.

Offline authoring only. Requires GDAL's Python bindings. The APK build uses
the checked-in independent ODbL layer and needs only the Python standard library.
"""
import json
import math
import struct
from pathlib import Path

from osgeo import ogr, osr

ROOT = Path(__file__).resolve().parents[2]
DATA = ROOT / 'data/sitka/geography'
FOLDER = DATA / 'crescent-harbor'
TILE = DATA / 'generated/noaa-enc-chart-land-v1/land-tiles/land/terrain-r02-c02.sitkam'
ORIGIN = (480000., 6322900.)


def polygon(points):
    ring = ogr.Geometry(ogr.wkbLinearRing)
    for x, z in points:
        ring.AddPoint_2D(x, z)
    ring.CloseRings()
    surface = ogr.Geometry(ogr.wkbPolygon)
    surface.AddGeometry(ring)
    return surface


def load_ground(path):
    raw = path.read_bytes()
    magic, nv, nt, east, north = struct.unpack_from('<8sIIdd', raw)
    if magic != b'SITKA01\0' or len(raw) != 32 + 15*nv + 12*nt:
        raise ValueError('Invalid Crescent chart-land tile')
    vertices = [(east-ORIGIN[0]+x, north-ORIGIN[1]+z, y)
                for x,y,z,_,_,_ in struct.iter_unpack('<fffBBB', raw[32:32+15*nv])]
    cells = {}
    for indices in struct.iter_unpack('<III', raw[32+15*nv:]):
        tri = [vertices[index] for index in indices]
        cell = (math.floor(min(x for x,z,y in tri)/4),
                math.floor(min(z for x,z,y in tri)/4))
        cells.setdefault(cell, []).append(tri)
    return cells


def foundation(outline, cells):
    """Check full footprint coverage and exact minimum/maximum terrain height."""
    footprint = polygon(outline)
    if not footprint.IsValid() or footprint.GetArea() <= 0:
        raise ValueError('Invalid building polygon')
    x0, x1, z0, z1 = footprint.GetEnvelope()
    heights = []
    covered_area = 0.
    # The integer 4 m grid has the same origin modulo four as the deck.
    for col in range(math.floor(x0/4), math.floor(x1/4)+1):
        for row in range(math.floor(z0/4), math.floor(z1/4)+1):
            for a,b,c in cells.get((col,row), []):
                overlap = footprint.Intersection(polygon([a[:2], b[:2], c[:2]]))
                shape = overlap.GetGeometryName()
                if shape == 'POLYGON':
                    parts = [overlap]
                elif shape in ('MULTIPOLYGON', 'GEOMETRYCOLLECTION'):
                    parts = [part for part in overlap if part.GetGeometryName() == 'POLYGON']
                else:
                    continue
                ax, az, ay = a
                bx, bz, by = (b[i]-a[i] for i in range(3))
                cx, cz, cy = (c[i]-a[i] for i in range(3))
                det = bx*cz-cx*bz
                for part in parts:
                    if part.IsEmpty():
                        continue
                    covered_area += part.GetArea()
                    for x,z,*_ in part.GetGeometryRef(0).GetPoints():
                        u, v = x-ax,z-az
                        heights.append(ay+(by*(u*cz-v*cx)+cy*(v*bx-u*bz))/det)
    if not heights or abs(covered_area-footprint.GetArea()) > .001:
        raise ValueError('Footprint crosses missing chart land')
    return min(heights), max(heights)


def bake():
    osr.UseExceptions()
    ogr.UseExceptions()
    source = json.loads((FOLDER / 'crescent-buildings.geojson').read_text())
    wgs, utm = osr.SpatialReference(), osr.SpatialReference()
    wgs.ImportFromEPSG(4326)
    wgs.SetAxisMappingStrategy(osr.OAMS_TRADITIONAL_GIS_ORDER)
    utm.ImportFromEPSG(32608)
    project = osr.CoordinateTransformation(wgs, utm)
    cells = load_ground(TILE)
    rows = ['SITKA-SHORE-1']
    for feature in source['features']:
        props = feature['properties']
        ring, = feature['geometry']['coordinates']
        if ring[0] != ring[-1] or not 4 <= len(ring) <= 33:
            raise ValueError('Unsupported building exterior')
        points = [(round(x-ORIGIN[0],3), round(z-ORIGIN[1],3))
                  for x,z,_ in project.TransformPoints(ring[:-1])]
        low, high = foundation(points,cells)
        height = props['height_m']
        if not .25 <= height <= 70:
            raise ValueError('Missing or invalid OSM height')
        pair_text = ';'.join(f'{x:.3f},{z:.3f}' for x,z in points)
        if high-low > min(4.5, height*.55):
            raise ValueError('Footprint needs individually stepped massing')
        # A closed retaining skirt extends below the lowest intersecting triangle.
        # The capped slab meets the high side. OSM gives the envelope height;
        # wall and sill treatments remain authored visual approximations.
        base = low-.05
        rows.append(f'P|plinth_{props["way"]}|foundation|{base:.3f}|{high-base:.3f}|{pair_text}')
        rows.append(f'P|osm_{props["way"]}|building|{high:.3f}|{height:.3f}|{pair_text}')
    (FOLDER / 'crescent-buildings.sitkash').write_text('\n'.join(rows)+'\n', encoding='ascii')
    print(f'{(len(rows)-1)//2} footprints seated on the packaged chart-land mesh')


if __name__ == '__main__':
    bake()

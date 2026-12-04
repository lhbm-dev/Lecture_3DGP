"""Bake texture-free title/menu meshes and terrain into Homework 4 binary assets."""
import argparse
import math
from pathlib import Path
import struct

from fontTools.pens.basePen import BasePen
from fontTools.ttLib import TTFont

LABELS = {
    "TitleText": "3D GAME PROGRAMMING 1",
    "NameText": "LEE HYEOUN BEOM",
    "TutorialText": "Tutorial",
    "Level1Text": "Level-1",
    "Level2Text": "Level-2",
    "Level3Text": "Level-3",
    "StartText": "Start",
    "EndText": "End",
    "WinText": "You Win!",
}

def token(s):
    data = s.encode()
    return bytes([len(data)]) + data

def packed(fmt, *xs):
    return struct.pack("<" + fmt, *xs)

class OutlinePen(BasePen):
    def __init__(self, glyphs):
        super().__init__(glyphs)
        self.paths = []
        self.path = []

    def _moveTo(self, point):
        self.path = [point]

    def _lineTo(self, point):
        self.path.append(point)

    def _qCurveToOne(self, control, end):
        start = self.path[-1]
        for i in range(1, 7):
            t = i / 6
            u = 1 - t
            self.path.append(tuple(u*u*a + 2*u*t*b + t*t*c for a,b,c in zip(start, control, end)))

    def _curveToOne(self, c1, c2, end):
        start = self.path[-1]
        for i in range(1, 9):
            t = i / 8
            u = 1 - t
            self.path.append(tuple(u**3*a + 3*u*u*t*b + 3*u*t*t*c + t**3*d for a,b,c,d in zip(start,c1,c2,end)))

    def _closePath(self):
        if len(self.path) > 2:
            self.paths.append(self.path)
        self.path = []

    def _endPath(self):
        self._closePath()

def fill(paths):
    # Nonzero winding; split slabs at crossings as well as original vertices.
    levels = {y for path in paths for _, y in path}
    edges = []
    for path in paths:
        for a, b in zip(path, path[1:] + path[:1]):
            if a[1] == b[1]:
                continue
            lo, hi = sorted((a, b), key=lambda point: point[1])
            slope = (hi[0] - lo[0]) / (hi[1] - lo[1])
            edges.append((lo[1], hi[1], slope, lo[0] - slope*lo[1], 1 if a[1] < b[1] else -1))
    for i, a in enumerate(edges):
        for b in edges[i+1:]:
            if a[2] == b[2]:
                continue
            y = (b[3] - a[3]) / (a[2] - b[2])
            if max(a[0], b[0]) < y < min(a[1], b[1]):
                levels.add(y)
    levels = sorted(levels)
    for y0,y1 in zip(levels,levels[1:]):
        if y1-y0 < 1e-8:
            continue
        yc = (y0+y1)*0.5
        relevant = sorted((e for e in edges if e[0] < yc < e[1]), key=lambda e: e[2]*yc+e[3])
        winding = 0
        for edge in relevant:
            before = winding
            winding += edge[4]
            if not before and winding:
                left = edge
            elif before and not winding:
                a = (left[2]*y0+left[3], y0)
                b = (edge[2]*y0+edge[3], y0)
                c = (edge[2]*y1+edge[3], y1)
                d = (left[2]*y1+left[3], y1)
                if (b[0]-a[0]) * (y1-y0) > 1e-8:
                    yield a,b,c
                if (c[0]-d[0]) * (y1-y0) > 1e-8:
                    yield a,c,d
        assert winding == 0

def make_text(font, phrase):
    glyphs=font.getGlyphSet()
    cmap=font.getBestCmap()
    offset=0
    paths=[]
    for char in phrase:
        name=cmap.get(ord(char))
        if name is None:
            raise ValueError(f"Missing glyph: {char!r}")
        pen=OutlinePen(glyphs)
        glyphs[name].draw(pen)
        paths.append([[(x+offset,y) for x,y in p] for p in pen.paths])
        offset+=font["hmtx"][name][0]
    xys=[(x,y) for region in paths for path in region for x,y in path]
    lo_x,hi_x=min(x for x,y in xys),max(x for x,y in xys)
    lo_y,hi_y=min(y for x,y in xys),max(y for x,y in xys)
    def point(xy, z):
        return ((xy[0]-(lo_x+hi_x)*.5)/(hi_x-lo_x),(xy[1]-(lo_y+hi_y)*.5)/(hi_y-lo_y),z)
    vertices=[]
    normals=[]
    def tri(a,b,c,normal):
        vertices.extend((a,b,c))
        normals.extend((normal,)*3)
    depth=.08
    for region in paths:
        for a,b,c in fill(region):
            tri(point(a,0),point(b,0),point(c,0),(0,0,-1))
            tri(point(a,depth),point(c,depth),point(b,depth),(0,0,1))
        for path in region:
            for a,b in zip(path,path[1:]+path[:1]):
                a0,b0,a1,b1=point(a,0),point(b,0),point(a,depth),point(b,depth)
                dx,dy=b0[0]-a0[0],b0[1]-a0[1]
                length=math.hypot(dx,dy)
                if length<1e-8:
                    continue
                norm=(-dy/length,dx/length,0)
                tri(a0,a1,b1,norm)
                tri(a0,b1,b0,norm)
    return vertices,normals,list(range(len(vertices)))

def height(level,x,z):
    return (1.5+level*.4)*math.sin(x*.075+level)*math.sin(z*.068)

def terrain(level):
    count=41
    points,normals,indices=[],[],[]
    h=lambda x,z: height(level,x,z)
    for row in range(count):
        for col in range(count):
            x,z=-90+col*4.5,-90+row*4.5
            points.append((x,h(x,z),z))
            nx,nz=(h(x-.01,z)-h(x+.01,z))/.02,(h(x,z-.01)-h(x,z+.01))/.02
            mag=math.sqrt(nx*nx+1+nz*nz)
            normals.append((nx/mag,1/mag,nz/mag))
    for row in range(count-1):
        for col in range(count-1):
            i=row*count+col
            indices.extend((i,i+count,i+1,i+1,i+count,i+count+1))
    return points,normals,indices

def cube():
    verts,norms,idx=[],[],[]
    for j in range(3):
        for sign in (-1,1):
            normal=[0]*3
            normal[j]=sign
            start=len(verts)
            for a,b in ((-.5,-.5),(.5,-.5),(.5,.5),(-.5,.5)):
                xyz=[0]*3
                xyz[j]=sign*.5
                xyz[(j+1)%3]=a
                xyz[(j+2)%3]=b
                verts.append(xyz)
                norms.append(normal)
            idx.extend(start+i for i in ((0,1,2,0,2,3) if sign>0 else (0,2,1,0,3,2)))
    return verts,norms,idx

def export(root,name,data,albedo,emissive):
    positions,normals,indices=data
    assert positions and len(positions)==len(normals) and indices and max(indices)<len(positions)
    remap={}
    new_positions,new_normals,new_indices=[],[],[]
    for i in indices:
        key=tuple(round(v,6) for v in (*positions[i], *normals[i]))
        if key not in remap:
            remap[key]=len(new_positions)
            new_positions.append(positions[i])
            new_normals.append(normals[i])
        new_indices.append(remap[key])
    positions,normals,indices=new_positions,new_normals,new_indices
    mins=[min(v[d] for v in positions) for d in range(3)]
    maxs=[max(v[d] for v in positions) for d in range(3)]
    center=[(a+b)*.5 for a,b in zip(mins,maxs)]
    extents=[(b-a)*.5 for a,b in zip(mins,maxs)]
    mesh=bytearray(token("<Mesh>:")+packed("I",len(positions))+token(name))
    mesh+=token("<Bounds>:")+packed("6f",*center,*extents)
    mesh+=token("<Positions>:")+packed("I",len(positions))+b"".join(packed("3f",*v) for v in positions)
    mesh+=token("<Colors>:")+packed("I",0)
    mesh+=token("<Normals>:")+packed("I",len(normals))+b"".join(packed("3f",*v) for v in normals)
    mesh+=token("<TextureCoords>:")+packed("I",0)
    mesh+=token("<Indices>:")+packed("I",len(indices))+packed(f"{len(indices)}I",*indices)+token("</Mesh>")
    model=(token("<Model>:")+token(name)+token("<Nodes>:")+packed("I",1)+token("<Node>:")+packed("ii",0,-1)+token(name)
           + token("<LocalPosition>:")+packed("3f",0,0,0)+token("<LocalRotation>:")+packed("4f",0,0,0,1)
           + token("<LocalScale>:")+packed("3f",1,1,1)+token("<Renderers>:")+packed("I",1)+token("<Renderer>:")+token(name)+token(name))
    material=(token("<Material>:")+token("<AlbedoColor>:")+packed("4f",*albedo,1)
              +token("<EmissiveColor>:")+packed("4f",*emissive,1)+token("<Shader>:")+b"!Resources/Shaders/Standard.hlsl")
    for sub,blob in (("Meshes",mesh),("Models",model),("Materials",material)):
        (root/sub/f"{name}.bin").write_bytes(blob)

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--font",required=True,type=Path)
    parser.add_argument("--font-index",type=int,default=0)
    args=parser.parse_args()
    root=Path(__file__).resolve().parent.parent/"Resources"
    with TTFont(args.font,fontNumber=args.font_index) as font:
        for name,label in LABELS.items():
            mesh=make_text(font,label)
            export(root,name,mesh,(0,0,0),(.94,.97,1))
            if name == "NameText":
                positions,normals,indices=mesh
                for shard in range(8):
                    ps,ns=[],[]
                    for i,j,k in zip(indices[::3],indices[1::3],indices[2::3]):
                        center=(positions[i][0]+positions[j][0]+positions[k][0])/3
                        if min(7,max(0,int((center+.5)*8)))==shard:
                            ps.extend(positions[q] for q in (i,j,k))
                            ns.extend(normals[q] for q in (i,j,k))
                    export(root,f"NameShard{shard}",(ps,ns,list(range(len(ps)))),(0,0,0),(.94,.97,1))
    for level in range(1,4):
        export(root,f"Terrain{level}",terrain(level),(.22,.48,.24),(.02,.035,.01))
    export(root,"ArenaObstacle",cube(),(.35,.35,.42),(.04,.04,.05))
    export(root,"ArenaBurst",cube(),(.8,.19,.02),(1,.3,.02))
    export(root,"ArenaGoal",cube(),(.05,.72,.1),(.08,.35,.08))
    (root/"Materials"/"ArenaShield.bin").write_bytes(
        token("<Material>:")+token("<AlbedoColor>:")+packed("4f",.08,.36,.72,1)
        +token("<EmissiveColor>:")+packed("4f",.05,.32,.58,1)
        +token("<Shader>:")+b"!Resources/Shaders/Standard.hlsl")

if __name__ == "__main__":
    main()

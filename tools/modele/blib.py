# -*- coding: utf-8 -*-
"""Biblioteka do modelowania broni, przedmiotow i detali map w Blenderze (modul bpy).
Wspolrzedne w skryptach sa wspolrzednymi GRY (metry): -z do przodu, +y w gore, x w prawo.
Eksport glTF (patrz gltf.h): wierzcholek gry (x,y,z) trafia do Blendera jako (-x, z, y), eksporter robi z tego
glTF (-x, y, -z), a gra obraca model o 180 stopni wokol Y, czyli dostaje z powrotem (x,y,z)."""
import bpy, bmesh, math, os
from mathutils import Vector, Matrix

MATS = {   # nazwa: (kolor liniowy, chropowatosc). Uwaga: w nazwach materialow nie ma slow eye/hair/skin/body/head/face (silnik rozpoznaje po nich rodzaj)
    'steel':   ((0.060, 0.063, 0.072), 0.42),   # oksydowana stal
    'steel2':  ((0.020, 0.021, 0.025), 0.55),   # ciemniejsza, zamki i drobiazgi
    'bright':  ((0.46, 0.47, 0.50), 0.28),      # stal nierdzewna / chrom
    'poly':    ((0.016, 0.016, 0.018), 0.72),   # czarny polimer
    'polygrey':((0.060, 0.062, 0.066), 0.70),
    'tan':     ((0.40, 0.30, 0.17), 0.68),      # polimer FDE
    'olive':   ((0.10, 0.13, 0.065), 0.70),
    'wood':    ((0.20, 0.075, 0.025), 0.55),
    'wooddark':((0.09, 0.034, 0.012), 0.55),
    'brass':   ((0.70, 0.42, 0.10), 0.30),
    'rubber':  ((0.008, 0.008, 0.009), 0.9),
    'lens':    ((0.04, 0.12, 0.30), 0.05),
    'red':     ((0.55, 0.03, 0.02), 0.5),
    'white':   ((0.80, 0.80, 0.78), 0.6),
    'yellow':  ((0.80, 0.60, 0.05), 0.5),
    'blue':    ((0.05, 0.12, 0.45), 0.5),
    'khaki':   ((0.18, 0.15, 0.08), 0.75),
    'green':   ((0.05, 0.16, 0.05), 0.6),
    'black':   ((0.003, 0.003, 0.004), 0.8),
}
_mat_cache = {}
def material(name):
    if name in _mat_cache: return _mat_cache[name]
    m = bpy.data.materials.new('m_' + name)
    m.use_nodes = True
    col, rough = MATS[name]
    b = m.node_tree.nodes['Principled BSDF']
    b.inputs['Base Color'].default_value = (col[0], col[1], col[2], 1)
    b.inputs['Roughness'].default_value = rough
    m.diffuse_color = (col[0], col[1], col[2], 1)
    _mat_cache[name] = m
    return m

def B(x, y, z): return Vector((-x, z, y))     # wspolrzedne gry -> Blender

def rotx(deg): return Matrix.Rotation(math.radians(deg), 4, 'X')
def roty(deg): return Matrix.Rotation(math.radians(deg), 4, 'Y')
def rotz(deg): return Matrix.Rotation(math.radians(deg), 4, 'Z')
def trans(x, y, z): return Matrix.Translation(Vector((x, y, z)))

class Part:
    """jedna nazwana czesc (obiekt w glTF), np. AK.mag; kazda ruchoma czesc to osobny obiekt"""
    def __init__(self, model, name):
        self.model, self.name = model, name
        self.bm = bmesh.new()
        self.slots = []
        self.mat_name = 'steel'
        self.bev = 0.0015
        self.xf = Matrix.Identity(4)      # biezace przeksztalcenie (w ukladzie gry), uzywane przez wszystkie ksztalty

    def m(self, name, bev=None):
        self.mat_name = name
        if bev is not None: self.bev = bev
        return self

    def _slot(self):
        if self.mat_name not in self.slots: self.slots.append(self.mat_name)
        return self.slots.index(self.mat_name)

    def _put(self, src, xf, bev, smooth=True):
        """przenosi gotowa siatke src (wspolrzedne gry) do czesci; xf: macierz lokalna ksztaltu"""
        M = self.xf @ xf
        for v in src.verts: v.co = M @ v.co
        if bev and bev > 0:
            edges = [e for e in src.edges if len(e.link_faces) == 2 and e.calc_face_angle(0) > math.radians(30)]
            if edges:
                bmesh.ops.bevel(src, geom=edges, offset=bev, segments=1, affine='EDGES' if False else 'EDGES', profile=0.5) if False else \
                    bmesh.ops.bevel(src, geom=edges, offset=bev, segments=2, profile=0.55, affect='EDGES')
        slot = self._slot()
        vm = {}
        for v in src.verts: vm[v] = self.bm.verts.new(B(v.co.x, v.co.y, v.co.z))
        for f in src.faces:
            try:
                nf = self.bm.faces.new([vm[v] for v in f.verts])
            except ValueError:
                continue
            nf.material_index = slot; nf.smooth = True
        src.free()

    # ------------------------------------------------------------ ksztalty
    def box(self, c, s, rx=0, bev=None, taper=None):
        """prostopadloscian o srodku c, rozmiarach s=(w,h,d), obrocony o rx stopni wokol X (pochylone chwyty); taper=(sx,sy): zwezenie tylnej sciany"""
        src = bmesh.new()
        bmesh.ops.create_cube(src, size=1.0)
        for v in src.verts:
            v.co = Vector((v.co.x * s[0], v.co.y * s[1], v.co.z * s[2]))
        if taper:
            for v in src.verts:
                if v.co.z > 0: v.co.x *= taper[0]; v.co.y *= taper[1]
        self._put(src, trans(*c) @ rotx(rx), self.bev if bev is None else bev)
        return self

    def prof(self, pts, x0, x1, bev=None, closed=True):
        """sylwetka z boku: wielokat (z, y) wyciagniety wzdluz osi X od x0 do x1"""
        src = bmesh.new()
        a = [src.verts.new(Vector((x0, y, z))) for (z, y) in pts]
        b = [src.verts.new(Vector((x1, y, z))) for (z, y) in pts]
        n = len(pts)
        try: src.faces.new(a[::-1])
        except ValueError: pass
        try: src.faces.new(b)
        except ValueError: pass
        for i in range(n):
            j = (i + 1) % n
            try: src.faces.new([a[i], a[j], b[j], b[i]])
            except ValueError: pass
        bmesh.ops.recalc_face_normals(src, faces=src.faces)
        self._put(src, Matrix.Identity(4), self.bev if bev is None else bev)
        return self

    def cyl(self, a, b, r0, r1=None, seg=16, caps=True, bev=0):
        """walec / ostroslup sciety od a do b (punkty w ukladzie gry); promienie r0 przy a i r1 przy b"""
        a, b = Vector(a), Vector(b)
        if r1 is None: r1 = r0
        d = b - a; L = d.length
        if L < 1e-6: return self
        src = bmesh.new()
        bmesh.ops.create_cone(src, cap_ends=caps, cap_tris=False, segments=seg, radius1=r0, radius2=r1, depth=L)
        # create_cone: os Z, radius1 na dole (z=-L/2)
        q = Vector((0, 0, 1)).rotation_difference(d.normalized()).to_matrix().to_4x4()
        self._put(src, trans(*((a + b) / 2)) @ q, bev)
        return self

    def lathe(self, a, b, rings, seg=16, bev=0):
        """bryla obrotowa wzdluz osi a->b; rings: (t 0..1, promien), kolejne pierscienie laczone stozkami"""
        a, b = Vector(a), Vector(b)
        for (t0, r0), (t1, r1) in zip(rings, rings[1:]):
            p0 = a + (b - a) * t0; p1 = a + (b - a) * t1
            if (p1 - p0).length > 1e-6: self.cyl(p0, p1, r0, r1, seg, caps=(t0 == rings[0][0] or t1 == rings[-1][0]))
        return self

    def ell(self, c, r, seg=16, rings=10):
        src = bmesh.new()
        bmesh.ops.create_uvsphere(src, u_segments=seg, v_segments=rings, radius=1.0)
        for v in src.verts: v.co = Vector((v.co.x * r[0], v.co.y * r[1], v.co.z * r[2]))
        self._put(src, trans(*c), 0)
        return self

    def arc(self, cz, cy, r_in, r_out, a0, a1, x0, x1, n=8, bev=None):
        """luk w plaszczyznie (z,y): pierscien od r_in do r_out, katy a0..a1 (stopnie, 0 = +z, 90 = +y), wyciagniety wzdluz X"""
        top = [(cz + r_out * math.cos(math.radians(a0 + (a1 - a0) * i / n)), cy + r_out * math.sin(math.radians(a0 + (a1 - a0) * i / n))) for i in range(n + 1)]
        bot = [(cz + r_in * math.cos(math.radians(a0 + (a1 - a0) * i / n)), cy + r_in * math.sin(math.radians(a0 + (a1 - a0) * i / n))) for i in range(n, -1, -1)]
        return self.prof(top + bot, x0, x1, bev)

    def strip(self, path, t, x0, x1, bev=None, closed=False):
        """pas o stalej grubosci t wzdluz sciezki (z, y), wyciagniety wzdluz X (kabłąk spustu, magazynek, haczyki)"""
        n = len(path); L = []; R = []
        for i, (z, y) in enumerate(path):
            if i == 0: dz, dy = path[1][0] - z, path[1][1] - y
            elif i == n - 1: dz, dy = z - path[i - 1][0], y - path[i - 1][1]
            else: dz, dy = path[i + 1][0] - path[i - 1][0], path[i + 1][1] - path[i - 1][1]
            l = math.hypot(dz, dy) or 1; nz, ny = -dy / l, dz / l
            L.append((z + nz * t / 2, y + ny * t / 2)); R.append((z - nz * t / 2, y - ny * t / 2))
        return self.prof(L + R[::-1], x0, x1, bev)

    def sym(self, fn):
        """wywoluje fn(sx) dla lewej i prawej strony (sx = -1, +1)"""
        for sx in (-1, 1): fn(sx)
        return self

class Model:
    def __init__(self, name):
        self.name = name
        self.parts = []
    def part(self, pname):
        p = Part(self, '%s.%s' % (self.name, pname))
        self.parts.append(p)
        return p

def finish(models, smooth_deg=38):
    """tworzy obiekty Blendera z czesci"""
    objs = []
    for mo in models:
        for p in mo.parts:
            if len(p.bm.faces) == 0: continue
            bm = p.bm
            bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=1e-5)
            bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
            for e in bm.edges:
                if len(e.link_faces) == 2:
                    e.smooth = e.calc_face_angle(0) < math.radians(smooth_deg)
            for f in bm.faces: f.smooth = True
            me = bpy.data.meshes.new(p.name)
            bm.to_mesh(me); bm.free()
            for s in p.slots: me.materials.append(material(s))
            ob = bpy.data.objects.new(p.name, me)
            bpy.context.scene.collection.objects.link(ob)
            objs.append(ob)
    return objs

def reset():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    _mat_cache.clear()

def export_glb(path, objs=None):
    for o in bpy.context.scene.objects: o.select_set(o in objs if objs else True)
    bpy.ops.export_scene.gltf(filepath=path, export_format='GLB', use_selection=bool(objs), export_apply=True, export_yup=True,
                              export_materials='EXPORT', export_image_format='NONE', export_cameras=False, export_lights=False)

def render(path, objs, view='side', res=(900, 450), center=None, size=1.0, samples=24):
    """podglad: renderuje wskazane obiekty (reszte chowa); view: side / top / front / persp"""
    sc = bpy.context.scene
    for o in sc.objects:
        if o.type == 'MESH': o.hide_render = o not in objs
    for o in list(sc.objects):
        if o.type in ('CAMERA', 'LIGHT'): bpy.data.objects.remove(o, do_unlink=True)
    if sc.world is None: sc.world = bpy.data.worlds.new('w')
    sc.world.use_nodes = True
    bg = sc.world.node_tree.nodes['Background']; bg.inputs[0].default_value = (0.20, 0.22, 0.26, 1); bg.inputs[1].default_value = 0.35
    c = Vector(B(*center)) if center else Vector((0, 0, 0))
    cam = bpy.data.cameras.new('c'); co = bpy.data.objects.new('c', cam); sc.collection.objects.link(co); sc.camera = co
    if view == 'persp':
        cam.type = 'PERSP'; cam.lens = 60
        co.location = c + Vector((-1.0, -1.4, 0.7)) * size * 0.6
        d = (c - co.location); co.rotation_euler = d.to_track_quat('-Z', 'Y').to_euler()
    else:
        cam.type = 'ORTHO'; cam.ortho_scale = size
        dirs = {'side': (1, 0, 0), 'top': (0, 0, 1), 'front': (0, -1, 0)}   # w ukladzie Blendera: gra x -> -X, gra z -> Y, gra y -> Z; widok z boku = z prawej gry = z -X Blendera
        v = Vector(dirs[view]) * 3
        if view == 'side': v = Vector((-3, 0, 0))
        co.location = c + v
        up = 'Y' if view != 'top' else 'Y'
        co.rotation_euler = (c - co.location).to_track_quat('-Z', 'Y').to_euler()
    for loc, en in (((-2, -2, 3), 4.0), ((2, 2, 2), 1.8), ((0, 3, -1), 1.2)):
        ld = bpy.data.lights.new('l', 'SUN'); ld.energy = en; lo = bpy.data.objects.new('l', ld); sc.collection.objects.link(lo)
        lo.rotation_euler = (-Vector(loc)).to_track_quat('-Z', 'Y').to_euler()
    sc.render.engine = 'CYCLES'; sc.cycles.device = 'CPU'; sc.cycles.samples = samples
    sc.render.resolution_x, sc.render.resolution_y = res
    sc.render.filepath = path; sc.render.image_settings.file_format = 'PNG'
    sc.cycles.use_denoising = False
    bpy.ops.render.render(write_still=True)

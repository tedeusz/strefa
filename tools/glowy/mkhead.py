exec(open("/home/claude/mh/mpfbinit.py").read())
import json, math, bmesh, os, sys
CH = json.load(open("/home/claude/mh/chars.json"))
TG = "/home/claude/mh/mpfb2/src/mpfb/data/targets"
EYES = "/home/claude/mh/userdata/data/eyes/high-poly/high-poly.mhclo"
OUT = "/home/claude/mh/heads"; os.makedirs(OUT, exist_ok=True)

def rnd(i, k):
    v = math.sin(i * 12.9898 + k * 78.233) * 43758.5453
    return v - math.floor(v)
def clamp(x, a, b): return max(a, min(b, x))

# (katalog, nazwa bazowa bez -incr/-decr, amplituda, czy para l-/r-)
FEATURES = [
 ("nose","nose-scale-horiz",0.7,0),("nose","nose-scale-vert",0.6,0),("nose","nose-scale-depth",0.6,0),
 ("nose","nose-point-up",0.0,0),  # placeholder (up/down to osobne pliki)
 ("nose","nose-flaring",0.6,0),("nose","nose-nostrils-width",0.5,0),("nose","nose-hump",0.5,0),("nose","nose-greek",0.4,0),("nose","nose-width1",0.4,0),
 ("mouth","mouth-scale-horiz",0.6,0),("mouth","mouth-upperlip-volume",0.7,0),("mouth","mouth-lowerlip-volume",0.7,0),("mouth","mouth-cupidsbow",0.5,0),("mouth","mouth-laugh-lines",0.4,0),("mouth","mouth-scale-vert",0.4,0),
 ("chin","chin-width",0.7,0),("chin","chin-prominent",0.6,0),("chin","chin-height",0.6,0),("chin","chin-prognathism",0.4,0),("chin","chin-cleft",0.4,0),
 ("cheek","cheek-bones",0.7,1),("cheek","cheek-volume",0.6,1),
 ("forehead","forehead-scale-vert",0.6,0),("forehead","forehead-temple",0.5,0),("forehead","forehead-nubian",0.5,0),
 ("ears","ear-scale",0.6,1),("ears","ear-flap",0.5,1),("ears","ear-wing",0.5,1),("ears","ear-lobe",0.5,1),
 ("eyes","eye-scale",0.5,1),("eyes","eye-height1",0.5,1),("eyes","eye-height2",0.4,1),("eyes","eye-bag",0.4,1),("eyes","eye-eyefold-down",0.0,1),
 ("head","head-scale-vert",0.4,0),("head","head-scale-horiz",0.4,0),
]
SHAPES = ["head-oval","head-round","head-square","head-rectangular","head-triangular","head-invertedtriangular","head-diamond"]

def build(i, tag=None):
    c = CH[i]
    for o in list(bpy.data.objects): bpy.data.objects.remove(o, do_unlink=True)
    for m in list(bpy.data.meshes):
        if m.users == 0: bpy.data.meshes.remove(m)
    h = HumanService.create_human(mask_helpers=False, detailed_helpers=False)
    r, g, b = c["skin"]; lum = 0.3*r + 0.59*g + 0.11*b
    afr = clamp((175 - lum) / 85.0, 0, 1)
    asi = (1 - afr) * (0.08 + 0.35 * rnd(i, 20)) * (1 if lum < 215 else 0.25)
    cau = max(0.0, 1 - afr - asi)
    age = {0: 0.50 + 0.08*rnd(i,21), 1: 0.63 + 0.07*rnd(i,21), 2: 0.82 + 0.08*rnd(i,21)}[c["age"]]
    wt = {0: 0.50, 1: 0.25, 2: 0.78}[c["build"]]
    mu = {0: 0.50, 1: 0.30, 2: 0.62}[c["build"]]
    P = HumanObjectProperties
    for k, v in [("gender", 0.0 if c["female"] else 1.0), ("age", age), ("muscle", mu), ("weight", wt), ("african", afr), ("asian", asi), ("caucasian", cau)]:
        P.set_value(k, v, entity_reference=h)
    TargetService.reapply_macro_details(h)
    # kszalt glowy
    shp = SHAPES[int(rnd(i, 30) * len(SHAPES)) % len(SHAPES)]
    TargetService.load_target(h, os.path.join(TG, "head", shp + ".target.gz"), weight=0.25 + 0.45 * rnd(i, 31))
    for n, (d, base, amp, pair) in enumerate(FEATURES):
        if amp <= 0: continue
        w = (rnd(i, 100 + n) - 0.5) * 2 * amp
        if abs(w) < 0.06: continue
        suff = "-incr" if w > 0 else "-decr"
        names = [base] if not pair else ["l-" + base, "r-" + base]
        for nm in names:
            p = os.path.join(TG, d, nm + suff + ".target.gz")
            if os.path.exists(p): TargetService.load_target(h, p, weight=abs(w))
    # nos: gora/dol
    w = (rnd(i, 99) - 0.5) * 1.4
    p = os.path.join(TG, "nose", "nose-point-" + ("up" if w > 0 else "down") + ".target.gz")
    if os.path.exists(p): TargetService.load_target(h, p, weight=abs(w))
    for nm in ("l-eye-height1-incr","r-eye-height1-incr","l-eye-height2-incr","r-eye-height2-incr","l-eye-scale-incr","r-eye-scale-incr"):
        p = os.path.join(TG, "eyes", nm + ".target.gz")
        if os.path.exists(p): TargetService.load_target(h, p, weight=0.55 if "scale" not in nm else 0.35)
    bpy.context.view_layer.objects.active = h; h.select_set(True)
    bpy.ops.object.shape_key_remove(all=True, apply_mix=True)
    eyes = HumanService.add_mhclo_asset(EYES, h, asset_type="Eyes", material_type="MAKESKIN")
    # glowa: wierzcholki grupy body powyzej ciecia
    me = h.data; vg = {g.name: g.index for g in h.vertex_groups}["body"]
    zmax = max(v.co.z for v in me.vertices)
    cut = zmax - 0.285
    bm = bmesh.new(); bm.from_mesh(me)
    dl = bm.verts.layers.deform.verify()
    lipg = {g.name: g.index for g in h.vertex_groups}.get('lips')
    cl = bm.verts.layers.float_color.new('Col')
    for v in bm.verts:
        w = v[dl].get(lipg, 0.0) if lipg is not None else 0.0
        v[cl] = (1.0, 1.0 - 0.42*w, 1.0 - 0.38*w, 1.0)
    kill = [v for v in bm.verts if (vg not in v[dl]) or v.co.z < cut]
    bmesh.ops.delete(bm, geom=kill, context='VERTS')
    for v in [v for v in bm.verts if not v.link_faces]: bm.verts.remove(v)
    for f in bm.faces: f.smooth = True
    hm = bpy.data.meshes.new("HeadMesh"); bm.to_mesh(hm); bm.free()
    ho = bpy.data.objects.new("Head", hm); bpy.context.collection.objects.link(ho)
    sk = bpy.data.materials.new("skin"); ho.data.materials.append(sk)
    em = eyes.data; em.materials.clear(); emat = bpy.data.materials.new("eyes"); em.materials.append(emat)
    for p_ in em.polygons: p_.use_smooth = True
    for o in list(bpy.data.objects):
        if o not in (ho, eyes): bpy.data.objects.remove(o, do_unlink=True)
    for o in bpy.data.objects: o.select_set(o in (ho, eyes))
    bpy.context.view_layer.objects.active = ho
    path = os.path.join(OUT, "h%02d.glb" % i if tag is None else tag)
    bpy.ops.export_scene.gltf(filepath=path, export_format='GLB', use_selection=True, export_apply=True, export_image_format='NONE', export_skins=False, export_animations=False, export_yup=True, export_cameras=False, export_lights=False, export_vertex_color='ACTIVE', export_active_vertex_color_when_no_material=True)
    xs=[v.co.x for v in hm.vertices]; ys=[v.co.y for v in hm.vertices]; zs=[v.co.z for v in hm.vertices]
    print("HEAD", i, c["name"], "verts", len(hm.vertices), "dim x %.3f y %.3f z %.3f" % (max(xs)-min(xs), max(ys)-min(ys), max(zs)-min(zs)), "zmax %.3f" % zmax, "size", os.path.getsize(path))

if __name__ == "__main__":
    ids = [int(x) for x in sys.argv[sys.argv.index("--")+1:]] if "--" in sys.argv else [0, 3, 9, 14, 22, 27]
    for i in ids: build(i)

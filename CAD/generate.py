"""Preliminary DeskBuddy enclosure. Run with Python and cadquery 2.8.
All dimensions are mm. Front is z=0, rear is z=SIZE.
"""
from pathlib import Path
import cadquery as cq

OUT = Path(__file__).resolve().parent / "exports"
OUT.mkdir(exist_ok=True)
SIZE = 60.0
WALL = 2.4
COVER = 2.4
TOUCH_WALL = 1.5
SCREEN = (22.4, 11.6)
SCREEN_CENTER = (30, 39)
USB_CENTER = (42, 42.5)
USB_OPEN = (13.0, 9.0)
BATTERY_BAY = (27.5, 39.5, 11.5)  # free space between rails
BATTERY_BAY_ORIGIN = (4.5, 6.5, 19.5)
BATTERY_ORIGIN = (5.5, 8, 20.5)
BATTERY_PACK = (25, 35, 9)  # provisional envelope, replace after measurement
OLED_PCB = (27.8, 27.3, 4.3)
XIAO_PCB = (17.8, 21, 5)  # full module height, excluding wires
TOUCH_PCB = (15, 11, 4)
SHT_PCB = (14.82, 9.75, 4)  # height including pins assumed
assert SIZE <= 60, "Maximum requested cube size is 60 mm"
bx, by, bz = BATTERY_BAY_ORIGIN
bw, bl, bd = BATTERY_BAY
assert all(p >= b for p,b in zip(BATTERY_ORIGIN,BATTERY_BAY_ORIGIN))
assert all(p+d <= b+v for p,d,b,v in zip(BATTERY_ORIGIN,BATTERY_PACK,BATTERY_BAY_ORIGIN,BATTERY_BAY))
ol = SCREEN_CENTER[0]-OLED_PCB[0]/2
orr = SCREEN_CENTER[0]+OLED_PCB[0]/2
ob = SCREEN_CENTER[1]-OLED_PCB[1]/2

def box(x, y, z, dx, dy, dz):
    return cq.Workplane("XY").box(dx, dy, dz, centered=(False, False, False)).translate((x,y,z))

def bore_x(x, y, z, radius, length):
    return cq.Workplane("YZ", origin=(x,y,z)).circle(radius).extrude(length)

def bore_z(x, y, z, radius, length):
    return cq.Workplane("XY", origin=(x,y,z)).circle(radius).extrude(length)

def centered_cut(cx, cy, z, width, height, depth):
    return box(cx-width/2, cy-height/2, z, width, height, depth)

rear = SIZE-COVER
shell = box(0,0,0,SIZE,SIZE,rear)
shell = shell.cut(box(WALL,WALL,WALL,SIZE-2*WALL,SIZE-2*WALL,rear-WALL+1))
# Flush removable bezel recess and the clear viewing opening.
shell = shell.cut(centered_cut(*SCREEN_CENTER,-0.1,32.2,21.2,1.4))
shell = shell.cut(centered_cut(*SCREEN_CENTER,-0.1,*SCREEN,WALL+0.2))
# Touch electrode lies behind an unbroken thin front wall.
shell = shell.cut(centered_cut(22,12,TOUCH_WALL,TOUCH_PCB[0]+1.4,TOUCH_PCB[1]+1.4,WALL-TOUCH_WALL+0.1))
# Page button guide and recessed cap.
shell = shell.cut(bore_z(43,12,-0.1,1.75,WALL+0.2))
shell = shell.cut(bore_z(43,12,-0.1,3.3,1.9))
# Side ventilation for the SHT40, away from the controller.
for z in (7,9.5,12,14.5):
    shell = shell.cut(box(-0.1,39,z,WALL+0.2,13,1))
# Buzzer grille and slide-switch actuator slot on right wall.
for y,z in ((15,23),(12,23),(18,23),(15,20),(15,26)):
    shell = shell.cut(bore_x(SIZE-WALL-0.1,y,z,0.85,WALL+0.2))
shell = shell.cut(box(SIZE-WALL-0.1,31.5,39,WALL+0.2,3,8))
# OLED edge guides, with 0.2 mm clearance to a 27.8 mm PCB.
for x in (ol-1.8,orr+0.2):
    shell = shell.union(box(x,ob-0.15,WALL,1.6,OLED_PCB[1]+0.3,OLED_PCB[2]+2.3))
# Button PCB seat and support. Attach the small PCB with removable tape.
shell = shell.union(box(39,8,9,10,8,1))
shell = shell.union(box(49,8,WALL,2,8,10-WALL))
shell = shell.cut(box(46,12.5,8.9,3,5,1.2))  # button lead exit
# SHT40 support at the end of its vent bay.
shell = shell.union(box(WALL,37,6,4,2,10))
# Open battery tray. No cover, spring or screw bears on the pouch.
shell = shell.union(box(WALL,by-1.5,bz-1,bx+bw+1.5-WALL,bl+1.5,1))
shell = shell.union(box(bx-1.5,by-1.5,bz,1.5,bl+1.5,bd))
shell = shell.union(box(bx+bw,by-1.5,bz,1.5,bl+1.5,bd))
shell = shell.union(box(bx,by-1.5,bz,bw,1.5,6))
# XIAO edge rails and right-wall ribs. Board lies in the x-z plane.
shell = shell.union(box(31.5,WALL,37,1.6,40-WALL,17.5))
shell = shell.union(box(33.1,38.4,37,1.4,1.6,17.5))
shell = shell.union(box(50.9,37.6,37,1.6,2.4,17.5))
shell = shell.union(box(49.5,38.4,37,1.4,1.6,17.5))
for z in (38,51):
    shell = shell.union(box(52.5,37.6,z,SIZE-WALL-52.5,2.4,3))
# Buzzer and switch mounting ledges, outside their reference envelopes.
shell = shell.union(box(53,7,WALL+13,4.6,1.5,6))
shell = shell.union(box(53,21.5,WALL+13,4.6,1.5,6))
shell = shell.union(box(54.5,29,37,3.1,2,12))
shell = shell.union(box(54.5,35.5,37,3.1,2,12))
# Rear cover screw bosses and blind pilot holes for M2 screws.
bosses = [(5.5,5.5),(54.5,5.5),(5.5,54.5),(54.5,54.5)]
for x,y in bosses:
    shell = shell.union(bore_z(x,y,rear-9,3.5,9))
    shell = shell.cut(bore_z(x,y,rear-7,0.8,7.1))

cover = box(0,0,0,SIZE,SIZE,COVER)
cover = cover.cut(centered_cut(*USB_CENTER,-0.1,*USB_OPEN,COVER+0.2))
for x,y in bosses:
    cover = cover.cut(bore_z(x,y,-0.1,1.2,COVER+0.2))
    cover = cover.cut(bore_z(x,y,COVER-0.8,2.1,0.9))
# Small rear vents separate from USB.
for x in (10,13,16,19):
    cover = cover.cut(box(x,49,-0.1,1,5,COVER+0.2))

bezel = centered_cut(*SCREEN_CENTER,0,31.8,20.8,1.2)
bezel = bezel.cut(centered_cut(*SCREEN_CENTER,-0.1,*SCREEN,1.4))
plunger = bore_z(0,0,0,3,1)
plunger = plunger.union(bore_z(0,0,1,1.55,2.2))

parts = {"front-shell":shell, "back-cover":cover, "screen-bezel":bezel, "page-plunger":plunger}
for name, shape in parts.items():
    solids = shape.solids().vals()
    assert len(solids)==1 and solids[0].isValid(), (name,len(solids))
    cq.exporters.export(shape,str(OUT/(name+".step")))
    cq.exporters.export(shape,str(OUT/(name+".stl")),tolerance=0.05,angularTolerance=0.1)
    print(name, "volume", round(solids[0].Volume(),2))

assembly = cq.Assembly(name="DeskBuddy-preliminary")
assembly.add(shell,name="front-shell",color=cq.Color(0.65,0.72,0.8))
assembly.add(cover,name="back-cover",loc=cq.Location(cq.Vector(0,0,rear)),color=cq.Color(0.5,0.56,0.65))
assembly.add(bezel,name="screen-bezel",color=cq.Color(0.15,0.18,0.22))
assembly.add(plunger,name="page-plunger",loc=cq.Location(cq.Vector(43,12,0.1)),color=cq.Color(0.8,0.6,0.25))
assembly.save(str(OUT/"assembly.step"))

# Approximate component envelopes for a visual fit review. These are not
# printable parts or manufacturer models. The board envelope excludes USB
# connector protrusions and wiring, which need a physical mock-up.
refs = {
    "OLED": box(ol,ob,2.6,*OLED_PCB),
    "touch": box(22-TOUCH_PCB[0]/2,12-TOUCH_PCB[1]/2,TOUCH_WALL,*TOUCH_PCB),
    "SHT40": box(2.4,39,6,SHT_PCB[2],SHT_PCB[0],SHT_PCB[1]),
    "battery": box(*BATTERY_ORIGIN,*BATTERY_PACK),
    "XIAO": box(33.1,40,36.6,XIAO_PCB[0],XIAO_PCB[2],XIAO_PCB[1]),
    "button": box(40,9,3.4,6,6,5.5),
    "buzzer": bore_x(53,15,23,6.1,3.5),
    "switch": box(53.6,31.1,38.7,3.9,4.3,8.6),
    "antenna": box(11,56.8,7,37.4,0.8,17.5),
}
fit = cq.Assembly(name="fit-check")
fit.add(shell,name="shell",color=cq.Color(0.65,0.72,0.8,0.45))
fit.add(cover,name="cover",loc=cq.Location(cq.Vector(0,0,rear)),color=cq.Color(0.5,0.56,0.65,0.35))
fit.add(bezel,name="bezel",color=cq.Color(0.15,0.18,0.22))
fit.add(plunger,name="plunger",loc=cq.Location(cq.Vector(43,12,0.1)))
for name, ref in refs.items():
    interference = ref.intersect(shell).val().Volume() if ref.intersect(shell).solids().vals() else 0
    print("envelope",name,"shell overlap mm3",round(interference,4))
    fit.add(ref,name=name,color=cq.Color(0.85,0.55,0.2,0.65))
names = list(refs)
for i, a in enumerate(names):
    for b in names[i+1:]:
        overlap = refs[a].intersect(refs[b]).solids().vals()
        if overlap:
            print("CHECK envelope overlap",a,b,round(sum(s.Volume() for s in overlap),4))
# Indicative wire corridors, not a measured harness. Each segment represents
# a small bundle with a 0.7 mm radius. Real connector and bend space is TBD.
routes = {
    "battery-leads": [(18,43,24),(18,49,28),(22,49,33),(36,44,35),(37,39,36),(38,39.5,44)],
    "oled-leads": [(40,25.35,6.9),(40,21,12),(47,21,16),(47,24,34),(40,35,35),(37,39,36),(37,39.5,43)],
    "touch-leads": [(29.5,12,5.5),(32,18,11),(35,24,16),(36,35,32),(36,39,36),(36,39.5,43)],
    "sensor-leads": [(6.4,46,11),(10,54,15),(35,54,33),(40,46,35),(40,39,36),(40,39.5,43)],
    "buzzer-leads": [(53,15,23),(49,20,29),(47,25,34),(42,35,35),(42,39,36),(42,39.5,43)],
    "button-leads": [(47,14.5,8.9),(47,18,12),(48,24,34),(40,35,35),(37,39,36),(37,39.5,43)],
    "switch-leads": [(53.6,33,43),(53,34,44),(50,35,46),(47,38,47),(47,39.5,47)],
}
for name, path in routes.items():
    segments = []
    for a,b in zip(path,path[1:]):
        start,end = cq.Vector(*a),cq.Vector(*b)
        direction = end-start
        segments.append(cq.Solid.makeCylinder(0.7,direction.Length,start,direction.normalized()))
    wire = cq.Compound.makeCompound(segments)
    hits = wire.intersect(shell.val()).Solids()
    print("wire corridor",name,"shell overlap mm3",round(sum(s.Volume() for s in hits),4))
    own = {"battery-leads":"battery","oled-leads":"OLED","touch-leads":"touch",
           "sensor-leads":"SHT40","buzzer-leads":"buzzer","button-leads":"button","switch-leads":"switch"}[name]
    for other, envelope in refs.items():
        if other == own or other == "XIAO":
            continue  # terminal approaches may enter the connected component
        hits = wire.intersect(envelope.val()).Solids()
        if hits:
            print("CHECK wire/component overlap",name,other,round(sum(s.Volume() for s in hits),4))
    fit.add(wire,name=name,color=cq.Color(0.2,0.5,0.8))
fit.save(str(OUT/"fit-check.step"))

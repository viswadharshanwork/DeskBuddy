from pathlib import Path
import sys
import cadquery as cq
from OCP.BRepBndLib import BRepBndLib
from OCP.Bnd import Bnd_Box

def bounds(shape):
 b=Bnd_Box()
 BRepBndLib.AddOptimal_s(shape.wrapped,b,False,False)
 return tuple(round(x,3) for x in b.Get())
if len(sys.argv)>1:
 original=cq.importers.importStep(sys.argv[1])
 for i,s in enumerate(original.solids().vals(),1):
  print("original solid",i,"bounds",bounds(s),"valid",s.isValid())
  for f in s.Faces():
   for w in f.Wires():
    b=bounds(w)
    dx,dy,dz=[b[j+3]-b[j] for j in range(3)]
    if dz<0.01 and ((abs(dx-23.4)<0.01 and abs(dy-12)<0.01) or (abs(dx-13.4)<0.01 and abs(dy-7.8)<0.01)):
     print("opening boundary",b)
for p in (Path(__file__).parent/"exports").glob("*.step"):
 s=cq.importers.importStep(str(p))
 print(p.name,"solids",len(s.solids().vals()),"valid",all(x.isValid() for x in s.solids().vals()))

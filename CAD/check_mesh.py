from pathlib import Path
import struct, collections
for f in Path("DeskBuddy/CAD/exports").glob("*.stl"):
 b=f.read_bytes(); n=struct.unpack_from("<I",b,80)[0]; edges=collections.Counter()
 for i in range(n):
  t=struct.unpack_from("<12fH",b,84+50*i)
  p=[tuple(round(v,5) for v in t[j:j+3]) for j in (3,6,9)]
  for a,c in zip(p,p[1:]+p[:1]): edges[tuple(sorted((a,c)))]+=1
 print(f.name,"triangles",n,"non-two-sided edges",sum(v!=2 for v in edges.values()))

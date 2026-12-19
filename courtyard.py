import trimesh as tm, numpy as np, random, math, struct,json
from pathlib import Path
random.seed(12)
meshes=[]
def add(m,c):
 m.visual.vertex_colors=np.tile(np.array([*c,255],dtype=np.uint8),(len(m.vertices),1)); meshes.append(m)
def box(p,s,c):
 m=tm.creation.box(extents=s);m.apply_translation(p);add(m,c)
def rod(a,b,r,c):
 a,b=np.array(a),np.array(b);m=tm.creation.cylinder(radius=r,segment=[a,b],sections=10);add(m,c)
def ball(p,s,c):
 m=tm.creation.icosphere(subdivisions=1);m.apply_scale(s);m.apply_translation(p);add(m,c)
cream=(188,177,142); concrete=(119,116,110); dark=(48,61,65); metal=(95,112,119); grass=(93,110,65); asphalt=(91,92,91)
box((0,-.25,0),(15,.5,12),(90,78,61));box((0,.015,0),(14.9,.05,11.9),grass)
box((0,.06,1.1),(14.8,.12,2.4),asphalt);box((0,.10,-.65),(14.8,.14,.8),concrete)
box((0,2.65,-3.3),(11,5.3,3.8),cream);box((0,.32,-3.3),(11.08,.64,3.88),(112,83,77));box((0,5.37,-3.3),(11.35,.20,4.12),metal)
for x in np.linspace(-5.4,5.4,9): box((x,2.95,-1.385),(.028,4.7,.035),(140,133,111))
for f in range(5):
 y=.93+f*.95;box((0,y-.44,-1.38),(11,.025,.04),(142,133,111))
 for i,x in enumerate(np.linspace(-4.85,4.85,10)):
  if f==0 and i in (2,7): continue
  box((x,y,-1.365),(.68,.68,.055),concrete);box((x,y,-1.325),(.57,.57,.035),dark)
  for dx in [-.29,0,.29]:box((x+dx,y,-1.29),(.035,.62,.045),(214,211,193))
  for dy in [-.30,.30]:box((x,y+dy,-1.29),(.62,.035,.045),(214,211,193))
  if f>0 and i in (0,3,6,9):
   col=random.choice([(110,130,135),(154,119,97),(163,169,157),(108,116,105)])
   box((x,y-.35,-1.02),(.92,.10,.72),concrete);box((x,y-.12,-.66),(.92,.43,.06),col)
   for dx in [-.44,.44]:box((x+dx,y-.12,-1.02),(.06,.43,.72),col)
   for dx in [-.44,-.22,0,.22,.44]:rod((x+dx,y-.30,-.61),(x+dx,y+.20,-.61),.012,metal)
 for side in [-1,1]:
  for z in [-4.6,-2.4]:
   box((side*5.52,y,z),(.05,.65,.65),concrete);box((side*5.56,y,z),(.04,.55,.55),dark);box((side*5.59,y,z),(.04,.58,.035),(210,208,190))
for x in [-2.7,2.7]:
 box((x,.65,-1.32),(.76,1.2,.10),(109,64,49));box((x,.15,-.94),(1.05,.25,.65),concrete);box((x,1.36,-.94),(1.25,.12,.95),metal)
 for dx in [-.55,.55]:rod((x+dx,.18,-.60),(x+dx,1.33,-.60),.025,metal)
 box((x+.23,.68,-1.24),(.06,.15,.035),(210,183,95))
for x in [-4,-1.3,1.6,4.2]:
 box((x,5.68,-3.3),(.35,.65,.45),concrete);box((x,6.03,-3.3),(.45,.08,.55),metal);rod((x,5.45,-4),(x,6.15,-4),.015,metal);rod((x-.3,5.98,-4),(x+.3,5.98,-4),.015,metal)
for x in [-6.4,-5.15]:
 box((x,.65,3.7),(1.15,1.3,1.65),(119,86,67));box((x,1.34,3.7),(1.25,.13,1.8),metal);box((x,.65,4.54),(1.03,1.13,.05),(91,105,107))
for x,z,col in [(-2.8,1.2,(151,63,51)),(3.7,1.3,(75,111,145)),(-4.7,3.4,(210,210,197))]:
 box((x,.38,z),(1.85,.42,.83),col);box((x-.1,.72,z),(.98,.34,.72),col);box((x-.1,.76,z+.37),(.82,.23,.025),dark);box((x-.1,.76,z-.37),(.82,.23,.025),dark)
 for dx in [-.61,.61]:
  for dz in [-.43,.43]:rod((x+dx,.25,z+dz-.07),(x+dx,.25,z+dz+.07),.24,(39,39,39));rod((x+dx,.25,z+dz-.08),(x+dx,.25,z+dz+.08),.105,metal)
 for dx in [-.94,.94]:box((x+dx,.42,z),(.035,.12,.65),(190,190,175))
for x in np.arange(-3.9,6.5,.7):
 rod((x,.08,2.55),(x,.48,2.55),.022,metal);rod((x,.45,2.55),(x+.7,.45,2.55),.018,metal);rod((x,.12,2.55),(x+.7,.45,2.55),.013,metal)
for x in [-2,3.5]:
 for dx in [-.5,.5]:rod((x+dx,.05,3),(x+dx,.42,3),.045,metal)
 for z in [2.91,3.06,3.21]:box((x,.43,z),(1.3,.07,.12),(151,96,55))
 for y in [.65,.78]:box((x,y,2.87),(1.3,.09,.07),(151,96,55))
# playground slide, swing, sandbox, carousel
for x in [-1.4,-.8]:
 for z in [4.1,4.7]:rod((x,.06,z),(x,1.45,z),.035,(166,67,48))
 for i in range(6):rod((x,.2+i*.2,4.1),(x,.2+i*.2,4.7),.018,metal)
box((-1.1,1.45,4.4),(.7,.10,.7),(215,166,63));m=tm.creation.box(extents=(.55,.07,1.75));m.apply_transform(tm.transformations.rotation_matrix(-.65,[1,0,0]));m.apply_translation((-1.1,.88,5.25));add(m,(166,181,183))
for x in [1.4,3.0]:
 for z in [3.7,4.7]:rod((x,.05,z),(x,1.65,4.2),.035,(61,112,130))
rod((1.35,1.65,4.2),(3.05,1.65,4.2),.045,(61,112,130))
for x in [1.9,2.5]:rod((x,1.65,4.2),(x,.55,4.2),.012,metal)
box((2.2,.53,4.2),(.68,.07,.30),(181,95,51));box((4.8,.12,4.6),(1.5,.16,1.2),(190,166,111))
for dx in [-.75,.75]:box((4.8+dx,.20,4.6),(.12,.22,1.3),(147,85,56))
for dz in [-.6,.6]:box((4.8,.20,4.6+dz),(1.5,.22,.12),(147,85,56))
for x,z in [(-6,-.2),(6,-.1),(6,3.6),(-3.6,5.1),(5.9,5.2)]:
 rod((x,.05,z),(x,1.55,z),.09,(100,75,49))
 for j in range(7):ball((x+random.uniform(-.45,.45),1.6+random.uniform(-.1,.7),z+random.uniform(-.45,.45)),(.48,.58,.48),random.choice([(73,109,54),(99,130,64),(119,140,68)]))
for i in range(65):
 x=random.uniform(-6.8,6.8);z=random.choice([random.uniform(2.8,3.0),random.uniform(5.5,5.8),random.uniform(-1,-.8)]);ball((x,.15,z),(.18,.18,.16),(78,111,59))
# Flat normals, one primitive, float RGB attribute for template loader.
vs=[];ns=[];cs=[]
for m in meshes:
 f=m.faces;vs.append(m.vertices[f].reshape(-1,3));ns.append(np.repeat(m.face_normals,3,axis=0));cs.append(m.visual.vertex_colors[f].reshape(-1,4)[:,:3]/255.)
v=np.concatenate(vs).astype('<f4');n=np.concatenate(ns).astype('<f4');c=np.concatenate(cs).astype('<f4');ix=np.arange(len(v),dtype='<u4');chunks=[v.tobytes(),n.tobytes(),c.tobytes(),ix.tobytes()];views=[];off=0
for chunk in chunks:views.append(dict(buffer=0,byteOffset=off,byteLength=len(chunk)));off+=len(chunk)
a=[dict(bufferView=i,componentType=5126,count=len(v),type='VEC3') for i in range(3)];a[0].update(min=v.min(0).tolist(),max=v.max(0).tolist());a.append(dict(bufferView=3,componentType=5125,count=len(ix),type='SCALAR'))
d=dict(asset={'version':'2.0'},scene=0,scenes=[{'nodes':[0]}],nodes=[{'mesh':0}],meshes=[{'primitives':[{'attributes':{'POSITION':0,'NORMAL':1,'COLOR_0':2},'indices':3}]}],buffers=[{'byteLength':off}],bufferViews=views,accessors=a);j=json.dumps(d).encode();j+=b' '*(-len(j)%4);data=b''.join(chunks);out=struct.pack('<4sII',b'glTF',2,28+len(j)+len(data))+struct.pack('<I4s',len(j),b'JSON')+j+struct.pack('<I4s',len(data),b'BIN\0')+data;Path('models/room.glb').write_bytes(out);print(len(v)//3,'triangles')

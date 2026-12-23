import struct,json,math,pathlib
p=pathlib.Path('models'); p.mkdir(exist_ok=True)
def mesh(name,boxes):
 pos=[];norm=[];idx=[]
 for center,scale,n in boxes:
  for axis in range(3):
   for sign in [-1,1]:
    start=len(pos); a=(axis+1)%3;b=(axis+2)%3
    for j in range(n+1):
     for i in range(n+1):
      v=[0.,0.,0.];v[axis]=sign;v[a]=2*i/n-1;v[b]=2*j/n-1
      pos.append(tuple(center[k]+v[k]*scale[k] for k in range(3))); no=[0.,0.,0.];no[axis]=sign;norm.append(no)
    for j in range(n):
     for i in range(n):
      q=start+j*(n+1)+i;r=q+n+1; tri=[q,q+1,r+1,q,r+1,r];idx.extend(tri if sign==1 else [tri[k] for k in [0,2,1,3,5,4]])
 chunks=[b''.join(struct.pack('<3f',*v) for v in pos),b''.join(struct.pack('<3f',*v) for v in norm),struct.pack('<%dI'%len(idx),*idx)]; data=b''.join(chunks); views=[];offset=0
 for c in chunks:views.append(dict(buffer=0,byteOffset=offset,byteLength=len(c)));offset+=len(c)
 doc=dict(asset={'version':'2.0'},scene=0,scenes=[{'nodes':[0]}],nodes=[{'mesh':0}],meshes=[{'primitives':[{'attributes':{'POSITION':0,'NORMAL':1},'indices':2}]}],buffers=[{'byteLength':len(data)}],bufferViews=views,accessors=[dict(bufferView=0,componentType=5126,count=len(pos),type='VEC3',min=[min(v[k] for v in pos) for k in range(3)],max=[max(v[k] for v in pos) for k in range(3)]),dict(bufferView=1,componentType=5126,count=len(norm),type='VEC3'),dict(bufferView=2,componentType=5125,count=len(idx),type='SCALAR')]); j=json.dumps(doc).encode();j+=b' '*(-len(j)%4);out=struct.pack('<4sII',b'glTF',2,12+8+len(j)+8+len(data))+struct.pack('<I4s',len(j),b'JSON')+j+struct.pack('<I4s',len(data),b'BIN\0')+data;(p/name).write_bytes(out)
mesh('cube.glb',[((0,0,0),(1,1,1),32)])
boxes=[((0,-.2,0),(6,.2,6),1),((0,2,-5),(6,2,.2),1),((-5,2,0),(.2,2,5),1),((0,.25,0),(1.6,.25,1.6),1)]
for x in [-3.5,3.5]:
 for z in [-3,1]:
  boxes.extend([((x,.2,z),(.65,.2,.65),1),((x,1.7,z),(.4,1.5,.4),1),((x,3.3,z),(.65,.15,.65),1)])
boxes.extend([((2,.5,-1),(.6,.5,.6),1),((2.6,.3,-.4),(.5,.3,.5),1),((-2,.4,1),(.6,.4,.6),1)])
# Architectural details: stepped pedestal, wall panels, cornices and floor joints.
boxes.extend([((0,.53,0),(1.42,.03,1.42),1),((0,.06,0),(1.8,.06,1.8),1)])
for x in [-3.5,3.5]:
 for z in [-3,1]:
  for y in [.48,3.12]: boxes.append(((x,y,z),(.49,.08,.49),1))
for x in [-3.8,-1.9,0,1.9,3.8]:
 for y in [.4,3.6]: boxes.append(((x,y,-4.73),(.83,.045,.045),1))
 for dx in [-.83,.83]: boxes.append(((x+dx,2,-4.73),(.045,1.6,.045),1))
boxes.extend([((0,3.85,-4.68),(5.8,.12,.12),1),((0,.12,-4.68),(5.8,.12,.12),1)])
mesh('room.glb',boxes)

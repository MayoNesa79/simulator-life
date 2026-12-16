import json,numpy as np,struct,re
from pathlib import Path
from scipy.spatial.transform import Rotation as Rot
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import connected_components
base=Path('Saved/Sources')
d=base/'makehuman-master/makehuman/data'
r=json.load(open(d/'rigs/default.mhskel'))
def obj(f,body=False):
 v=[];uv=[];faces=[];use=True
 for l in open(f,encoding='utf8'):
  s=l.split()
  if not s:continue
  if s[0]=='v':v.append(s[1:4])
  if s[0]=='vt':uv.append(s[1:3])
  if s[0]=='g' and body:use=s[1]=='body'
  if s[0]=='f' and use:
   t=[[int(a)-1 for a in k.split('/')[:2]] for k in s[1:]]
   for i in range(2,len(t)):faces.append([t[0],t[i-1],t[i]])
 return np.array(v,float),np.array(uv,float),np.array(faces)
p,uv,faces=obj(d/'3dobjs/base.obj',True)
a=np.loadtxt(d/'targets/macrodetails/caucasian-female-young.target')
p[a[:,0].astype(int)]+=a[:,1:]
# Subtle resting expression. Targets are applied before fitting brows and lashes.
for target,amount in [('mouth/mouth-angles-up',.18),('mouth/mouth-upperlip-volume-incr',.18),('mouth/mouth-lowerlip-height-incr',.11),('expression/units/caucasian/mouth-corner-puller',.05),
 ('chin/chin-width-decr',.18),('chin/chin-height-decr',.11),('eyebrows/eyebrows-trans-up',.07),
 ('cheek/l-cheek-volume-incr',.17),('cheek/r-cheek-volume-incr',.17)]:
 a=np.loadtxt(d/f'targets/{target}.target')
 p[a[:,0].astype(int)]+=a[:,1:]*amount
def joint(n):return p[r['joints'][n+'____head']].mean(0)
def groups(v,f):
 i=f[:,:,0]
 g=connected_components(coo_matrix((np.ones(len(i)*3),(i.ravel(),np.roll(i,1,1).ravel())),shape=(len(v),len(v))),directed=False)[1]
 return g,sorted([(sum(g==k),round(min(v[g==k,1]),2),round(max(v[g==k,1]),2),k) for k in np.unique(g)],reverse=True)
bones={'Hips':('root',None),'Spine':('spine04','Hips'),'Spine1':('spine03','Spine'),'Spine2':('spine02','Spine1'),'Neck':('neck01','Spine2'),'Head':('head','Neck')}
for side,id in [('Left','.L'),('Right','.R')]:
 for n,b,t in [('Shoulder','clavicle','Spine2'),('Arm','upperarm01','Shoulder'),('ForeArm','lowerarm01','Arm'),('Hand','wrist','ForeArm'),('UpLeg','upperleg01','Hips'),('Leg','lowerleg01','UpLeg'),('Foot','foot','Leg'),('ToeBase','toe2-1','Foot')]:
  bones[side+n]=(b+id,t if t in bones else side+t)
bones['Pony']=('head','Head')
bones['Lids']=('head','Head')
bones['Locks']=('head','Pony')
bones['Ends']=('head','Locks')
for side,suffix in [('Left','.L'),('Right','.R')]:
 for feature in ['Brow','Smile','Wisp']:bones[side+feature]=('head','Head')
 bones[side+'Eye']=('eye'+suffix,'Head')
 for digit in range(1,6):
  prev=side+'Hand'
  for segment in range(1,4):
   key=side+'Digit'+str(digit)+str(segment)
   bones[key]=(f'finger{digit}-{segment}'+suffix,prev)
   prev=key
names=list(bones)
pos=np.array([joint(b) for b,t in bones.values()])
pos[0]=(joint('upperleg01.L')+joint('upperleg01.R'))/2
pos[names.index('Pony')]+=[0,1,-1]
pos[names.index('Lids')]=[0,6.795,1.115]
pos[names.index('Locks')]=[0,6.26,-.59]
pos[names.index('Ends')]=[0,5.42,-.66]
for side,sign in [('Left',1),('Right',-1)]:
 pos[names.index(side+'Brow')]=[.3*sign,7.01,1.22]
 pos[names.index(side+'Smile')]=[.24*sign,6.28,1.30]
 pos[names.index(side+'Wisp')]=[.68*sign,6.65,.26]
weights=np.zeros((len(p),len(names)))
for b,w in json.load(open(d/'rigs/default_weights.mhw'))['weights'].items():
 side='Left' if b.endswith('.L') else 'Right'
 dest='Head'
 for prefix,part in [('upperarm','Arm'),('lowerarm','ForeArm'),('finger','Hand'),('metacarpal','Hand'),('wrist','Hand'),('clavicle','Shoulder'),('shoulder','Shoulder'),('upperleg','UpLeg'),('lowerleg','Leg'),('foot','Foot'),('toe','ToeBase')]:
  if b.startswith(prefix):dest=side+part;break
 else:
  if b.startswith(('pelvis','root','spine05')):dest='Hips'
  if b.startswith('neck'):dest='Neck'
  if b.startswith(('spine01','spine02','breast')):dest='Spine2'
  if b=='spine03':dest='Spine1'
  if b=='spine04':dest='Spine'
 if b.startswith('finger'):dest=side+'Digit'+b[6]+b[8]
 inds,values=np.array(w).T
 weights[inds.astype(int),names.index(dest)]+=values
weights[weights.sum(1)<.001,0]=1
weights/=weights.sum(1)[:,None]
# Transform the A-pose into the motion library's reference pose, preserving joint lengths.
trans=np.tile(np.eye(4),(len(names),1,1))
for side,sign in [('Left',1),('Right',-1)]:
 for child,parent,target in [('ForeArm','Arm',[sign,0,0]),('Hand','ForeArm',[sign,0,0]),('Leg','UpLeg',[0,-1,.045]),('Foot','Leg',[0,-1,-.045])]:
  i=names.index(side+parent);j=names.index(side+child)
  vec=pos[j]-pos[i]
  rot=Rot.align_vectors(target,vec)[0].as_matrix()
  anchor=trans[names.index(bones[side+parent][1])]@np.r_[pos[i],1]
  trans[i,:3,:3]=rot;trans[i,:3,3]=anchor[:3]-rot@pos[i]
  trans[j]=trans[i]
 trans[names.index(side+'ToeBase')]=trans[names.index(side+'Foot')]
 for n in names:
  if n.startswith(side+'Digit'):trans[names.index(n)]=trans[names.index(side+'Hand')]
def transform(v,w):
 return np.einsum('nij,nj->ni',(w@trans.reshape(len(names),16)).reshape(-1,4,4),np.c_[v,np.ones(len(v))])[:,:3]
pos=transform(pos,np.eye(len(names)))
floor=transform(p,weights)[:13380,1].min()-.12
scale=.108
offset=np.array([0,floor,0])
def silhouette(v):
 v=v.copy()
 # Uniform limb length increase with a tapered waist, no runtime morph.
 x,y,z=v.T
 x*=1-.082*np.clip((5.45-y)*1.9,0,1)*np.clip((2.45-abs(x))*2,0,1)
 z*=1-.064*np.clip((5.45-y)*1.9,0,1)*np.clip((2.45-abs(x))*2,0,1)
 return v
pos=(silhouette(pos)-offset)*scale
def proxy(kind,n):
 folder=base/kind/n
 source=(folder/(n+'.mhclo')).read_text(encoding='utf8')
 v,u,f=obj(next(folder.glob('*.obj')))
 factor=np.ones(3)
 for ax,i,j,b in re.findall(r'([xyz])_scale (\d+) (\d+) ([\d.]+)',source):
  k='xyz'.index(ax);factor[k]=abs(p[int(i),k]-p[int(j),k])/float(b)
 rows=[l for l in source.split('verts 0')[1].strip().splitlines() if re.match(r'^\s*\d',l)][:len(v)]
 rows=[line.split() for line in rows]
 if any(len(row)==9 for row in rows):rows=[row if len(row)==9 else row*3+[1,0,0,0,0,0] for row in rows]
 rows=np.array(rows,float)
 if rows.shape[1]==1:v=p[rows[:,0].astype(int)];w=weights[rows[:,0].astype(int)]
 else:
  idx=rows[:,:3].astype(int);blend=rows[:,3:6]
  v=np.einsum('ni,nij->nj',blend,p[idx])+rows[:,6:9]*factor
  w=np.einsum('ni,nij->nj',blend,weights[idx])
 if kind in ('eyes','eyebrows','eyelashes','hair') or 'fedora' in n:
  w[:]=0;w[:,5]=1
  if kind=='eyes':
   g,_=groups(v,f)
   f=f[np.isin(g[f[:,0,0]],[1,3])] # opaque iris layer, not the transparent shell
   w[:]=0
   for side,mask in [('Left',v[:,0]>0),('Right',v[:,0]<=0)]:w[mask,names.index(side+'Eye')]=1
  if kind=='hair':
   v[:,0]*=1.036
   v[:,2]=(v[:,2]-.4)*1.024+.4
   if n=='long01':
    # Smooth taper across the shoulders instead of compressing all ends to one plane.
    depth=np.maximum(0,6.42-v[:,1])
    v[:,1]+=depth*.40*np.tanh(depth*.85)
    v[:,2]-=.36*(1-np.exp(-depth**2*.85))
    v[:,1]+=.092*np.sin(v[:,0]*11+v[:,2]*3)*np.clip(depth-1.1,0,1)
    # A smooth fall across the shoulder blades, preserving the separation of the sheets.
    v[:,2]+=.17*np.exp(-((v[:,1]-5.13)/.55)**2)
    v[:,0]*=1+.055*np.clip(depth,0,1.8)
   if n=='bob01':
    # Lift the front fringe out of the eye line.
    v[:,1]+=np.clip((v[:,2]-.48)*3,0,1)*np.clip((7.48-v[:,1])*.83,0,.68)
   length=np.clip(7.12-v[:,1],0,3)
   back=np.clip((.43-v[:,2])*1.9,0,1)
   if n=='bob01':back*=.48
   if n in ('long01','bob01'):
    for side,mask in [('Left',v[:,0]>0),('Right',v[:,0]<=0)]:
     value=mask*(1-back)*np.clip((6.76-v[:,1])*1.1,0,.88)
     w[:,names.index(side+'Wisp')]=value
     w[:,5]-=value
   for index,bone in enumerate(('Pony','Locks','Ends')):
    value=np.clip((length-index*.84)/.84,0,1)*back
    w[:,names.index(bone)]=value
    w[:,names.index(('Head','Pony','Locks')[index])]-=value
 hidden=set()
 if 'delete_verts' in source:
  for lo,hi in re.findall(r'(\d+)(?:\s*-\s*(\d+))?',source.split('delete_verts')[1]):hidden.update(range(int(lo),int(hi or lo)+1))
 return v,u,f,w,hidden
doc=dict(asset={'version':'2.0'},nodes=[],bufferViews=[],accessors=[],images=[],textures=[],materials=[],scenes=[{'nodes':[0,len(names)]}],scene=0)
blob=bytearray()
def view(b):
 i=len(doc['bufferViews'])
 doc['bufferViews'].append(dict(buffer=0,byteOffset=len(blob),byteLength=len(b)))
 blob.extend(b);blob.extend(bytes(-len(blob)%4))
 return i
def acc(a,t='f',mat=False):
 a=np.array(a,dtype=t)
 size=1 if a.ndim==1 else a.shape[1]
 k=dict(bufferView=view(a.tobytes()),componentType={'f':5126,'H':5123,'I':5125}[t],count=len(a),type={1:'SCALAR',2:'VEC2',3:'VEC3',4:'VEC4',16:'MAT4'}[size])
 if size==3:k.update(min=a.min(0).tolist(),max=a.max(0).tolist())
 doc['accessors'].append(k)
 return len(doc['accessors'])-1
for i,n in enumerate(names):
 parent=bones[n][1];v=pos[i].copy()
 if parent:v-=pos[names.index(parent)]
 node=dict(name=n,translation=v.tolist())
 kids=[names.index(k) for k in names if bones[k][1]==n]
 if kids:node['children']=kids
 doc['nodes'].append(node)
doc['nodes'].append(dict(name='Eva',mesh=0,skin=0))
m=np.tile(np.eye(4),(len(names),1,1));m[:,3,:3]=-pos
doc['skins']=[dict(joints=list(range(len(names))),inverseBindMatrices=acc(m.reshape(-1,16)),skeleton=0)]
prims=[]
cache={}
def refine(v,u,f,w):
 # Split triangles at the face, keep the neck boundary fixed and smooth new vertices.
 near=np.min(v[f[:,:,0],1],axis=1)>5.72
 tri=f[near]
 mid=[]
 for axis,array in enumerate((v,u)):
  idx=tri[:,:,axis]
  edges=np.stack((idx,np.roll(idx,-1,1)),axis=-1)
  unique,rev,count=np.unique(np.sort(edges.reshape(-1,2)),axis=0,return_inverse=True,return_counts=True)
  mid.append(len(array)+rev.reshape(-1,3))
  if axis==0:
   w=np.vstack((w,w[unique].mean(1)))
   boundary=np.unique(unique[count==1])
   v=np.vstack((v,v[unique].mean(1)))
  else:u=np.vstack((u,u[unique].mean(1)))
 m=np.stack(mid,-1)
 subdiv=[m]
 for i in range(3):subdiv.append(np.stack((tri[:,i],m[:,i],m[:,(i+2)%3]),1))
 refined=np.vstack(subdiv)
 idx=refined[:,:,0]
 graph=coo_matrix((np.ones(idx.size),(idx.ravel(),np.roll(idx,1,1).ravel())),shape=(len(v),len(v))).tocsr()
 avg=(graph@v)/np.maximum(1,graph.sum(axis=1).A)
 fac=np.clip((v[:,1]-5.95)*3,0,.44)
 fac[boundary]=0
 fac[graph.getnnz(axis=1)==0]=0
 # Do not move the eyelid or lip seams away from the underlying surface.
 fac[(v[:,2]>1.16)&(v[:,1]<6.98)]*=.22
 v+=(avg-v)*fac[:,None]
 return v,u,np.vstack([f[~near],refined]),w

def part(name,v,u,f,w,tex,alpha=False):
 if not len(f):return
 if name=='Skin0':v,u,f,w=refine(v,u,f,w)
 if name=='Hat':
  v=v.copy()
  v[:,1]+=.26
  v[:,0]*=1.08
  v[:,2]=(v[:,2]-.45)*1.08+.41
 if name.startswith('Skin') or name=='Lashes':
  # Upper eyelid and lashes rotate about the eye axis. Keep the corners fixed.
  x,y,z=v.T
  fall=np.clip((.184-np.abs(np.abs(x)-.3))/.065,0,1)
  influence=fall*np.clip((y-6.79)/.029,0,1)*np.clip((6.927-y)/.075,0,1)*(z>1.12)
  w=w.copy()
  w[:,names.index('Lids')]=influence*w[:,5]
  w[:,5]-=w[:,names.index('Lids')]
 if name=='Brows':
  v=v.copy()
  v[:,2]+=.005
  v[:,1]+=.005
 if name in ('Skin0','Brows'):
  w=w.copy()
  x,y,z=v.T
  for side,mask in [('Left',x>0),('Right',x<=0)]:
   for bone,cx,cy,rx,ry in [('Brow',.31,7.01,.32,.095),('Smile',.21,6.18,.18,.135)]:
    strength=np.exp(-((abs(x)-cx)/rx)**2-((y-cy)/ry)**2)*np.clip((z-.88)*4,0,1)
    if name=='Brows':strength=np.full(len(v),.85 if bone=='Brow' else 0.)
    value=mask*strength*w[:,5]
    w[:,names.index(side+bone)]=value
    w[:,5]-=value
 vi,rev=np.unique(f.reshape(-1,2),axis=0,return_inverse=True)
 idx=vi[:,0];uvs=u[vi[:,1]].copy();uvs[:,1]=1-uvs[:,1]
 w=np.maximum(w,0);w/=np.maximum(.00001,w.sum(1)[:,None])
 pts=(silhouette(transform(v,w))-offset)*scale
 faces=f[:,:,0]
 a,b,c=pts[faces].transpose(1,0,2)
 normals=np.zeros_like(pts)
 for k in range(3):np.add.at(normals,faces[:,k],np.cross(b-a,c-a))
 normals/=np.maximum(1e-9,np.linalg.norm(normals,axis=1)[:,None])
 if name.startswith(('Top','Legs','Jacket')):pts+=normals*(.009 if name=='Jacket' else .004)
 joints=np.argsort(-w[idx],axis=1)[:,:4]
 values=np.take_along_axis(w[idx],joints,axis=1);values/=np.maximum(1e-8,values.sum(1)[:,None])
 attr=dict(POSITION=acc(pts[idx]),NORMAL=acc(normals[idx]),TEXCOORD_0=acc(uvs),JOINTS_0=acc(joints,'H'),WEIGHTS_0=acc(values))
 index=len(prims)
 prims.append(dict(attributes=attr,indices=acc(rev.ravel(),'I'),material=index))
 if tex not in cache:cache[tex]=view(tex.read_bytes())
 doc['images'].append(dict(name=name+'Map',bufferView=cache[tex],mimeType='image/png'))
 doc['textures'].append(dict(source=index))
 doc['materials'].append(dict(name=name,doubleSided=alpha,alphaMode='MASK' if alpha else 'OPAQUE',alphaCutoff=.34,pbrMetallicRoughness=dict(baseColorTexture=dict(index=index),metallicFactor=0,roughnessFactor=.32 if name=='Eyes' else .78)))
def texture(folder):
 return next(folder.glob('*diffuse.png'),None) or next(folder.glob('*.png'))
masks=[]
for i,n in enumerate(['female_casualsuit01','female_sportsuit01','female_casualsuit02','female_elegantsuit01']):
 v,u,f,w,h=proxy('clothes',n)
 g,parts=groups(v,f)
 top=np.isin(g[f[:,0,0]],[k for size,low,high,k in parts if high>3])
 for label,sel in [('Top',top),('Legs',~top)]:part(label+str(i),v,u,f[sel],w,texture(base/'clothes'/n))
 masks.append(h)
for kind,items,label in [('hair',['ponytail01','bob01','braid01','long01'],'Hair'),('clothes',['shoes01','shoes02','shoes03','shoes04'],'Shoe'),('clothes',['fedora01'],'Hat')]:
 for i,n in enumerate(items):
  v,u,f,w,h=proxy(kind,n)
  tex=base/'eyes/materials/brown_eye.png' if kind=='eyes' else texture(base/kind/n)
  part(label+(str(i) if len(items)>1 else ''),v,u,f,w,tex,kind in ['hair','eyebrows','eyelashes'])
# Omit permanently covered areas. Group the remaining skin by garment coverage.
ids=faces[:,:,0]
y=p[ids,1].mean(1)
mask=np.zeros(len(y),int)
for i,h in enumerate(masks):
 mask+=np.isin(ids,list(h)).all(1).astype(int)*(1<<i)
mask[y< -7.3]=15
mask[(mask!=15)&(y<.5)]+=16
from fit05 import fit,features
features(part,names,Path)
nv,nu,nf,nw,zone=fit(p,faces,weights,mask)
for k in np.unique(zone):
 if k!=15:part('Skin'+str(k),nv,nu,nf[zone==k],nw,Path('Saved/SkinPalette0.png'))
v,u,f,w,h=proxy('clothes','male_casualsuit05')
g,parts=groups(v,f)
part('Jacket',v,u,f[g[f[:,0,0]]!=parts[1][3]],w,texture(base/'clothes/male_casualsuit05'))
doc['meshes']=[dict(name='Eva',primitives=prims)]
doc['buffers']=[dict(byteLength=len(blob))]
s=json.dumps(doc).encode();s+=b' '*(-len(s)%4)
(base/'Eva.glb').write_bytes(struct.pack('<4s4I',b'glTF',2,28+len(s)+len(blob),len(s),0x4e4f534a)+s+struct.pack('<II',len(blob),0x004e4942)+blob)
print([m['name'] for m in doc['materials']])

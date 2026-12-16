"""Validate mesh/skeleton and report joint trajectories before Unreal import."""
import json,struct
from pathlib import Path
import numpy as np
from scipy.spatial.transform import Rotation
b=Path('Saved/Eva.glb').read_bytes()
end=20+struct.unpack_from('<I',b,12)[0]
doc=json.loads(b[20:end])
nodes=doc['nodes']
def read(i):
    a=doc['accessors'][i]
    v=doc['bufferViews'][a['bufferView']]
    data=np.frombuffer(b,{5126:'<f4',5123:'<u2',5125:'<u4'}[a['componentType']],v['byteLength']//(2 if a['componentType']==5123 else 4),end+8+v['byteOffset'])
    assert np.isfinite(data).all()
    return data.reshape(a['count'],-1)
names=[n['name'] for n in nodes[:-1]]
skin=doc['skins'][0]
assert len(names)==len(set(names))==len(skin['joints'])
assert len(doc['animations'])==21
parts=doc['meshes'][0]['primitives']
assert len(parts)==35
total=np.zeros(len(names))
for part in parts:
    a=part['attributes']
    v,w,j=[read(a[key]) for key in ('POSITION','WEIGHTS_0','JOINTS_0')]
    m=doc['materials'][part['material']]['name']
    assert read(part['indices']).max()<len(v)
    assert j.max()<len(names) and w.min()>=0
    assert np.allclose(w.sum(1),1,atol=1.e-5),m
    np.add.at(total,j,w)
for k in ['LeftEye','RightEye','Lids','Pony','Locks','Ends','LeftSmile','RightSmile','LeftBrow','RightBrow','LeftWisp','RightWisp']+[n for n in names if 'Digit' in n]:
    assert total[names.index(k)]>.01,k
parents={c:i for i,n in enumerate(nodes) for c in n.get('children',[])}
def sample(local):
    global_pose=[]
    for i,t in enumerate(local):
        global_pose.append(global_pose[parents[i]]@t if i in parents else t)
    return np.array(global_pose)
rest=np.repeat(np.eye(4)[None],len(names),axis=0)
rest[:,:3,3]=[n['translation'] for n in nodes[:-1]]
assert np.allclose(sample(rest)@read(skin['inverseBindMatrices']).reshape(-1,4,4).transpose(0,2,1),np.eye(4),atol=1.e-5)
print(len(names),'huesos,',len(parts),'secciones,',len(doc['animations']),'secuencias')
for clip in doc['animations']:
    channels=[]
    for c in clip['channels']:
        s=clip['samplers'][c['sampler']]
        t=read(s['input']).ravel()
        vec=read(s['output'])
        assert np.all(np.diff(t)>0) and len(vec)==len(t)
        if c['target']['path']=='rotation':
            assert np.allclose(np.linalg.norm(vec,axis=1),1,atol=1e-5)
        channels.append((c['target']['node'],vec))
    seq=np.repeat(rest[None],max(len(v) for i,v in channels),axis=0)
    for i,v in channels:
        if v.shape[1]==4:seq[:,i,:3,:3]=Rotation.from_quat(v).as_matrix()
        else:seq[:,i,:3,3]=v
    coords=np.array([sample(l)[:,:3,3] for l in seq])*100
    assert np.abs(coords).max()<220
    if clip['name'] in ('Crawl','Prone'):
        for side in ('Left','Right'):
            assert 2<coords[:,names.index(side+'Hand'),1].min()<9
            assert coords[:,names.index(side+'ForeArm'),1].min()>1
    if clip['name']=='Seat':
        for side in ('Left','Right'):
            assert 4<coords[:,names.index(side+'Foot'),1].min()<10
    print(clip['name'],*[str(n)+' '+str(np.round(coords[:,names.index(n),1].min(),1)) for n in ('Head','LeftFoot','RightFoot','LeftHand','RightHand')])

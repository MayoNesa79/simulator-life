"""Register Blender Studio topology to our clothing cage. No template triangles are exported."""
import numpy as np
from scipy.spatial import cKDTree
from scipy.spatial.transform import Rotation
from scipy.sparse import coo_matrix

def sat(x):return np.clip(x,0,1)
def g(x,y,a,b,r,s):return np.exp(-((x-a)/r)**2-((y-b)/s)**2)
def fit(p,faces,weights,mask):
 src=np.load('Saved/realistic05.npz')
 v=src['v'].copy();f=src['f'].copy()
 x,y,z=v.T.copy()
 # Align arms and fingers to the inherited A pose before solving smooth surface offsets.
 for sign in (-1,1):
  lower=np.array([sign*3.45,8.58,.31])
  elbow=np.array([sign*2.31,10.77,-.32])
  shoulder=np.array([sign*1.73,13.,-.1])
  a=np.array([sign*1.55,12.92,.21])
  b=np.array([sign*3.13,11.19,.25])
  c=np.array([sign*4.24,9.98,1.61])
  def turn(center,tip,A,B):
   rot=Rotation.align_vectors(B-A,tip-center)[0]
   return A+rot.apply(v-center)*(np.linalg.norm(B-A)/np.linalg.norm(tip-center))
  arm=turn(shoulder,elbow,a,b)
  fore=turn(elbow,lower,b,c)
  palm=turn(lower,lower+[sign*.62,-1.49,.44],c,c+[sign*.47,-.94,1.19])
  blend=sat((11.17-y)/.8)[:,None]
  wrist=sat((8.81-y)/.42)[:,None]
  limb=((1-blend)*arm+blend*fore)*(1-wrist)+wrist*palm
  fac=sat((sign*x-np.interp(y,[6,9,11.8,13.3],[2.1,1.8,1.33,1.05]))/.32)*sat((13.8-y)/.76)
  v+=(limb-v)*fac[:,None]
 leg=sat((8.1-y)/3)*sat((2.1-abs(x))/.25)
 v[:,0]+=np.sign(x)*leg*.42
 v[:,2]+=leg*.66
 v[:,1]-=8.36
 # Face retains the Blender mesh. Adjust contour, eye aperture and profile.
 face=src['v'].copy()
 ax=abs(x);front=sat((z-.65)*3)
 face[:,1]=6.795+(y-15.344)*np.where(y>15.344,.925,.925)
 face[:,2]-=.10
 face[:,2]+=.235*sat((.87-z)*1.4)*sat((y-14.0)*2)
 face[:,0]*=1-.118*sat((1.04-z)*2)*sat((y-14.2)*1.4)
 face[:,1]-=.074*sat((y-15.57)*2)
 face[:,0]*=1-.155*g(ax,y,0,14.50,1.1,.50)-.038*sat((y-15.34)*3)
 face[:,2]-=front*(.106*g(ax,y,0,15.04,.17,.16)+.057*g(ax,y,0,14.72,.35,.22))
 face[:,0]-=np.sign(x)*.028*g(ax,y,.32,15.34,.24,.24)*front
 eye=g(ax,y,.325,15.34,.235,.155)*front
 face[:,1]+=eye*(y-15.34)*.29+front*.018*g(ax,y,.47,15.34,.095,.14)
 face[:,0]+=np.sign(x)*eye*(ax-.325)*.16
 face[:,1]+=.034*front*g(ax,y,.23,14.66,.094,.108)
 face[:,0]-=np.sign(x)*.028*front*g(ax,y,.21,14.68,.135,.16)
 # Fit covered body zones while preserving local shape. Blend deformation across neighbors.
 graph=coo_matrix((np.ones(f.size),(f.ravel(),np.roll(f,1,1).ravel())),shape=(len(v),len(v))).tocsr()
 graph=graph+graph.T
 graph=graph.multiply(1/np.maximum(graph.sum(1).A,1)).tocsr()
 tri=p[faces[:,:,0]]
 samples=np.concatenate((tri.mean(1),p[:13380],(tri[:,0]+tri[:,1])*.5,(tri[:,1]+tri[:,2])*.5,(tri[:,2]+tri[:,0])*.5))
 tree=cKDTree(samples)
 active=sat((14.35-y)/.7)*np.where((abs(x)>3)&(y<8.5),.20,1.)
 for it in range(22):
  dist,index=tree.query(v)
  delta=samples[index]-v
  for _ in range(5 if it<12 else 2):delta=.31*delta+.69*(graph@delta)
  v+=delta*active[:,None]*.52
 frac=sat((y-13.73)/.52)[:,None]
 v+=frac*(face-v)
 d,idx=cKDTree(p[:13380]).query(v,k=5)
 influence=1/(d+.006)**2;influence/=influence.sum(1)[:,None]
 w=np.einsum('ij,ijk->ik',influence,weights[idx])
 w[y>14.15]=0;w[y>14.15,5]=1
 # Map material visibility to nearest garment coverage zones.
 centers=v[f].mean(1)
 lab=mask[cKDTree(tri.mean(1)).query(centers)[1]]
 lab[centers[:,1]>5.45]=0
 lab[centers[:,1]<-7.32]=15
 uv=np.column_stack((.5+np.clip(v[:,0],-.98,.98)*.5,sat((v[:,1]-5.53)/2.28)))
 uv[(v[:,2]<.84)|(y<14.05)]=[.012,.012]
 print('fit body residual cm',np.percentile(tree.query(v[y<13.6])[0],[50,90,99])*10)
 # Keep the original articulated hand inserts distal to a short overlapping cuff.
 old=p[faces[:,:,0]].mean(1)
 def cut(q):
  return (abs(q[:,0])>3.55)&((abs(q[:,0])-4.24)*.55-(q[:,1]-1.62)*.54+(q[:,2]-1.61)*.62>-.50)
 keep=~cut(centers+[0,.16,-.16])
 hands=cut(old+[0,-.37,.37])
 extra=faces[hands,:,0]
 out=np.vstack([f[keep],extra+len(v)])
 uv=np.vstack([uv,np.tile([.012,.012],(len(p),1))])
 return np.vstack([v,p]),uv,np.repeat(out[:,:,None],2,axis=2),np.vstack([w,weights]),np.r_[lab[keep],mask[hands]]


def features(part,names,Path):
 def patch(label,sets,texture,alpha=True):
  points=[];tex=[];tri=[];skin=[]
  for grid in sets:
   s=len(points);stride=len(grid[0])
   for i,row in enumerate(grid):
    for j,(point,uv,bind) in enumerate(row):
     points.append(point);tex.append(uv)
     w=np.zeros(len(names))
     for bone,amt in bind.items():w[names.index(bone)]=amt
     skin.append(w)
     if i*j:
      b=s+i*stride+j
      tri.extend(((b-stride-1,b-stride,b),(b-stride-1,b,b-1)))
  part(label,np.array(points),np.array(tex),np.repeat(np.array(tri)[:,:,None],2,2),np.array(skin),Path('Saved/'+texture+'.png'),alpha)
 eyes=[];brows=[];lashes=[];fringe=[];back=[]
 for side,sign in [('Left',1),('Right',-1)]:
  grid=[]
  for lat in np.linspace(-1.565,1.565,32):
   row=[]
   for theta in np.linspace(-np.pi,np.pi,65):
    dx=np.cos(lat)*np.sin(theta);dy=np.sin(lat);dz=np.cos(lat)*np.cos(theta)
    row.append(([sign*.30+.156*dx,6.795+.147*dy,1.089+.149*dz],[.5+.418*dx,.5+.418*dy],{side+'Eye':1}))
   grid.append(row)
  eyes.append(grid)
  for brow in [True,False]:
   grid=[]
   for t in np.linspace(0,1,37):
    if brow:
     x=.12+.45*t;y=6.965+.076*np.sin(t*2.83)-.016*t
     z=1.34-.119*t-.13*t*t
     width=.036*(1-t**2)*(.55+.45*np.sin(t*3.1))+.003
    else:
     x=.153+.346*t;y=6.793+.058*np.sin(np.pi*t)+.018*t
     z=1.217+.03*np.sin(np.pi*t)-.078*t**3
     width=.011*np.sin(t*2.7)+.003
    grid.append([([sign*x,y+j*width,z],[t,(j+1)/2],{'Head':1}) for j in (-1,1)])
   (brows if brow else lashes).append(grid)
  for i in range(14):
   t=.28+.69*i/14
   x=.153+.346*t;y=6.793+.058*np.sin(np.pi*t)+.018*t;z=1.217+.03*np.sin(np.pi*t)-.078*t**3
   lashes.append([[([sign*(x+.034*q+j*.005*(1-q)),y+q*q*(.027+.023*t),z+.044*q],[.5,.5],{'Head':1}) for j in (-1,1)] for q in np.linspace(0,.98,4)])
  # Parametric ribbon bundles, independently skinned at each temple.
  for k in range(12):
   wavy=k>=7
   r=(k%7)/6
   ctrl=np.array([[-.105+r*.18,7.51+.06*r,.66+.04*r],[.42+.42*r,7.62+.06*r,1.46],[.70+.10*r,7.16,1.25-.76*r],[.63+.16*r,6.61-.16*r,.86-.65*r],[.75+.22*r,6.17-.33*r,.84-.43*r],[.57+.3*r,5.85-.57*r,1.2-.65*r],[.55+.46*r,5.42-.42*r+.17*np.sin(k*17),.81-.62*r]])
   if wavy:
    ctrl[1:4,0]-=.068;ctrl[1:4,2]+=.14;ctrl[3:,1]+=.5
   ctrl[:,0]*=sign
   ctrl[:,1]+=.043*np.sin(k*1.25)
   strand=[]
   for t in np.linspace(0,1,32):
    import math
    q=sum(math.comb(6,i)*(1-t)**(6-i)*t**i*a for i,a in enumerate(ctrl))
    q[0]+=sign*.032*np.sin(13*t+k)
    width=(.011 if wavy else .049)*(.75+.25*np.sin(6*t))*(1-t**3)
    bind=sat((t-.36)*1.8)*.84
    strand.append([(q+np.array([sign*j*width,j*width*(1-t)*.75,-j*width*.67]),[(j+1)/2,t],{'Head':1-bind,side+'Wisp':bind}) for j in (-1,0,1)])
   fringe.append(strand)
  for k in range(21):
   r=k/20;strand=[]
   for t in np.linspace(0,1,28):
    x=sign*(.07+.52*r+.52*r*t+.058*np.sin(t*10+k))
    y=6.56-t*(3.04-.55*r+.26*np.sin(k*12))
    z=-.13-.89*sat(t*2.14)+.34*r*r+.058*np.sin(k*3+9*t)
    width=(.025+.044*(k%3!=0))*(1-t**4)
    amount=[sat((7.12-y-i*.84)/.84) for i in range(3)]
    bind=dict(zip(['Head','Pony','Locks','Ends'],[1-amount[0],amount[0]-amount[1],amount[1]-amount[2],amount[2]]))
    strand.append([([x+j*width,y,z+j*width*.3],[(j+1)/2,t],bind) for j in (-1,0,1)])
   back.append(strand)
 patch('Eyes',eyes,'Iris05',False)
 patch('Brows',brows,'Fine05')
 patch('Lashes',lashes,'Fine05')
 patch('Fringe',fringe,'Strand05')
 patch('Cascade',back,'Strand05')

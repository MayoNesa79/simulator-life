const fs=require('fs')
function load(name){
 const b=fs.readFileSync('Saved/Sources/'+name+'.glb'),end=20+b.readUInt32LE(12)
 const j=JSON.parse(b.toString('utf8',20,end))
 return [j,b.subarray(end+8)]
}
const [j,base]=load('Eva'),[x,data]=load('Xbot')
const chunks=[base];let size=base.length
const I=[0,0,0,1],inv=([a,b,c,d])=>[-a,-b,-c,d]
const mul=([a,b,c,d],[e,f,g,h])=>[d*e+a*h+b*g-c*f,d*f-a*g+b*h+c*e,d*g+a*f-b*e+c*h,d*h-a*e-b*f-c*g]
const tilt=d=>[Math.sin(d*Math.PI/360),0,0,Math.cos(d*Math.PI/360)]
const parent=i=>j.nodes.findIndex(n=>n.children?.includes(i))
const world=i=>i<0?I:mul(world(parent(i)),j.nodes[i].rotation||I)
function read(i){
 const a=x.accessors[i],v=x.bufferViews[a.bufferView]
 return new Float32Array(data.buffer,data.byteOffset+v.byteOffset+(a.byteOffset||0),a.count*({SCALAR:1,VEC3:3,VEC4:4}[a.type]))
}
function add(values,k){
 const bufferView=j.bufferViews.push({buffer:0,byteOffset:size,byteLength:values.length*4})-1
 const chunk=Buffer.from(new Float32Array(values).buffer);chunks.push(chunk);size+=chunk.length
 return j.accessors.push({bufferView,componentType:5126,count:values.length/k,type:k===1?'SCALAR':'VEC'+k,...(k===1?{min:[0],max:[values.at(-1)]}:{})})-1
}
j.animations=[]
for(const [name,src,drop,angles] of [
 ['Idle','idle',0,{}],['Walk','walk',0,{}],['Run','run',0,{}],
 ['Low','idle',29,{UpLeg:-53,Leg:95,Foot:-42,Spine:22}],
 ['Duck','walk',31,{UpLeg:-49,Leg:90,Foot:-41,Spine:24}],
 ['Seat','idle',38,{UpLeg:-77,Leg:77}],
 ['Leap','idle',0,{Spine:11,Neck:-8}],
 ['Fall','idle',0,{Spine:6}],
 ['Land','idle',12,{UpLeg:-35,Leg:61,Foot:-26,Spine:18,Neck:-12}],
 ['Vault','idle',3,{Spine:32,Neck:-18}],
 ['Kneel','idle',43,{UpLeg:-45,Leg:122,Foot:-23,Spine:37,Neck:-19}],
 ['Perch','idle',20,{UpLeg:-60,Leg:83,Foot:-23,Spine:30,Neck:-17}],
 ['Jog','run',1,{}],
 ['Slow','walk',0,{}],
 ['Back','walk',0,{}],['SideL','walk',0,{}],['SideR','walk',0,{}],
 ['PivotL','walk',2,{}],['PivotR','walk',2,{}],
 ['Prone','idle',75,{Hips:90,Neck:-53,Head:-20,Arm:-145}],
 ['Crawl','walk',74,{Hips:90,Neck:-52,Head:-20,Arm:-135,Leg:6}]
]){
 const a=x.animations.find(a=>a.name===src),channels=[],samplers=[]
 for(const c of a.channels){
 const bone=x.nodes[c.target.node].name,node=j.nodes.findIndex(n=>n.name===bone.split(':').pop()),path=c.target.path
 if(node<0||path==='scale'||(path==='translation'&&!bone.endsWith('Hips')))continue
 const s=a.samplers[c.sampler],time=read(s.input),val=read(s.output),out=[],p=world(parent(node)),r=world(node)
 const key=bone.split(':').pop().replace(/Left|Right/,'')
 for(let i=0;i<time.length;i++){
 if(path==='translation'){
 let h=j.nodes[0].translation[1]*100-drop+(val[i*3+1]-104)*(drop?.18:name==='Slow'?.55:1)
 out.push(val[i*3]*.0055,h*.01,j.nodes[0].translation[2])
 }else{
 const turn=d=>[0,0,Math.sin(d*Math.PI/360),Math.cos(d*Math.PI/360)]
 let q=Array.from(val.slice(i*4,i*4+4))
 if(drop>=70&&['Hips','Shoulder','Spine','Spine1','Spine2','Hand'].includes(key))q=I
 if(drop>=70&&/UpLeg|Leg|Foot/.test(key)){
  const swing=name==='Crawl'?Math.sin(time[i]*Math.PI*2/time.at(-1))*(bone.includes('Left')?1:-1):0
  q=tilt(key==='Foot'?-35:key==='Leg'?swing*6:-3+swing*3)
 }
 if(src==='walk'&&key==='Arm'&&drop<50){
  const sign=bone.includes('Left')?1:-1
  const swing=sign*Math.cos(time[i]*2*Math.PI/time.at(-1))*21
  const z=-sign*.69
  q=mul(tilt(swing),[0,0,Math.sin(z),Math.cos(z)])
 }
 if(src==='walk'&&key==='ForeArm'&&drop<50)q=mul(turn((bone.includes('Left')?1:-1)*-8),tilt(-14))
 if(name==='Idle'&&key==='UpLeg')q[2]*=.38
 const sign=bone.includes('Left')?1:-1

 const arm=(sweep,spread=10)=>mul(tilt(sweep),turn(sign*(spread-90)))
 const t=time[i]/time.at(-1),wave=sign*Math.sin(t*Math.PI*2)
 const air={
   Leap:sign>0?[-64,85,-12,arm(23),-40]:[-5,57,-42,arm(-56),-33],
   Fall:[-20+sign*7,38,-11,arm(-15,43),-16],
   Vault:sign>0?[-95,103,-12,arm(-54,8),-6]:[-32,90,-32,arm(-54,8),-6],
   Crawl:[-7+wave*6,11-wave*9,-30,arm(-169-wave*3,42-wave*20),-74+wave*26],
   Prone:[-7,7,-29,arm(-169,49),-78],
   Seat:[-85,85,0,arm(-12,9),-70],
   Perch:[-60,83,-23,arm(-39,9),-22],
   Kneel:[-45,122,-23,arm(-34,11),-14],
   Land:[-35,61,-26,arm(-38,22),-26]
 }[name]
 q=mul(tilt(angles[key]||0),q)
 if(air){
  const n=['UpLeg','Leg','Foot','Arm','ForeArm'].indexOf(key)
  if(n>=0)q=n===3?air[n]:n===4?turn(sign*air[n]):tilt(air[n])
 }
 if(key==='ForeArm'&&air&&drop<70)q=mul(inv(air[3]),arm(name==='Seat'?-88:name==='Vault'?-42:-74,3))
 if(name==='Slow'||name==='Jog'){
  const fraction=name==='Slow'?.68:.82
  if(['UpLeg','Leg','Foot','Spine'].includes(key))q=q.map((v,k)=>v*fraction+(k===3?Math.sign(q[3])*(1-fraction):0))
  if(name==='Slow'&&key==='Arm')q=arm(sign*Math.cos(t*2*Math.PI)*11)
 }
 if(name==='Back'){
  if(['UpLeg','Leg','Foot','Arm'].includes(key))q=q.map((v,k)=>v*.74+(k===3?Math.sign(q[3])*.26:0))
 }
 if(name.startsWith('Side')||name.startsWith('Pivot')){
  const side=name.endsWith('L')?1:-1,pivot=name.startsWith('Pivot')
  const phase=t*2*Math.PI+(sign*side>0?0:Math.PI)
  const lift=Math.max(0,Math.sin(phase))
  const yaw=d=>[0,Math.sin(d*Math.PI/360),0,Math.cos(d*Math.PI/360)]
  const reach=side*Math.cos(phase)*(pivot?4:12)+sign*(pivot?4:7)
  if(key==='UpLeg')q=mul(yaw(side*lift*(pivot?26:8)),mul(turn(reach),tilt(-6-lift*21)))
  if(key==='Leg')q=tilt(10+lift*34)
  if(key==='Foot')q=mul(turn(-reach),tilt(-4-lift*13))
  if(key==='Arm')q=arm(wave*7,12+lift*4)
  if(key==='Spine')q=mul(yaw(side*(pivot?15:5)),tilt(4))
 }
 const v=mul(mul(inv(p),q),r),l=Math.hypot(...v)
 out.push(...v.map(t=>t/l))
 }
 }
 if(name==='Back'){
  const width=path==='rotation'?4:3
  const reversed=Array.from(time,(_,i)=>out.slice(i*width,(i+1)*width)).reverse().flat()
  out.splice(0,out.length,...reversed)
 }
 channels.push({sampler:samplers.length,target:{node,path}})
 samplers.push({input:add(time,1),output:add(out,path==='rotation'?4:3),interpolation:'LINEAR'})
 }
 j.animations.push({name,channels,samplers})
}
j.nodes.forEach(n=>n.name=n.name.replace('mixamorig:',''))
const bin=Buffer.concat(chunks);j.buffers[0].byteLength=bin.length
let str=JSON.stringify(j);str+=' '.repeat((4-str.length%4)%4)
const ints=(...n)=>Buffer.from(new Uint32Array(n).buffer)
fs.writeFileSync('Saved/Eva.glb',Buffer.concat([ints(0x46546c67,2,28+str.length+bin.length,str.length,0x4e4f534a),Buffer.from(str),ints(bin.length,0x004e4942),bin]))

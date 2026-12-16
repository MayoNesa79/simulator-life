const fs=require('fs')
function load(name){
 const b=fs.readFileSync('Saved/Sources/'+name+'.glb'),end=20+b.readUInt32LE(12)
 const j=JSON.parse(b.toString('utf8',20,end))
 return [j,b.subarray(end+8)]
}
const [j,base]=load('Eva'),[x,data]=load('Xbot')
let bin=base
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
 const bufferView=j.bufferViews.push({buffer:0,byteOffset:bin.length,byteLength:values.length*4})-1
 bin=Buffer.concat([bin,Buffer.from(new Float32Array(values).buffer)])
 return j.accessors.push({bufferView,componentType:5126,count:values.length/k,type:k===1?'SCALAR':'VEC'+k,...(k===1?{min:[0],max:[values.at(-1)]}:{})})-1
}
j.animations=[]
for(const [name,src,drop,angles] of [
 ['Idle','idle',0,{}],['Walk','walk',0,{}],['Run','run',0,{}],
 ['Low','idle',29,{UpLeg:-53,Leg:95,Foot:-42,Spine:22}],
 ['Duck','walk',31,{UpLeg:-49,Leg:90,Foot:-41,Spine:24}],
 ['Seat','idle',38,{UpLeg:-77,Leg:77}],
 ['Leap','run',0,{UpLeg:-25,Leg:42}],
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
 let h=j.nodes[0].translation[1]*100-drop+(val[i*3+1]-104)*(drop?.18:1)
 out.push(val[i*3]*.0055,h*.01,j.nodes[0].translation[2])
 }else{
 let q=Array.from(val.slice(i*4,i*4+4))
 if(drop>80&&/UpLeg|Leg|Foot/.test(key)){ 
  const swing=name==='Crawl'?Math.sin(time[i]*Math.PI*2/time.at(-1))*(bone.includes('Left')?1:-1):0
  q=tilt(key==='Foot'?-35:key==='Leg'?swing*6:-3+swing*3)
 }
 if(src==='walk'&&key==='Arm'&&drop<50){
  const sign=bone.includes('Left')?1:-1
  const swing=sign*Math.cos(time[i]*2*Math.PI/time.at(-1))*21
  const z=-sign*.69
  q=mul(tilt(swing),[0,0,Math.sin(z),Math.cos(z)])
 }
 if(src==='walk'&&key==='ForeArm'&&drop<50)q=tilt(-17)
 if(name==='Idle'&&key==='UpLeg')q[2]*=.38
 q=mul(tilt(angles[key]||0),q)
 const v=mul(mul(inv(p),q),r),l=Math.hypot(...v)
 out.push(...v.map(t=>t/l))
 }
 }
 channels.push({sampler:samplers.length,target:{node,path}})
 samplers.push({input:add(time,1),output:add(out,path==='rotation'?4:3),interpolation:'LINEAR'})
 }
 j.animations.push({name,channels,samplers})
}
j.nodes.forEach(n=>n.name=n.name.replace('mixamorig:',''))
j.buffers[0].byteLength=bin.length
let str=JSON.stringify(j);str+=' '.repeat((4-str.length%4)%4)
const ints=(...n)=>Buffer.from(new Uint32Array(n).buffer)
fs.writeFileSync('Saved/Eva.glb',Buffer.concat([ints(0x46546c67,2,28+str.length+bin.length,str.length,0x4e4f534a),Buffer.from(str),ints(bin.length,0x004e4942),bin]))

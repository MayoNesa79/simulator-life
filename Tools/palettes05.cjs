// Procedural albedo, iris, cosmetic and hair coverage fields for our own UVs.
const fs=require('fs'),z=require('zlib')
const sat=x=>Math.max(0,Math.min(x,1)), blend=(a,b,t)=>a.map((v,i)=>v+(b[i]-v)*sat(t))
function be(n){const b=Buffer.alloc(4);b.writeUInt32BE(n>>>0);return b}
function chunk(key,payload){
 let data=Buffer.concat([Buffer.from(key),payload]),c=-1
 for(let b of data){c^=b;for(let i=0;i<8;i++)c=c&1?0xedb88320^(c>>>1):c>>>1}
 return Buffer.concat([be(payload.length),data,be(~c)])
}
function map(name,n,shader){
 const stride=n*4+1,raw=Buffer.alloc(stride*n)
 for(let j=0;j<n;j++)for(let i=0;i<n;i++){
  let c=shader((i+.5)/n,1-(j+.5)/n)
  for(let k=0;k<4;k++)raw[j*stride+1+4*i+k]=Math.round(255*sat((c[k]??255)/255))
 }
 fs.writeFileSync('Saved/'+name+'.png',Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),chunk('IHDR',Buffer.concat([be(n),be(n),Buffer.from([8,6,0,0,0])])),chunk('IDAT',z.deflateSync(raw)),chunk('IEND',Buffer.alloc(0))]))
}
for(let preset=0;preset<3;preset++)map('SkinPalette'+preset,1024,(u,v)=>{
 let x=Math.abs(u*2-1),y=5.53+2.28*v
 const gauss=(a,b,r,s)=>Math.exp(-(((x-a)/r)**2+((y-b)/s)**2))
 let c=[223,170,145]
 c=blend(c,[248,202,176],.46*gauss(0,6.64,.65,.85))
 c=blend(c,[215,104,106],(.30+.08*preset)*gauss(.416,6.51,.207,.135))
 c=blend(c,[206,107,94],.34*gauss(0,6.51,.111,.08))
 c=blend(c,[121,61,59],.56*gauss(.079,6.422,.041,.024))
 c=blend(c,[255,218,193],.60*gauss(.015,6.63,.042,.18))
 c=blend(c,[148,79,74],(.5+.08*preset)*gauss(.314,6.842,.204,.087))
 c=blend(c,[101,56,51],.28*gauss(.318,6.749,.148,.027))
 c=blend(c,[248,202,177],.43*gauss(.33,6.706,.155,.032))
 let center=6.163+.036*sat(x/.21)**2, half=.112*Math.sqrt(sat(1-(x/.215)**2))*(1-.21*Math.exp(-((x*x)/.0015)))
 let amount=sat((half-Math.abs(y-center)+.009)/.029)*sat((.23-x)/.037)
 c=blend(c,[[184,91,88],[183,57,73],[146,43,69]][preset],amount*.92)
 c=blend(c,[104,41,43],.72*gauss(0,center,.168,.013))
 c=blend(c,[255,170,152],.43*gauss(.048,6.118,.098,.014))
 const grain=(Math.sin(u*4113+v*1187)+Math.sin(v*2184-u*3271))*.85
 return c.map(t=>t+grain)
})
map('Iris05',512,(u,v)=>{
 let x=u*2-1,y=v*2-1,r=Math.hypot(x,y),a=Math.atan2(y,x)
 let c=blend([234,224,212],[198,138,134],sat((r-.54)*2)*.53)
 let fiber=Math.sin(a*75+Math.cos(a*19)*2+r*3)*9+Math.sin(a*127)*7
 let iris=blend([108+fiber,138+fiber,124+fiber],[153+fiber,108+fiber*.8,61],sat((.45-r)*6))
 iris=blend(iris,[31,32,36],sat((r-.407)*16))
 iris=blend(iris,[22,16,24],sat((.23-r)*60))
 c=blend(c,iris,sat((.49-r)*65))
 c=blend(c,[40,25,40],.48*sat((y+.1)*2))
 c=blend(c,[255,250,240],sat((.077-Math.hypot(x+.173,y-.166))*70))
 c=blend(c,[248,233,201],.76*sat((.034-Math.hypot(x-.18,y+.119))*110))
 return c
})
map('Fine05',256,(u,v)=>[66,32,25,255*sat(5*Math.min(v,1-v))*sat(15*u)*sat(12*(1-u))])
map('Strand05',512,(u,v)=>{
 let s=u+.018*Math.sin(v*4+u*8),t=Math.sin(s*196)*.16+Math.cos(s*530)*.11+Math.cos(s*71)*.09
 let level=(1+t)*(.7+.30*Math.sin(v*2.9))
 return [94*level,55*level,44*level,255*sat(12*Math.min(u,1-u)+t)*sat((1-v)*8+t)]
})

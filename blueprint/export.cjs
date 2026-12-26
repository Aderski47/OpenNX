// Run with Node from this directory. Binary STL uses X right, Z up.
const fs=require('node:fs');
const src=fs.readFileSync('index.html','utf8').split('<script>')[1].split('// END GEOMETRY')[0];
const {verts,faces}=Function(src+'; return {verts,faces}')();
const buf=Buffer.alloc(84+50*faces.length);
buf.write('OpenNX NX2000 | visual reference | millimetres');
buf.writeUInt32LE(faces.length,80);
let cursor=84;
function vector(v){for(const n of v){if(!Number.isFinite(n))throw Error('invalid face');buf.writeFloatLE(n,cursor);cursor+=4}}
for(const face of faces){
 const [a,b,c]=face.map(i=>{const [x,y,z]=verts[i];return [x,-z,y+32.6]});
 const u=b.map((v,i)=>v-a[i]),v=c.map((w,i)=>w-a[i]);
 const n=[0,1,2].map(i=>u[(i+1)%3]*v[(i+2)%3]-u[(i+2)%3]*v[(i+1)%3]);
 vector(n.map(x=>x/Math.hypot(...n)));vector(a);vector(b);vector(c);cursor+=2;
}
fs.writeFileSync('NX2000.stl',buf);
console.log(faces.length,'triangles');

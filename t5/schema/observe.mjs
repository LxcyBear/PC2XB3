// Offsets only. The converter must independently open and verify each original.
import fs from 'node:fs'
import crypto from 'node:crypto'
import zlib from 'node:zlib'
import path from 'node:path'
const [family, file, out, cache = '.cache/schema'] = process.argv.slice(2)
if (!['T5', 'T5Xenon'].includes(family) || !out) throw Error('observe.mjs T5|T5Xenon input.ff|.zone output.jsonl [cache]')
const sha = b => crypto.createHash('sha256').update(b).digest('hex')
const wasm = fs.readFileSync(path.join(cache, family+'.wasm'))
const input = fs.readFileSync(file)
// PC zones are zlib after a 12-byte header. Xbox 360 zones must be decoded with T5Zone first.
const compressed = family==='T5' && input.subarray(0,8).toString() === 'IWffu100'
if (!compressed && !file.endsWith('.zone')) throw Error('Expected unsigned fastfile or decompressed zone')
const zone = compressed ? zlib.inflateSync(input.subarray(12)) : input
const read = family==='T5' ? i=>zone.readUInt32LE(i) : i=>zone.readUInt32BE(i)
if (compressed && (family==='T5'?input.readUInt32LE(8):input.readUInt32BE(8))!==473)throw Error('Wrong version')
const sizes = Array.from({length:7}, (_,i)=>read(8+i*4))
const tmp = out+'.tmp-'+process.pid
const header = {schema:'T5.Layout.v1',family,observer:sha(wasm),source:sha(input),zone:sha(zone),length:zone.length,sizes}
if(fs.existsSync(out)){
 const fd=fs.openSync(out,'r')
 const b=Buffer.alloc(1024)
 fs.readSync(fd,b)
 fs.closeSync(fd)
 if (JSON.stringify(header)===b.toString().split('\n')[0]) {console.log('Cached',out);process.exit(0)}
 throw Error('Different input/observer at '+out)
}
let rows = '', lastRoot=-1, lastName='', events=0, named=0, main=0, delay=0, fd=fs.openSync(tmp,'wx')
const history=[]
function write(row){
 rows+=JSON.stringify(row)+'\n'
 if (rows.length>262144){fs.writeSync(fd,rows);rows=''}
}
write(header)
let memory
const names=new Map()
function name(addr, constant){
 if(constant && names.has(addr)) return names.get(addr)
 const end=memory.indexOf(0,addr)
 if(!addr || end<addr || end-addr>4096)throw Error('String out of range '+addr)
 const s=memory.toString('latin1',addr,end)
 if(constant)names.set(addr,s)
 return s
}
function event(...row){
 events++
 for(let i=0;i<row.length;++i)row[i]>>>=0
 const id=row[0]
 if(id===1 || id===5)row[4]=name(row[4],true)
 if(id===7){row[3]=lastName=name(row[3],false);named++}
 if(id===10)lastRoot=row[1]
 if(id===12){main=row[1];delay=row[2]}
 if(history.length>=10)history.shift()
 history.push(row)
 while(row.at(-1)===0 && row.length>2)row.pop()
 write(row)
}
try {
 const {instance:{exports:e}}=await WebAssembly.instantiate(wasm,{env:{event,issue(...v){throw Error('Layout fault [line, input, block, position, actual, limit] '+v.map(x=>x>>>0).join(' '))}}})
 const n=e.base()+zone.length+sizes.reduce((a,b)=>a+b,0)+32*1024*1024
 if(n>1500000000)throw Error('Zone too large')
 e.memory.grow(Math.ceil(n/65536)-e.memory.buffer.byteLength/65536)
 memory=Buffer.from(e.memory.buffer)
 zone.copy(memory,e.base())
 e.walk(zone.length)
 if(main+delay!==zone.length || ![main,zone.length].includes(read(0)+36))throw Error('Payload length '+[main,delay,zone.length,read(0)+36])
 fs.writeSync(fd,rows)
 fs.closeSync(fd)
 fs.renameSync(tmp,out)
 console.log(out, {roots:lastRoot+1, named,main,delay,events})
} catch (e){
 console.error('Last root and name',lastRoot,lastName,JSON.stringify(history))
 fs.closeSync(fd);fs.unlinkSync(tmp);throw e
}

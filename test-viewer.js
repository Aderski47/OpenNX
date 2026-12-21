const assert = require('node:assert/strict')
const fs = require('node:fs')
const vm = require('node:vm')
const rows = []
const elements = {file:{},result:{},rows:{
  replaceChildren(){ rows.length=0 },
  insertRow(){ const row=[]; rows.push(row); return {insertCell(){
    const cell={}; row.push(cell); return cell
  }} }
}}
const html=fs.readFileSync('Read-log.html','utf8')
vm.runInNewContext(html.split('<script>')[1].split('</script>')[0],
  {document:{getElementById:id=>elements[id]}})
async function load(text){
  await elements.file.onchange({target:{files:[{size:text.length,text:async()=>text}]}})
}
async function test(){
  await load('OpenNX-0.1.0|unknown|0|abcd\r\nOpenNX-0.1.1|unknown|1|abcd\nOpenNX-0.1.1|unknown|2|unknown\nbad')
  assert.equal(rows.length,3)
  assert.equal(elements.result.textContent,'3 launches   ·   1 distinct known boot IDs   ·   1 unrecognized lines')
  await load('x'.repeat(70001))
  assert.equal(rows.length,0)
  assert.match(elements.result.textContent,/Unexpected file size/)
  console.log('PASS: viewer versions, repeated IDs, missing IDs, invalid and oversized input')
}
test().catch(e=>{console.error(e);process.exitCode=1})

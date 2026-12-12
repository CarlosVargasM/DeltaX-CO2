import test from 'node:test';import assert from 'node:assert/strict';import {request,checksum,decode,parser} from './serial.mjs';
const frame=Uint8Array.from([255,134,1,244,71,0,0,0,62]);
test('read-only command and synthetic 500 ppm frame',()=>{assert.deepEqual([...request()],[255,1,134,0,0,0,0,0,121]);assert.equal(checksum(frame),62);assert.equal(decode(frame),500);let bad=frame.slice();bad[8]=0;assert.equal(decode(bad),null)});
test('fragmented serial frames and noise',()=>{let p=parser();assert.deepEqual(p(Uint8Array.from([5,4,...frame.slice(0,3)])),[]);assert.deepEqual(p(frame.slice(3)),[500]);assert.deepEqual(p(Uint8Array.from([...frame,...frame])),[500,500])});

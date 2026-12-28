// SPDX-License-Identifier: GPL-3.0-only
// Asks the finished demo the way the page does: node demo/test.js FOLDER
'use strict';
const assert = require('assert'), fs = require('fs'), path = require('path'), vm = require('vm');
const folder = path.resolve(process.argv[2]);

(async () => {
  Object.assign(globalThis, {
    window: globalThis, createClock: require(path.join(folder, 'clock.js')), location: { reload() {} },
    MutationObserver: class { observe() {} },
    document: { currentScript: { dataset: { version: '1' } }, documentElement: { lang: 'en' }, createElement: () => ({}), getElementById: () => ({ replaceChildren() {} }) },
  });
  vm.runInThisContext(fs.readFileSync(path.join(folder, 'demo.js'), 'utf8'));
  const get = async name => (await fetch(`/api/${name}`)).json();
  const post = async (name, body = '') => fetch(`/api/${name}`, { method: 'POST', body: typeof body === 'string' ? body : body instanceof Uint8Array ? body : new URLSearchParams(body).toString() });
  const frame = async () => new Uint8Array(await (await fetch('/api/frame')).arrayBuffer()).slice(8);

  const { settings, status } = await get('state');
  assert(settings.fx && settings.sandglass && status.timeValid && status.sentence && status.network === 'online');
  assert((await get('plates')).length === 36 && (await get('effects')).effects.length > 180);
  assert.equal((await frame()).length, 768);
  let lit = false;  // at night the words come up from the dark
  for (let i = 0; i < 40 && !lit; i++) {
    await new Promise(done => setTimeout(done, 50));
    lit = (await frame()).some(value => value);
  }
  assert(lit, 'the picture stays dark');

  assert((await post('settings', { fx: 0, wordDay: 'ff0000', textBri: 30 })).ok && (await get('state')).settings.wordDay === '#ff0000');
  assert.equal((await post('settings', { plate: 99 })).status, 400);
  assert.equal((await post('password', { new: 'something' })).status, 400);
  assert((await post('timer', { seconds: 60 })).ok);
  await frame();
  assert.equal((await get('state')).status.timer, 60);
  await post('timer', { seconds: 0 });

  const film = new Uint8Array(256 + 768);
  film.set([87, 67, 70, 49, 1]);
  assert((await post('film?number=2', film)).ok && (await get('state')).status.films[1] === 1);
  assert.equal(new Uint8Array(await (await fetch('/api/film?number=2')).arrayBuffer()).length, film.length);
  assert.equal((await post('film?number=2', film.slice(1))).status, 400);

  // Every effect, a few pictures each
  for (const [number] of (await get('effects')).effects) {
    assert((await post('settings', { fx: 1, fxId: number })).ok);
    for (let i = 0; i < 3; i++) await frame();
  }
  console.log('Demo: answers like the clock, all effects run');
})().catch(error => { console.error(error); process.exit(1); });

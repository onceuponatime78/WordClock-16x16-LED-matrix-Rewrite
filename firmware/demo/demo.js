// SPDX-License-Identifier: GPL-3.0-only
// Takes the place of the clock in the browser: answers the requests of web/app.js with the firmware as WebAssembly.
// Like src/web.cpp and src/main.cpp, but the network and the smart home are only pretended. Nothing is stored.
'use strict';
{
  const version = document.currentScript.dataset.version;
  const TEMPERATURE = 6.4, WEATHER = 61;  // light rain
  const german = navigator.language.startsWith('de');
  const begun = performance.now();
  let run, effects, revision = 1, known = '', last = {}, filmChanges = 0, found = '', token = '0123456789abcdef0123456789abcdef';
  const films = {}, network = { name: 'Home', offline: false, result: '', scanUntil: 0 };

  const ready = createClock().then(clock => {
    run = line => clock.ccall('command', 'string', ['string'], [line]);
    effects = run('effects');
    run(`set plate=${german ? 0 : 1}&fx=1&sandglass=1`);
  });

  const settings = () => JSON.parse(run('settings'));
  const hasWeather = s => !!s.place && (s.weather || s.skyFx || s.pet || s.rainWarn);

  function frame() {
    const now = new Date(), weather = hasWeather(settings());
    run(`temperature ${weather ? TEMPERATURE : 'none'}`);
    run(`sky ${weather ? WEATHER : 0}`);
    const day = Date.UTC(now.getFullYear(), now.getMonth(), now.getDate()) / 864e5;
    run(`tomorrow ${day + 1}`);
    const parts = run(`frame ${Math.round(performance.now() - begun)} 1 ${now.getHours()} ${now.getMinutes()} ${now.getSeconds()} ${Math.floor(Math.random() * 2 ** 31)} ${day} ${-now.getTimezoneOffset()}`).split(' ');
    const [moving, night, limit, effect, reminded, timer, timerEnd, alarm, dayStart, dayEnd, game, score, waking, solar, battery, car, sky, pixels] = parts;
    const text = value => value === '-' ? '' : value;
    last = {
      night: night === '1', limit: +limit, effect: +effect, reminded: +reminded, alarm: alarm === '1', dayStart: +dayStart, dayEnd: +dayEnd,
      game: text(game), score: text(score), waking: waking === '1', solar: +solar, battery: +battery, car: +car, sky: text(sky), sentence: parts.slice(18).join(' '),
      time: `${String(now.getHours()).padStart(2, '0')}:${String(now.getMinutes()).padStart(2, '0')}`,
    };
    const news = JSON.stringify(last) + timerEnd;
    if (news !== known) known = news, revision++;
    last.timer = +timer;
    return { moving: moving === '1', pixels };
  }

  function state() {
    frame();
    const values = Object.assign(settings(), { ssid: network.name, offline: network.offline }), weather = hasWeather(values);
    return {
      revision, settings: values, token, maxBrightness: 50,
      status: {
        ...last, version, timeValid: true, temperature: weather ? TEMPERATURE : null, weather: weather ? 'ok' : 'off',
        mqtt: values.mqtt && values.mqttHost ? 'connected' : 'off', hasMqttPassword: false,
        network: network.offline ? 'offline' : 'online', wifiResult: network.result, address: '192.168.1.42', ssid: network.name, signal: -58,
        scanning: performance.now() < network.scanUntil, hasPassword: false, hasApPassword: false,
        uptime: Math.round((performance.now() - begun) / 1000), memory: 84000, memoryLow: 50000, memoryBlock: 74000, restartReason: 1, crash: false,
        films: [1, 2, 3, 4].map(number => films[number] ? films[number][4] : 0), filmChanges, update: found, latest: found && version, newer: false,
      },
      networks: [{ ssid: 'Home', signal: -52, open: false }, { ssid: 'Neighbour 5G', signal: -71, open: false }, { ssid: 'Café', signal: -83, open: true }],
    };
  }

  const json = (data, status = 200) => new Response(typeof data === 'string' ? data : JSON.stringify(data), { status, headers: { 'Content-Type': 'application/json' } });
  const wrong = error => json({ error }, 400);
  const later = (ms, change) => setTimeout(() => { change(); revision++; }, ms);

  function get(path, query) {
    if (path === 'state') return json(state());
    if (path === 'plates' || path === 'effects') return json(path === 'effects' ? effects : run('plates'));
    if (path === 'update') return json({ status: found, newer: false, percent: -1, ...(found && { version, notes: '' }) });
    if (path === 'film') return films[query.get('number')] ? new Response(films[query.get('number')]) : json({ error: 'empty' }, 404);
    if (path !== 'frame') return json({ error: 'url' }, 404);
    const { moving, pixels } = frame(), data = new Uint8Array(8 + 768);
    new DataView(data.buffer).setUint32(0, revision, true);
    data[4] = moving;
    for (let i = 0; i < 768; i++) data[8 + i] = parseInt(pixels.substr(2 * i, 2), 16);
    return new Response(data);
  }

  function saveFilm(number, data) {
    if (!/^[1-4]$/.test(number) || (data.length && (String.fromCharCode(...data.subarray(0, 4)) !== 'WCF1' || data[4] < 1 || data[4] > 42 || data.length !== 256 + 768 * data[4]))) return wrong('film');
    if (data.length) films[number] = data;
    else delete films[number];
    run(`film ${number} ${Array.from(data, byte => byte.toString(16).padStart(2, '0')).join('')}`);
    filmChanges++;
    revision++;
    return json({ changes: filmChanges });
  }

  function post(path, query, body) {
    if (path === 'film') return saveFilm(query.get('number'), body instanceof Uint8Array ? body.slice() : new Uint8Array());
    const params = path === 'key' ? query : new URLSearchParams(body), value = name => params.get(name) || '';
    const commands = {  // what the page asks for and what the firmware is told
      settings: () => `set ${params}`, text: () => `text ${value('text').replaceAll('\n', ' ')}`, show: () => `show ${value('seconds')}`,
      digital: () => 'digital', temperature: () => 'temperature', timer: () => `timer ${value('seconds')}`, dismiss: () => `dismiss ${value('word')}`,
      brightness: () => `limit ${value('limit')}`, act: () => `act ${value('name')}`, spell: () => `spell ${value('text')}`,
      game: () => `game ${value('name')}`, key: () => `key ${value('key')} ${value('player')}`,
    };
    const pretended = {
      time() {}, logout() {}, login() {},
      scan() { network.scanUntil = performance.now() + 2000; later(2050, () => {}); },
      wifi() { network.result = 'trying'; later(2500, () => Object.assign(network, { result: 'connected', name: value('ssid'), offline: false })); },
      offline() { network.offline = value('on') === '1'; },
      token() { token = Array.from(crypto.getRandomValues(new Uint8Array(16)), byte => byte.toString(16).padStart(2, '0')).join(''); },
      update() { found = 'searching'; later(1000, () => { found = 'ok'; }); },
      'update/check'() { pretended.update(); },
      restart() { setTimeout(() => location.reload(), 1500); },
      reset() { pretended.restart(); },
    };
    if (Object.hasOwn(pretended, path)) pretended[path]();
    else {
      const command = Object.hasOwn(commands, path) ? commands[path]() : ['signal', 'letters', 'oracle', 'wake/off', 'score', 'score/reset'].includes(path) ? `do ${path} ${params}` : '';
      if (!command) return wrong('demo');  // a password, for example
      const error = run(command);
      if (error) return wrong(error);
    }
    revision++;
    return json(path === 'settings' ? { revision } : path === 'token' ? { token } : {});
  }

  const realFetch = window.fetch.bind(window);
  window.fetch = async (address, options = {}) => {
    if (typeof address !== 'string' || !address.startsWith('/api/')) return realFetch(address, options);
    await ready;
    const url = new URL(address, 'http://clock'), path = url.pathname.slice(5);
    return options.method === 'POST' ? post(path, url.searchParams, options.body) : get(path, url.searchParams);
  };

  // The page has its own choice of the language.
  const explain = () => {
    const isGerman = document.documentElement.lang === 'de';
    const link = (text, href) => Object.assign(document.createElement('a'), { textContent: text, href });
    document.getElementById('demo').replaceChildren(
      isGerman ? 'Demo: Die Uhr läuft nur in deinem Browser. ' : 'Demo: this clock runs in your browser only. ',
      link(isGerman ? 'Auf der echten Uhr installieren' : 'Install it on a real clock', '../'), ' · ', link('GitHub', 'https://github.com/onceuponatime78/WordClock-16x16-LED-matrix-Rewrite'));
  };
  new MutationObserver(explain).observe(document.documentElement, { attributeFilter: ['lang'] });
  explain();
}

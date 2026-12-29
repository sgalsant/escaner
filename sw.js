// Permite abrir la app sin conexión.
// La página se pide siempre a la red, y solo si no responde se usa la copia guardada: así las mejoras llegan solas.
const CACHE = 'escaner-v1';
const BASE = ['./', 'manifest.webmanifest', 'iconos/icono-192.png', 'iconos/icono-512.png'];
const FIJOS = ['fonts.googleapis.com', 'fonts.gstatic.com', 'cdn.jsdelivr.net']; // tipografía y detector de bordes: no cambian

self.addEventListener('install', e => {
  e.waitUntil(caches.open(CACHE).then(c => c.addAll(BASE)).then(() => self.skipWaiting()));
});

self.addEventListener('activate', e => {
  // el dominio se comparte con otras apps: solo se borran las copias antiguas de esta
  e.waitUntil(caches.keys()
    .then(ks => Promise.all(ks.filter(k => k.startsWith('escaner-') && k !== CACHE).map(k => caches.delete(k))))
    .then(() => self.clients.claim()));
});

const guardar = (req, res) => {
  if (res && (res.ok || res.type === 'opaque')) { const copia = res.clone(); return caches.open(CACHE).then(c => c.put(req, copia)).catch(() => {}); }
  return Promise.resolve();
};

async function redPrimero(e) {
  const clave = e.request.mode === 'navigate' ? './' : e.request;
  const red = fetch(e.request).then(res => { e.waitUntil(guardar(clave, res)); return res; });
  red.catch(() => {});
  const copia = await caches.match(clave);
  if (!copia) return red;
  const espera = new Promise(r => setTimeout(() => r(copia), 4000)); // con mala cobertura no se queda esperando
  return Promise.race([red.catch(() => copia), espera]);
}

async function copiaPrimero(e) {
  const copia = await caches.match(e.request);
  if (copia) return copia;
  const res = await fetch(e.request);
  e.waitUntil(guardar(e.request, res));
  return res;
}

self.addEventListener('fetch', e => {
  if (e.request.method !== 'GET') return;
  const u = new URL(e.request.url);
  if (u.origin === location.origin) e.respondWith(redPrimero(e));
  else if (FIJOS.includes(u.hostname)) e.respondWith(copiaPrimero(e));
});

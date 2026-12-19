# Comments of tools/release/web/sw.js

Raw material, not published: the comments removed from `tools/release/web/sw.js` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````js
// The service worker of the published site (tools/release/package_web.sh): keeps the page's
````

Before: `const cache_name = 'kinetra-lab-@VERSION@';`

## Line 2

````js
// files in a cache named after the build, so the page runs offline and installs to a home
````

Before: `const cache_name = 'kinetra-lab-@VERSION@';`

## Line 3

````js
// screen. A new build brings a new sw.js, which fills its own cache and drops the old one.
````

Before: `const cache_name = 'kinetra-lab-@VERSION@';`

## Line 8

````js
// Around the browser's HTTP cache, which Pages fills for ten minutes: a version deployed
````

Before: `const requests = files.map((file) => new Request(file, { cache: 'reload' }));`

## Line 9

````js
// within them would otherwise cache the previous version's script or WebAssembly.
````

Before: `const requests = files.map((file) => new Request(file, { cache: 'reload' }));`

## Line 23

````js
// Network first, the cache when offline: the site's root shows main's newest merge
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 24

````js
// (SMB-M87/Kinetra-Lab#1013), so a new publication must never be hidden behind an older build
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 25

````js
// in the cache. Asked with no-cache, so the browser's HTTP cache, which Pages fills for ten
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 26

````js
// minutes, revalidates too; a page file that arrives also refreshes the cache, so offline gets
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 27

````js
// the last build seen. Only the page's own files are answered: every other request of the site
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 28

````js
// (/progress/ and its clips, /coverage/, a slash-less /progress that Pages redirects) goes to the
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 29

````js
// network untouched, with its redirect mode and headers. The query (?arg=...) selects a world,
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 30

````js
// not a file, so it is ignored.
````

Before: `const page_files = new Set(files.map((file) => new URL(file, self.registration.scope).href));`

## Line 40

````js
// A navigation's Request cannot be copied with options, so the fetch is made from its URL;
````

Before: `fetch(request.url, { cache: 'no-cache', credentials: 'same-origin' })`

## Line 41

````js
// the page's files are plain files that Pages serves without a redirect, and a redirected
````

Before: `fetch(request.url, { cache: 'no-cache', credentials: 'same-origin' })`

## Line 42

````js
// answer falls back to the request as the browser made it.
````

Before: `fetch(request.url, { cache: 'no-cache', credentials: 'same-origin' })`

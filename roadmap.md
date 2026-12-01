# Roadmap

Work through the steps in order. Each step should end with code that builds, passes `make test` and `make debug-test`, and is understood by its author.

**Current scope: Stage 1.** Later stages are optional and can be picked up at any pace.

---

## Stage 1: A working ray tracer (current)

Follows the ideas in *Ray Tracing in One Weekend* (free online), written in C.

### Step 0: Setup
- [x] Install the toolchain in WSL Ubuntu: `sudo apt install build-essential`
- [x] `.gitignore` (`build/`, `*.ppm`), MIT license
- [x] Makefile with `all`, `run`, `debug`, `test`, `debug-test`
- [x] Minimal assert-based test runner
- [x] Write a gradient image to a PPM file
**Done when:** `make run` produces a gradient image you can open.

### Step 1: Vectors and rays
- [x] `Vec3` with add, subtract, scale, dot, cross, length, normalize
- [x] Unit tests for each `Vec3` function
- [x] `Ray` with origin, direction and `ray_at(r, t)`
- [ ] Simple camera that shoots one ray per pixel; draw a sky gradient based on ray direction
**Done when:** tests pass and the sky gradient comes from actual rays.

> **Left off here (2026-11-23):** next is the camera (`camera.h/.c`) and sky color (`render.h/.c`).
> Open question to start with: what can the `Camera` struct compute once and store, so the
> per-pixel ray function does less work? Notes: `docs/vec3.md`.

### Step 2: Spheres
- [ ] Ray–sphere intersection returning a `HitRecord` (t, point, normal, front_face)
- [ ] Tests: hit, miss, grazing hit, ray starting inside the sphere
- [ ] Shade by surface normal (a classic debug image)
- [ ] A list of spheres; return the closest hit
**Done when:** a sphere sitting on a large "ground" sphere renders with normal shading.

### Step 3: Sampling and diffuse material
- [ ] Seeded RNG (see `skills.md`)
- [ ] Multiple samples per pixel (antialiasing)
- [ ] Lambertian (diffuse) material with recursive bounces and a max depth
- [ ] Gamma correction
**Done when:** a soft, grey, diffuse scene renders without visible jagged edges or black speckles.

### Step 4: Metal and glass
- [ ] Metal material with fuzz
- [ ] Dielectric (glass) material: refraction, total internal reflection, Schlick
- [ ] Scene: ground + three spheres (diffuse, metal, glass)
**Done when:** the three-sphere scene looks right.

### Step 5: Camera and final render
- [ ] Positionable camera: field of view, look-from / look-at, aspect ratio
- [ ] Optional: defocus blur (depth of field)
- [ ] Command-line options: width, samples per pixel, output file
- [ ] Time the render and print it
- [ ] README with a rendered image and build instructions
**Done when:** you can render a scene you designed, and explain how each part works.

---

## Stage 2: Performance (later, pick one topic at a time)
Before starting, fix a benchmark setting (scene, resolution, samples, seed) and record times in `bench/RESULTS.md` (date, commit, CPU, compiler, settings, time).

### 2a: Multithreading
- [ ] Split the image into tiles (e.g. 32×32)
- [ ] pthreads worker pool taking tiles from an atomic counter
- [ ] Per-thread RNG state; verify the image is identical to the single-threaded one
- [ ] `make tsan` target and a clean ThreadSanitizer run
- [ ] Benchmark 1 vs N threads

### 2b: Triangles and meshes
- [ ] Ray–triangle intersection (Möller–Trumbore) + tests
- [ ] `.obj` loader (positions + faces), using a small model first
- [ ] Benchmark a mesh scene without acceleration (low resolution and samples)

### 2c: BVH acceleration
- [ ] AABB and slab test
- [ ] BVH build (start with a midpoint split, then binned SAH)
- [ ] Flattened node array and iterative traversal
- [ ] Test: BVH and brute force give the same hit `t` for random rays
- [ ] Benchmark with and without the BVH

---

## Stage 3: Web (later)
- [ ] Install emsdk; `make wasm` for a single-threaded build
- [ ] Draw the framebuffer to an HTML `<canvas>` (convert to RGBA8)
- [ ] Progressive rendering: draw tiles as they finish, don't block the page
- [ ] Basic controls: samples per pixel, scene picker, orbit camera
- [ ] Deploy (GitHub Pages works for single-threaded)
- [ ] Optional: multithreaded wasm build (needs COOP/COEP headers and a host that sets them, e.g. Netlify or Cloudflare Pages), with JS falling back to the single-threaded build when `crossOriginIsolated` is false

---

## Stage 4: Polish and extras (later)
- Image regression tests against stored reference renders
- CI (GitHub Actions): build, test, sanitizers
- Wasm SIMD, benchmarked; native vs wasm benchmark table
- Textures and HDR environment maps
- Emissive materials and lights
- Denoising
- Fixed-point port for a microcontroller with a small display

## Out of scope
- GPU rendering, real-time game engine features, a GUI scene editor

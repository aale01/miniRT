*This project has been created as part of the 42 curriculum by abecucci.*

# miniRT

## Description

`miniRT` is a small C ray tracer built as an introduction to computer-generated images and 3D geometry. It reads a plain-text `.rt` scene, casts camera rays through a fixed-size image plane, finds the nearest intersection with each object, shades the hit, and displays the result in a MiniLibX window.

The renderer supports spheres, infinite planes, and finite closed cylinders. A scene has one ambient-light definition, one camera, and one point light; objects can be repeated. The project also includes interactive camera, light, and object manipulation, plus a coarse preview renderer for responsive mouse drags.

### Contents

- [Features](#features)
- [Instructions](#instructions)
  - [Requirements](#requirements)
  - [Build](#build)
  - [Run](#run)
    - [Scene picker script](#scene-picker-script)
    - [Optional Valgrind helper](#optional-valgrind-helper)
  - [Scene file format](#scene-file-format)
    - [Minimal scene](#minimal-scene)
  - [Interactive controls](#interactive-controls)
- [Test Scenes](#test-scenes)
  - [Peer-evaluation scene pack (corr-sheet)](#peer-evaluation-scene-pack-corr-sheet)
  - [Peer-evaluation scene pack (plus)](#peer-evaluation-scene-pack-plus)
  - [Example scene pack](#example-scene-pack)
- [Technical choices](#technical-choices)
  - [Rendering model and current limitations](#rendering-model-and-current-limitations)
  - [Lighting and shadows](#lighting-and-shadows)
  - [Project Structure](#project-structure)
- [Resources](#resources)
- [Use of AI](#use-of-ai)

## Features

- 800 × 600 image rendered through the Linux MiniLibX implementation in `mlx_Linux/`.
- Pinhole camera with a horizontal field of view, camera basis vectors, and one primary ray per pixel in a full render.
- Sphere, plane, and finite-cylinder intersections, including the cylinder's two circular caps.
- Ambient and Lambertian diffuse shading, nearest-hit selection, and hard shadow rays.
- A black background for rays that miss all scene objects.
- Interactive selection, translation, rotation, resizing, and adjustable block-sampled previews.
- Example `.rt` scenes under `scenes/` for checking camera orientation, primitives, lighting, and mixed geometry.

## Instructions

### Requirements

The project is set up for Linux and X11. You need a C compiler, `make`, the X11 development headers and extensions required by MiniLibX, and the system libraries used at link time. The root `Makefile` links `Xext`, `X11`, `m`, and `z`; the bundled `mlx_Linux` lists MiniLibX's Linux build requirements (including X11, XShm/`libxext-dev`, and BSD utility development files). A working X11 display is needed to open the application window.

On Debian/Ubuntu, the bundled MiniLibX documentation gives this example for its dependencies:

```sh
sudo apt-get install xorg libxext-dev zlib1g-dev libbsd-dev
```

Install any additional development package needed by the local system for the linked zlib/X11 libraries before building.

### Build

From the repository root, run:

```sh
make
```

The root `Makefile` builds `libft/libft.a` and `mlx_Linux` when needed, compiles the project sources, and creates the `miniRT` executable. It uses `cc` with `-Wall -Wextra -Werror` and debug information.

Useful Makefile targets:

| Target | Effect |
| --- | --- |
| `make` or `make all` | Build `miniRT` and its bundled dependencies. |
| `make clean` | Remove project objects/dependency files and invoke the dependency clean targets. |
| `make fclean` | Remove the executable and generated project/dependency artifacts. |
| `make re` | Clean and rebuild. |
| `make bonus` | Alias for `all`; it does not enable a separate bonus renderer. |

### Run

Pass exactly one scene path as the program argument. Paths are relative to the current working directory, so from the repository root you can run:

```sh
./miniRT scenes/scene_subject_test.rt
```

Other useful scenes include:

```sh
./miniRT scenes/sphere_test1.rt
./miniRT scenes/cylinder_axes.rt
./miniRT scenes/mixed_shadows.rt
./miniRT scenes/test_orientamento_1.rt
```

#### Scene picker script

`run.sh` opens fzf or Zenity's file chooser in `scenes/`, filters for `.rt` files, and launches the selected scene. Browse into a subfolder in the chooser to find scenes there.

Build `miniRT` first with `make`; the script does not build it automatically. It requires `zenity` (for when `fzf` is not installed) and a graphical Linux desktop session, and can be run from the project root with:

```sh
./run.sh
```

The script locates the project directory relative to itself, so it can also be started from another working directory. Closing the dialog without choosing a scene prints `No file selected.` and exits without launching the renderer.

#### Optional Valgrind helper

`valgrind.sh` opens the same folder-based fzf/Zenity chooser and runs the selected scene under Valgrind with full leak checking. It requires `zenity` (same as for `run.sh`) and `valgrind` in addition to the application, and is an optional convenience rather than a build or test target:

```sh
./valgrind.sh
```

Press `H` to show or hide the controls overlay. Press `ESC` or use the window's close button to quit. The program reports malformed input to standard error as `Error` followed by a specific message, then exits rather than opening a scene that failed to parse.

### Scene file format

Each non-empty line describes one element. Elements can appear in any order, and multiple spaces between fields are accepted. Separate fields with literal spaces; keep each comma-separated vector together with no spaces inside it. The parser does not implement comments or a general-purpose whitespace/number syntax, so use the examples below as the canonical format.

| Identifier | Syntax | Meaning |
| --- | --- | --- |
| `A` | `A <ratio> <R,G,B>` | Ambient intensity in `[0,1]` and ambient RGB colour in `[0,255]`. Exactly one is required. |
| `C` | `C <x,y,z> <dx,dy,dz> <horizontal-fov>` | Camera position, non-zero orientation vector, and horizontal field of view in degrees. Exactly one is required. |
| `L` | `L <x,y,z> <brightness> [<R,G,B>]` | Point-light position and intensity in `[0,1]`; an optional RGB value is accepted but currently unused. Exactly one is required. |
| `sp` | `sp <x,y,z> <diameter> <R,G,B>` | Sphere centre, diameter, and object colour. Any number may be specified. |
| `pl` | `pl <x,y,z> <nx,ny,nz> <R,G,B>` | A point on an infinite plane, its non-zero normal, and object colour. Any number may be specified. |
| `cy` | `cy <x,y,z> <ax,ay,az> <diameter> <height> <R,G,B>` | Cylinder centre, axis, diameter, height, and object colour. Any number may be specified. |

RGB channels are numeric values from 0 to 255 and are normalized internally. The parser accepts signed decimal numbers (not exponent notation). Ambient/light ratios must be between 0 and 1; the camera FOV must be greater than 0 and less than 180 degrees; direction-vector components must each be in `[-1,1]`, and the vector must not be zero. Camera and object directions are normalized during parsing. Sphere/cylinder diameters and cylinder height must be positive; scene-file sphere and cylinder dimensions are specified as diameters, even though the intersection code stores a radius internally.

The parser rejects duplicate `A`, `C`, or `L` records, unknown identifiers, incorrect field counts, invalid ranges, missing required records, and files without a `.rt` suffix. Its number parser expects decimal syntax and its tokenization is based on literal spaces and line feeds; avoid tabs, inline comments, scientific notation, and Windows CRLF line endings in hand-written scenes.

#### Minimal scene

```text
A 0.2 255,255,255
C 0,-20,0 0,1,0 70
L -10,-10,10 0.7 255,255,255
sp 0,0,0 10 255,0,0
pl 0,0,-5 0,0,1 0,0,255
cy 8,0,0 0,0,1 4 8 60,100,240
```

### Interactive controls

The window initially marks the camera as the active movement target. `C` and `L` select which target the keyboard and mouse wheel move; disable the active target with the same key before enabling the other.

| Input | Action |
| --- | --- |
| `H` | Toggle the `help` overlay. When hidden, a compact status display remains visible |
| `Left click` | Select the closest object under the cursor; clicking empty space clears the selection |
| `Left-button drag` | Move the selected object in a plane parallel to the camera image plane |
| `Wheel-button drag` | Rotate the camera (`pan`) |
| `Right-button drag` on empty space | Rotate the camera (`pan`) |
| `Right-button drag` on a plane or cylinder | Rotate that object's normal/axis. Spheres are not rotatable |
| `Arrow keys` | Move the active camera or light along the camera's right/up directions |
| `Mouse wheel` `up`/`down` | Move the active camera or light `forward`/`backward` along the camera direction |
| `C` / `L` | Toggle camera/light as the active movement target. Only one can be active at a time |
| `-` / `=` | Decrease/increase the preview block size by one pixel, clamped to 1–64 |
| `[` / `]` | Decrease/increase the selected sphere or cylinder radius by 0.1. The minimum radius is 0.1 |
| `,` / `.` | Decrease/increase the selected cylinder height by 0.1. The minimum height is 0.1 |
| `ESC` or window close button | Close the window and exit |

Mouse drags redraw a block-sampled preview while moving and perform a full render when the drag ends. Camera rotation updates the camera basis; plane/cylinder rotation changes the object's stored normal/axis. The controls are extra interactive conveniences—the scene file itself remains the way to define the initial camera, light, and objects.

## Test Scenes

### Peer-evaluation scene pack (corr-sheet)

You can find these files in the `scenes/peer_eval/corr-sheet` directory.

Run each scene from the repository root, for example:

```sh
./miniRT scenes/peer_eval/corr-sheet/00_basic_sphere.rt
```

or use the `fzf`/`zenity` picker with the `run.sh` script.

| Scene | Correction sheet test |
| --- | --- |
| `00_basic_sphere.rt` | Sphere centered at the origin |
| `01_basic_plane_z0.rt` | Plane with z = 0 |
| `02_basic_cylinder_y.rt` | Cylinder along the y axis |
| `03_translation_two_spheres.rt` | Two coincident spheres; select and drag one along the camera direction by more than its diameter |
| `04_rotation_cylinder_y.rt` | Cylinder along y; rotate it 90 degrees around z using right-button drag on the cylinder |
| `05_intersection_sphere_cylinder.rt` | Intersecting sphere and cylinder |
| `06_repeated_objects.rt` | Two spheres, two cylinders, and a plane |
| `07_camera_from_x.rt` | Camera on x axis, aimed at the origin |
| `08_camera_from_y.rt` | Camera on y axis, aimed at the origin |
| `09_camera_from_z.rt` | Camera on z axis, aimed at the origin |
| `10_camera_random_position.rt` | Camera at an off-axis, non-diagonal position, aimed at the origin |
| `11_brightness_sphere_origin.rt` | Side-lit sphere at the origin |
| `12_brightness_sphere_translated.rt` | Side-lit sphere at a translated position |
| `13_shadow_sphere_on_plane.rt` | Sphere shadow on a plane, viewed from the side |
| `14_complex_shadows.rt` | Multi-object scene for checking overlapping shadows |

### Peer-evaluation scene pack (plus)

You can find these files in the `scenes/peer_eval/corr-plus` directory.

other valid scenes for the evaluation are:

| File | Focus |
| --- | --- |
| `00_required_elements.rt` | One ambient light, camera, point light, sphere, plane, and cylinder. |
| `01_sphere_colors.rt` | Multiple spheres, distinct colors, and nearest-object visibility. |
| `02_planes_and_normals.rt` | Horizontal and vertical planes with mixed objects. |
| `03_cylinder_axes_and_caps.rt` | Cylinders along X, Y, and Z, including visible end caps. |
| `04_camera_positive_z.rt` | Camera looking along positive Z, exercising the world-up fallback. |
| `05_camera_negative_z.rt` | Camera looking along negative Z, exercising the opposite pole. |
| `06_ambient_only.rt` | Maximum ambient ratio and zero point-light intensity. |
| `07_diffuse_and_shadows.rt` | Diffuse lighting, occlusion, and hard shadows on a plane. |
| `08_optional_light_color.rt` | Optional point-light RGB field and colored objects. |
| `09_wide_fov.rt` | Wide but valid 120-degree horizontal field of view. |

**NOTE - invalid scenes**

Files under `invalid/` are intentionally malformed parser inputs. Run them one
at a time; each should print a self-explained error and exit without opening the render window.
They are not scenes expected to render successfully.

### Example scene pack

You can find these files in the `scenes/examples/` directory.

| File | Focus |
| --- | --- |
| `scene_subject_test.rt` | Compact scene using the mandatory element types and fields. |
| `sphere_test1.rt`,`sphere_test2.rt` | Sphere/plane view from opposite camera directions. |
| `spheres_colors.rt` | Several spheres with distinct object colours. |
| `plane_ground.rt` | Plane, coloured spheres, and diffuse shading. |
| `cylinder_axes.rt` | Cylinders with axes along different coordinate directions. |
| `camera_angle.rt` | Mixed primitives viewed with an oblique camera direction. |
| `test_orientamento_1.rt`<br/>`test_orientamento_2.rt`<br/>`test_orientamento_3.rt` | Camera orientation and world-up regression scenes. |
| `light_limits.rt` | Ambient and point-light intensity values, including an optional light RGB field. |
| `mixed_shadows.rt` | Mixed primitives and occlusion/shadow cases. |
| `multi_spheres.rt` | A large arrangement of coloured spheres |

These are visual/manual test inputs, not an automated test suite. There is no dedicated test target in the root `Makefile`.

## Technical choices

### Rendering model and current limitations

The implementation is deliberately small and direct rather than a physically complete renderer. For each pixel in a full render, the camera generates a primary ray; the intersection routines test the scene's objects, and the renderer shades only the nearest valid hit. Rays that miss all objects produce the black background.

- The renderer scans the full object list for each ray; it has no acceleration structure.
- A preview samples the centre of each `preview_step` block and fills that block with the sample colour. It is faster during interactive changes but visibly lower resolution; the initial step is 8 pixels.
- At a hit, the renderer computes the surface normal (sphere, plane, or cylinder) and flips it when needed so it faces against the incoming camera ray. This keeps lighting consistent for visible front-facing surfaces.
- The image dimensions are compile-time constants (`WIDTH` and `HEIGHT` in `inc/defines.h`), not scene settings.
- There are no reflections, refractions, specular highlights, soft shadows, textures, checkerboards, anti-aliasing, or recursive/global illumination. Scene names are not a feature guarantee: for example, `scenes/7_multi_spots.rt` contains a single point light, and spotlights are not implemented.

### Lighting and shadows

The renderer combines a constant ambient term with Lambertian diffuse lighting from a single point light:

- The ambient term is the ambient RGB colour multiplied by the ambient ratio from `A`. It is constant and does not depend on surface orientation or occlusion; it is not a simulation of bounced or indirect light.
- The direct term is Lambertian diffuse shading: `max(0, normal · lightDirection) × lightIntensity`, where `lightDirection` is the normalized vector from the hit point to the point light. A light behind the surface contributes zero; a surface facing the light receives more diffuse illumination as the dot product approaches 1.
- Before adding diffuse light, the renderer casts a shadow ray from a point nudged slightly along the surface normal to avoid immediately re-hitting the same surface. If the nearest intersection is closer than the light, the point is occluded and receives no direct contribution; otherwise the diffuse term is applied. This produces binary, hard-edged shadows.
- Ambient and diffuse terms are added together, with the diffuse term treated as white, and then multiplied channel-by-channel by the object's RGB colour. The optional RGB value on an `L` line is accepted by the parser, but is not used by shading.
- There is one point light only; multiple `L` records are rejected. Direct light does not fade with distance.

### Project structure

- `inc/` — project headers (with shared types, constants, and interfaces)
- `src/` — miniRT source code (parser, vector operations, scene initialization, objects search, lighting, render, etc.)
- `libft/` — local libft copy + Makefile (project's bundled utility library)
- `mlx_Linux` — local mlx_linux copy + Makefile (Bundled Linux/X11 MiniLibX implementation)
- `scenes/` — example and visual regression `.rt` files

At a high level, the full rendering path is `render_scene()` → `get_ray()` → `trace()` → `find_closest()` → `shade()` → `color_to_int()` → `put_pixel()`. `camera_init()` constructs a right/up basis from the view direction; the implementation uses Z as world-up and switches to Y near the Z axis to avoid a degenerate cross product. The FOV is converted to the view-plane half-width with `tan(FOV / 2)`, with the half-height derived from the 800:600 aspect ratio.

## Resources

- The project specification and required scene format: [`en.subject.pdf`](en.subject.pdf).
- The MiniLibX Linux documentation and man pages bundled in [`mlx_Linux`](mlx_Linux/); upstream student reference: [42 MiniLibX documentation](https://harm-smits.github.io/42docs/libs/minilibx).
- [Scratchapixel: How Does It Work?](https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-ray-tracing/how-does-it-work.html) — an introduction to 3D rendering and ray tracing, including image formation, perspective projection, and the relationship between light and color.
- [Scratchapixel: Definition of a Ray](https://www.scratchapixel.com/lessons/3d-basic-rendering/ray-tracing-generating-camera-rays/definition-ray.html) — the mathematical definition of a ray as an origin and direction, its parametric equation, and its use for visibility and primary camera rays.
- [Scratchapixel: Parametric and Implicit Surfaces](https://www.scratchapixel.com/lessons/3d-basic-rendering/minimal-ray-tracer-rendering-simple-shapes/parametric-and-implicit-surfaces.html) — how surfaces can be represented mathematically and how those representations support ray-intersection tests for simple geometry.
- [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html) — an accessible reference for a minimal ray tracer and its geometry/shading pipeline.
- [Phong reflection model](https://en.wikipedia.org/wiki/Phong_reflection_model) — background for ambient, diffuse, and specular components; this project currently implements ambient and diffuse components only.

## Use of AI

AI tools were used **only as support** for:

- code-completion
- drafting and organizing this README
- producing checklists based on the subject requirements
- reviewing documentation references
- testing the project with several test cases
- debugging the project with Valgrind

- developing visual `*.rt` test scenes
- refining interactive controls, the help menu, and the optional fzf/Zenity scene picker in run.sh/valgrind.sh.

All implementation choices and code behavior were validated by manual review and runtime testing.

No AI-generated code was copied blindly into the project.


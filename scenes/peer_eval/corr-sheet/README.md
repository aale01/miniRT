# miniRT mandatory correction sheet scenes

Run each scene from the repository root, for example:

```sh
./miniRT scenes/peer_eval/corr-sheet/basic_sphere.rt
```
or with the `run.sh` script:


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


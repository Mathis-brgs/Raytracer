# Domain model


## Diagram

```mermaid
classDiagram
    Camera "1" --> "*" Ray : sends, one per pixel
    Camera ..> Scene : looks at
    Camera ..> Image : renders
    Scene "1" *-- "1" Light : lit by
    Scene "1" *-- "*" Shape : owns
    Ray "*" --> "0..1" Shape : hits, nearest first
    Shape <|.. Sphere : implements
    Shape <|.. Plane : implements
    Shape <|.. Triangle : implements
    Shape ..> Hit : gives
    Shape "*" --> "1" Material : made of, shared
    Material <|.. FlatMaterial : implements
    Material <|.. LambertMaterial : implements
    Material ..> Colour : shades
    Image "1" *-- "*" Colour : one per pixel
    ImageSaver <|.. PngSaver : implements
    ImageSaver <|.. JpegSaver : implements
    ImageSaver ..> Image : saves

    class Camera {
        eye: Vector
        screenCentre: Vector
        screenWidth: double
        rayThroughPixel(column, row, width, height) Ray
        render(scene, width, height) Image
        renderTile(scene, width, height, x, y, tileWidth, tileHeight) Image
    }
    class Ray {
        origin: Vector
        direction: Vector
    }
    class Scene {
        light: Light
        background: Colour
        ambient: double
        reflections: int
        shapes: Shape[]
        nearestHit(ray) Hit
    }
    class Light {
        direction: Vector
        colour: Colour
    }
    class Shape {
        <<interface>>
        intersect(ray) Hit
    }
    class Sphere {
        centre: Vector
        radius: double
        material: Material
    }
    class Plane {
        point: Vector
        normal: Vector
        material: Material
    }
    class Triangle {
        a: Vector
        b: Vector
        c: Vector
        material: Material
    }
    class Hit {
        t: double
        point: Vector
        normal: Vector
        material: Material
    }
    class Material {
        <<interface>>
        shade(hit, light, ambient, inShadow) Colour
        reflectivity() double
    }
    class FlatMaterial {
        colour: Colour
    }
    class LambertMaterial {
        colour: Colour
        reflectivity: double
    }
    class Colour {
        r: double
        g: double
        b: double
    }
    class Image {
        width: int
        height: int
        pixel(column, row) Colour
        setPixel(column, row, colour)
    }
    class ImageSaver {
        <<interface>>
        save(image, path)
    }
    class PngSaver {
        save(image, path)
    }
    class JpegSaver {
        save(image, path)
    }
```

## Words

| Word | Meaning |
|---|---|
| Camera | The eye, where rays start, and a screen in front of it, given by its centre and its width. The screen is level: "up" on it is towards +y. |
| Pixel | One square of the image, counted by `column` (from the left) and `row` (from the top). Its ray goes from the eye through its centre. |
| Ray | A half-line: a starting point and a direction. The point at distance `t` is `origin + t × direction`. |
| Scene | Everything the camera looks at: the shapes, the sun, the sky (`background`), `ambient` and `reflections`. It owns its shapes. |
| Light | The sun: so far away that its rays are parallel. Given by its `direction`, the way the sunlight travels, as in the client's scene file. |
| Sky | The colour of a ray that hits nothing: the scene's `background`. |
| Ambient | How much of its colour a surface keeps where the sun doesn't reach it. |
| Shadow | A point is in shadow when any shape is between it and the sun. Found with a shadow ray towards the sun. |
| Reflectivity | How polished a surface is: 0, not at all, to 1, a perfect mirror. It adds `reflectivity × colour reflected` to its own colour. |
| Reflections | How many times a ray may bounce off a polished surface. |
| Tile | A rectangle of the image. A worker renders one tile at a time. |
| Scene file | A JSON file in the client's format (RFC part 01): image size, camera, sky, sun, ambient, reflections and objects. Meshes come from OBJ files. |
| Shape | Anything a ray can hit. It answers one question: where does this ray first hit me, in front of its origin? |
| Sphere | A ball, given by its centre, its radius and its material. |
| Plane | A flat surface with no edges, such as the floor. Given by one point on it, its normal and its material. |
| Triangle | Three corners and a material. Partner studios build every object from triangles (a mesh). Its normal is `(b − a) × (c − a)`: the order of the corners picks the side it faces. |
| Hit | Where a ray meets a shape: the distance `t`, the point, the normal (length 1) and the shape's material. In code: `HitInfo`. |
| Nearest hit | Of all the shapes a ray hits, the one with the smallest `t`. The scene finds it. |
| Material | What a surface is made of. It shades: it gives the colour a ray sees at a hit, under the light. One class per kind of material. |
| Flat material | One colour everywhere. It ignores the light. |
| Lambert material | A matte surface: the more it faces the sun, the brighter it is. Its own colour is `colour × (ambient + max(0, normal · direction to the sun))`, or `colour × ambient` in shadow (RFC part 02). |
| Colour | Red, green and blue, each from 0 to 1. |
| Vector | Three numbers `x`, `y`, `z`. Used for points and for directions. The cross product `a × b` gives a vector at right angles to both. |
| Trace | Gives the colour a ray sees: the nearest hit, shaded by its material, in the sun or in shadow, plus what it reflects. The sky if the ray hits nothing. The normal is turned towards the ray, so a triangle is seen from both sides. |
| Render | Make an image of the size asked for: one ray per pixel, traced, and its colour stored. |
| Image | A grid of pixels, each with a colour. Column 0, row 0 is the top left pixel. Every pixel starts black. |
| Save | Write an image to a file. An `ImageSaver` does it, one class per file format. Today: PNG and JPEG (the screening room opens JPEG only, see [ADR 0010](../adr/0010-jpeg-output-with-stb-image-write.md)). |

## Answered questions

- **Is a colour a Vector?** No, see [ADR 0006](../adr/0006-colour-is-its-own-class.md).
- **Who colours the pixel?** `trace`, in `src/render/`. `Camera::render` calls it once per pixel.
- **Who finds what a ray hits?** The scene: it asks every shape and keeps the nearest hit.
- **Where does a hit's colour come from?** From the shape's material, see [ADR 0009](../adr/0009-materials-are-a-strategy.md).
- **Does a sphere trace itself?** No. Finding the nearest object and handling lights concern the whole scene, not one sphere, see [ADR 0009](../adr/0009-materials-are-a-strategy.md).
- **How are the world and the image counted?** See [ADR 0008](../adr/0008-coordinates.md).
- **Does an image save itself?** No. The client said "we save it to a file", but `Image` would then know about PNG. A saver saves it, see [ADR 0007](../adr/0007-png-output-with-lodepng.md).

## Simplifications

- Every surface is plastic: one colour, no metal or glass. A simplification for the course, not a client need.
- Today a surface is matte (Lambert) or flat. The white highlight of plastic comes next, as a new `Material`.
- One light, the sun, always white: the client's scene file gives it no colour.

## Not done yet

- The white highlight of plastic.
- Speed: every ray tests every shape.

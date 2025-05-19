# Raytracer
![](./documentation/img/f_yeah.png "yeah")

## Versions
- SFML: 2.6
- libconfig: 11.0

## ⚙️ Configuration

# Features

## Must:

### Primitives:
- [x] Sphere
- [x] Plane
![](./documentation/img/basic_sphere.png "Simple sphere")

### Transformations:
- [x] Translation

> See "./scenes/templates/basic.cfg.template"

### Light:
- [x] Point light
- [x] Directional light
- [x] Ambient light
![](./documentation/img/high_ambient.png "High ambient")
![](./documentation/img/directional_light.png "Directional light")
![](./documentation/img/low_ambient.png "Low ambient")


### Material:
- [x] Flat color
![](./documentation/img/basic_flat.png "Basic flat")

### Scene configuration:
- [x] Add primitives to scene
- [x] Set up lighting
- [x] Set up camera

> See "./scenes/templates/basic.cfg.template"

### Interface:
- [x] No GUI, output to a PPM file

## Should:

### Primitives:
- [x] Cylinder
- [x] Cone
![](./documentation/img/cylinder.png "Cylinder")
![](./documentation/img/cone.png "Cone")

### Transformations:
- [x] Rotation
![](./documentation/img/rotation.png "Rotation")

### Light:
- [x] Drop shadows
![](./documentation/img/demo_subject.png "Subject demo")

## Could:

### Primitives:
- [x] Limited cylinder
- [x] Limited cone
- [x] Torus
- [ ] Tanglecube
- [x] Triangle
- [x] .obj
- [ ] Fractals
- [ ] Mobius strip
![](./documentation/img/cylinder_limited.png "Limited Cylinder")
![](./documentation/img/cone_limited.png "Limited Cone")
![](./documentation/img/torus.png "Limited Cone")

### Transformations:
- [x] Scale
- [ ] Shear
- [ ] Transformation Matrix
- [ ] Scene graph

> See "./scenes/templates/basic.cfg.template"

### Light:
- [x] Multiple directional lights
- [x] Multiple points lights
- [x] Colored light
- [x] Phong
- [x] Ambient Occlusion
![](./documentation/img/multiple_directional_lights.png "Multiple directional lights")
![](./documentation/img/multiple_point_lights.png "Multiple point lights")
![](./documentation/img/basic_colored_light.png "Colored light")
![](./documentation/img/ambient_occlusion.png "Ambient Occlusion")

### Material:
- [x] Transparency
- [x] Refraction
- [x] Reflection
- [x] Texturing from file
- [x] Texturing from procedural generation of chessboard
- [ ] Texturing from procedural generation of Perlin noise
- [ ] Normal mapping
![](./documentation/img/basic_transparent.png "Transparent")
![](./documentation/img/basic_refraction.png "Refraction")
![](./documentation/img/basic_reflection.png "Reflection")
![](./documentation/img/png.png "Texture from file")
![](./documentation/img/chessboard1.png "Chessboard")
![](./documentation/img/chessboard2.png "Chessboard")

### Scene configuration:
- [x] Import a scene in a scene
- [x] Set up antialiasing through supersampling
- [ ] Set up antialiasing through adaptative supersampling

> See "./scenes/templates/basic.cfg.template"

![](./documentation/img/antialiasing.png "Antialiasing supersampling")

### Optimizations:
- [ ] Space partionning (BVH)
- [x] Multithreading
- [ ] Clustering

### Interface
- [x] Display the image during and after the generation
- [x] Exit during or after generation
- [x] Scene preview using a basic and fast renderer
- [x] Automatic reload of a the scene at file change

```sh
./raytracer -g true
```

## Bonus:

### Transformations:
- [x] Camera rotation
![](./documentation/img/camera_rotation.png "Camera rotation")

### Lights:
- [x] Color Bleed
![](./documentation/img/color_bleed.png "Color Bleed")

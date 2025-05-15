# Raytracer

## Versions
- SFML: 2.6
- libconfig: 11.0

## ⚙️ Configuration


## Features

## Must:

### Primitives:
- [x] Sphere
- [x] Plane
![](./documentation/img/basic_sphere.png "Simple sphere")

### Transformations:
- [ ] Translation

### Light:
- [x] Directional light
- [x] Ambient light

![](./documentation/img/demo_subject.png "Subject demo")
In the config file, edit the ambient coefficient.
```cfg
# Scene settings
scene:
{
    ambient = 0.4,
    depth = 2.0,
    color:
    {
        r = 0.0,
        g = 0.0,
        b = 0.0
    }
}
```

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

### Transformations:
- [ ] Rotation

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

### Transformations:
- [ ] Scale
- [ ] Shear
- [ ] Transformation Matrix
- [ ] Scene graph

### Light:
- [x] Multiple directional lights
- [x] Multiple points lights
- [x] Colored light
- [x] Phong
- [ ] Ambient Occlusion
![](./documentation/img/multiple_directional_lights.png "Multiple directional lights")
![](./documentation/img/multiple_point_lights.png "Multiple point lights")
![](./documentation/img/basic_colored_light.png "Colored light")

### Material:
- [x] Transparency
- [x] Refraction
- [x] Reflection
- [ ] Texturing from file
- [ ] Texturing from procedural generation of chessboard
- [ ] Texturing from procedural generation of Perlin noise
- [ ] Normal mapping
![](./documentation/img/basic_transparent.png "Transparent")
![](./documentation/img/basic_refraction.png "Refraction")
![](./documentation/img/basic_reflection.png "Reflection")

### Scene configuration:
- [x] Import a scene in a scene
- [ ] Set up antialiasing through supersampling
- [ ] Set up antialiasing through adaptative supersampling

### Optimizations:
- [ ] Space partionning (BVH)
- [x] Multithreading
- [ ] Clustering

### Interface
- [x] Display the image during and after the generation
- [x] Exit during or after generation
- [x] Scene preview using a basic and fast renderer
- [x] Automatic reload of a the scene at file change

## Bonus:

### Transformations:
- [x] Camera rotation
![](./documentation/img/camera_rotation.png "Camera rotation")

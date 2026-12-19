### Input format

The input file should be formatted as
```
width height

[geometry] [arguments...]
...
[geometry] [arguments...]
```
where each `[geometry]` can be one of `line` or `arc` or `lightsource`

For every line segment, you should name the two substances on either side of the segment and its endpoints.
```
line substance1 substance2 x1 y1 x2 y2
```
Circular arcs need the same parameters as line segments, but with an extra curvature parameter `c`.
```
arc substance1 substance2 x1 y1 x2 y2 c
```
The curvature parameter is the distance between the center of the arc and the midpoint of the two endpoints, measured towards the right when looking from the first endpoint toward the second. A negative value of `c` makes it curve in the opposite direction.

Every lightsource is a line segment that radiates perpendicular to its direction, towards the right when looking from the first endpoint toward the second. For each lightsource, you should specify the substance the lightsource is placed in, its endpoints, its color (wavelength in nanometets in range [380, 780] or `white` for a lightsource that emits all colors), the number of rays emitted from the source and the source's brightness (generally 1 or below, but can be higher).
```
lightsource substance x1 y1 x2 y2 color number_of_rays brightness
```

### Geometry format

The input file should be formatted as
```
x_min y_min x_max y_max

[geometry] [arguments...]
...
[geometry] [arguments...]
```
where `[geometry]` can be either `line` or `arc`.

Line segments are defined with endpoint coordinates as
```
line x1 y1 x2 y2
```
Circular arcs are defined with endpoint coordinates and a curvature parameter
```
arc x1 y1 x2 y2 curvature
```

Wireframe model of the map transferred intro 3D object.

![fdf](https://github.com/daryark/FdF/blob/master/extras/fdf.gif)

Works for both OS : Linux and MacOS

Install:
 - git clone <link_to_repo>
 - make install (install aditional libs)
 - make
   
Run: 
 - make run (runs test map extras/42.fdf)
 - make jul (runs big size map: maps/julia.fdf)
 - ./fdf maps/map_name.fdf

 Controls:
- Zoom                      +/-
- Z-scale                   Ctrl +/-
- Move                      arrows (multi move supported)
- Rotate                    X/Y/Z and +/- (multi rotation supported)
- Autorotation              R, R and (X/Z) - (optional can subrotate ohter axis), Y - default rotation axis

- Vectors                   on/off the vector helpers
- Reset                     Delete button, resets everything (except Autorotation) to default, and returns to Isometric view.
- Isometric / Orthographic[^1]  I, O keys, Projection types change

- Esc / CloseWin button     Exit the program

[^1]: Orthographic rotation is 2D view and supports only X/Z rotations. Autorotation is not supported in orthographic view.







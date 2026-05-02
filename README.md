# ImGizmo2D

Draggable 2D gizmos for Dear ImGui. Single header, no dependencies beyond ImGui.

I made this because ImGuizmo only does 3D, and every time I needed to drag a hitbox or position something in a 2D editor I had to write the same handle interaction code from scratch. So I just made it a library.

![showcase](repo/showcase.png)

## What it do

Drop-in 2D gizmos that render on any ImGui drawlist. You give it pointers to your data, it draws handles, user drags them, your data updates. That's it.

- **Translate** - move with free or axis-locked handles
- **Rect** - resizable box with corner handles
- **Circle** - center + radius edge handle
- **Rotate** - angle ring with drag handle
- **Scale** - per-axis scale with square handles
- **Point** - single draggable point
- **Line** - two endpoints
- **Polygon** - N draggable vertices

All gizmos support snap-to-grid, custom colors, and zoom/pan.

## Usage

```cpp
#include "ImGizmo2D.h"

// set up once per frame
ImGizmo2D::SetDrawList(ImGui::GetWindowDrawList());
ImGizmo2D::SetViewRect(canvasPos, canvasSize);
ImGizmo2D::SetViewTransform(camX, camY, zoom);
ImGizmo2D::BeginFrame();

// use what you need
ImGizmo2D::Translate("player", &pos.x, &pos.y);
ImGizmo2D::Rect("hitbox", &x, &y, &w, &h);
ImGizmo2D::Circle("range", &cx, &cy, &radius);
ImGizmo2D::Rotate("turret", &cx, &cy, &angle);
ImGizmo2D::Scale("sprite", &x, &y, &sx, &sy);
```

Every function returns `bool` - true if the value changed that frame.

## Customization

```cpp
ImGizmo2D::SetColors(idle, hover, active);  // IM_COL32 values
ImGizmo2D::SetLineColor(col);
ImGizmo2D::SetFillColor(col);
ImGizmo2D::SetAxisColors(xCol, yCol);
ImGizmo2D::SetHandleRadius(8.0f);
ImGizmo2D::SetLineThickness(3.0f);
ImGizmo2D::SetSnapGrid(16.0f);             // 0 = no snap
```

## Query state

```cpp
if (ImGizmo2D::IsActive())
    printf("dragging: %s\n", ImGizmo2D::GetActiveId());

if (ImGizmo2D::IsHovered())
    // don't pan camera while hovering a handle
```

## Building the demo

```bash
./run.sh
```

Needs GLFW, OpenGL, and Dear ImGui (included in extern/).

## License

MIT

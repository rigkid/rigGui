# rigGui

Toolkit-free RigKit GUI shell pack (**zero** Dear ImGui, OpenGL, or GLFW).

## Why it exists

`RigKit` core (`src/core/IMui.h`) stays small enough for headless, Show, and ESP32 hosts. Desktop and studio shell state — menus, tool actions, shortcuts, recent files, active document context, workspaces, file dialogs, canonical panel IDs, and opt-in layer stack descriptors — lives here once so every UI fulfillment can share it:

- **`rigImGui`** (Dear ImGui desktop/Pi fulfillment)
- **`rigImTui`** (GPU character-grid fulfillment)
- **`rigWebUi`** (8 KB browser UI via `GuiJson` snapshots alongside `rig.ui.*`)

## Contents

| Header | Role |
|---|---|
| `rigGui.h` | `IPack` + `rigkit::guiShell(RigKitEngine&)` |
| `GuiShell.h` | Single concrete shell holding commands, active context, and surface/dialog hooks |
| `CommandRegistry.h` | File/App/Edit/Image/Item/View/Export/Tool actions (with optional `contextDomain`), shortcuts, recent files, `UndoStack*`, `editMode` |
| `ActiveContext.h` | Active document `{ domain, docId }` (`"vector"`, `"pixel"`, `"plotter"`, `"layout"`, ...) |
| `PanelIds.h` | Canonical studio window/slot IDs (`panel::kLayers`, `kProperties`, `kColor`, `kBrushes`, `kToolbar`, ...) |
| `SurfaceRegistry.h` | Workspace load/save dispatch, async file/folder dialogs, pinned folders, notifications |
| `LayerModel.h` | Opt-in toolkit-free POD + callbacks for unified Layers panels |
| `GuiJson.h` | Optional JSON snapshots of commands, active context, and layer stacks for `rigWebUi` |

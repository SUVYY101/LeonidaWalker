# World workspace

Development by suvyy.

## Panels

The World tab places the project hierarchy on the left, the viewport in the center and the contextual inspector on the right. Select a world object in the viewport or a resource in the hierarchy to inspect it. The inspector's Tools tab retains the existing editor panels.

Drag the dividers to resize the panels. Right-click a panel heading to dock it left or right or float it. The Workspace menu also provides docking, layout save and restore, and the default layout. Press F11 in the World tab to toggle viewport focus. Narrow windows use a tabbed sidebar when space allows.

## Navigation

Open **Navigation / Help** in the World toolbar to choose a preset, change bindings, adjust speed and sensitivity, or search shortcuts. Click a binding and press a key or mouse button to replace it. Escape cancels capture. Preferences are stored under the user's Local AppData folder.

The CodeWalker-style preset uses WASD to move, Shift to accelerate, left-drag to look and right-click to select. Select an object and press E to edit. W, E and R choose move, rotate and scale. Escape leaves edit mode. F frames the selection, O toggles orbit, P toggles level inspection and the wheel adjusts movement speed or orbit distance.

Selecting an object immediately displays the active transform gizmo in either preset. Drag an axis to transform the selection. E enables the transform keyboard shortcuts.

The LeonidaWalker preset retains right-drag look, WASD or arrow movement, E or Space to rise and Q to descend. Middle-drag pans in either preset. Ctrl slows movement.

Xbox input uses the left stick for movement, right stick for look, triggers for vertical movement, RB for speed, Y for focus and Start for level inspection. Adjust the stick deadzone in Navigation / Help. Level inspection does not perform collision-aware walking. No gameplay is implemented.

The toolbar also exposes transform tools, local coordinates, grid snapping and ground placement. Editing text and properties suppresses viewport navigation shortcuts. Layout and navigation preferences are editor settings and do not modify game archives.

In the CodeWalker-style preset, right-drag adjusts the sun direction. In the LeonidaWalker preset, hold Alt while right-dragging to preserve right-drag camera look. Z and X move the camera closer and farther away. The Day / night slider and Weather menu control the timecycle. Reset lighting restores its original direction. Lighting previews update asynchronously.

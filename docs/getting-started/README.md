# Getting started, one widget at a time

The [library pages](../README.md) explain what evan, guillaume and maïs do and
where the application uses them. They stop at the level of a family of
widgets: the gallery shows a `Button` next to the other buttons, and
`docs/guillaume.md` names the builders without showing a call.

This section goes one level down. There is one page per guillaume widget, and
each page quotes the scene that creates that widget. The scene is an
application scene, so the code in a page is code you can run and watch:

- **By tap**: Home -> Widget gallery -> family page -> widget page.
- **By name**: `GETTING_STARTED_WIDGET=<slug>` opens the page at start-up.

The pages and the scenes share one structure. A widget page documents the
scene of the same slug, the family page shows a button that opens it, and the
slug is the file name of the documentation page.

## Prerequisites

Build the application and run it once:

```sh
cmake --preset default
cmake --build --preset default --parallel 8
./build/bin/getting_started
```

To check a page without a person closing the window, run it for a fixed
number of frames:

```sh
GETTING_STARTED_MAX_FRAMES=120 ./build/bin/getting_started
```

Every interaction in the gallery prints a `[gallery]` line on standard
output, so a click that has no visible effect can still be checked. On a
Meta headset the scenes are the same (`platforms/android/app/cpp/main.cpp`),
but the environment variables below are a desktop convenience.

`GETTING_STARTED_PAGE=1..11` still opens a family page directly. The widget
selector adds to it; it does not replace it.

## The 32 widget pages

The slugs follow the gallery order: family page by family page, in the order
the widgets appear on that page.

| Widget | Slug and page | Scene | Family page | Start command |
| --- | --- | --- | --- | --- |
| `Button` | `button` — [`button.md`](button.md) | `ButtonExamplePage` | `ButtonsPage` (1) | `GETTING_STARTED_WIDGET=button` |
| `IconButton` | `icon-button` — [`icon-button.md`](icon-button.md) | `IconButtonExamplePage` | `ButtonsPage` (1) | `GETTING_STARTED_WIDGET=icon-button` |
| `FloatingActionButton` | `floating-action-button` — [`floating-action-button.md`](floating-action-button.md) | `FloatingActionButtonExamplePage` | `ButtonsPage` (1) | `GETTING_STARTED_WIDGET=floating-action-button` |
| `ExtendedFloatingActionButton` | `extended-floating-action-button` — [`extended-floating-action-button.md`](extended-floating-action-button.md) | `ExtendedFloatingActionButtonExamplePage` | `ButtonsPage` (1) | `GETTING_STARTED_WIDGET=extended-floating-action-button` |
| `FloatingActionButtonMenu` | `floating-action-button-menu` — [`floating-action-button-menu.md`](floating-action-button-menu.md) | `FloatingActionButtonMenuExamplePage` | `ButtonsPage` (1) | `GETTING_STARTED_WIDGET=floating-action-button-menu` |
| `SegmentedButton` | `segmented-button` — [`segmented-button.md`](segmented-button.md) | `SegmentedButtonExamplePage` | `ButtonsPage` (1) | `GETTING_STARTED_WIDGET=segmented-button` |
| `Checkbox` | `checkbox` — [`checkbox.md`](checkbox.md) | `CheckboxExamplePage` | `SelectionPage` (2) | `GETTING_STARTED_WIDGET=checkbox` |
| `RadioButton` | `radio-button` — [`radio-button.md`](radio-button.md) | `RadioButtonExamplePage` | `SelectionPage` (2) | `GETTING_STARTED_WIDGET=radio-button` |
| `RadioGroup` | `radio-group` — [`radio-group.md`](radio-group.md) | `RadioGroupExamplePage` | `SelectionPage` (2) | `GETTING_STARTED_WIDGET=radio-group` |
| `Switch` | `switch` — [`switch.md`](switch.md) | `SwitchExamplePage` | `SelectionPage` (2) | `GETTING_STARTED_WIDGET=switch` |
| `Chip` | `chip` — [`chip.md`](chip.md) | `ChipExamplePage` | `SelectionPage` (2) | `GETTING_STARTED_WIDGET=chip` |
| `Text` | `text` — [`text.md`](text.md) | `TextExamplePage` | `TextPage` (3) | `GETTING_STARTED_WIDGET=text` |
| `Icon` | `icon` — [`icon.md`](icon.md) | `IconExamplePage` | `TextPage` (3) | `GETTING_STARTED_WIDGET=icon` |
| `Image` | `image` — [`image.md`](image.md) | `ImageExamplePage` | `TextPage` (3) | `GETTING_STARTED_WIDGET=image` |
| `TextField` | `text-field` — [`text-field.md`](text-field.md) | `TextFieldExamplePage` | `TextPage` (3) | `GETTING_STARTED_WIDGET=text-field` |
| `Search` | `search` — [`search.md`](search.md) | `SearchExamplePage` | `TextPage` (3) | `GETTING_STARTED_WIDGET=search` |
| `Surface` | `surface` — [`surface.md`](surface.md) | `SurfaceExamplePage` | `ContainersPage` (4) | `GETTING_STARTED_WIDGET=surface` |
| `Card` | `card` — [`card.md`](card.md) | `CardExamplePage` | `ContainersPage` (4) | `GETTING_STARTED_WIDGET=card` |
| `View` | `view` — [`view.md`](view.md) | `ViewExamplePage` | `ContainersPage` (4) | `GETTING_STARTED_WIDGET=view` |
| `Divider` | `divider` — [`divider.md`](divider.md) | `DividerExamplePage` | `ListsPage` (5) | `GETTING_STARTED_WIDGET=divider` |
| `Badge` | `badge` — [`badge.md`](badge.md) | `BadgeExamplePage` | `ListsPage` (5) | `GETTING_STARTED_WIDGET=badge` |
| `List` | `list` — `list.md` | `ListExamplePage` | `ListsPage` (5) | `GETTING_STARTED_WIDGET=list` |
| `ProgressIndicator` | `progress-indicator` — [`progress-indicator.md`](progress-indicator.md) | `ProgressIndicatorExamplePage` | `FeedbackPage` (6) | `GETTING_STARTED_WIDGET=progress-indicator` |
| `LoadingIndicator` | `loading-indicator` — `loading-indicator.md` | `LoadingIndicatorExamplePage` | `FeedbackPage` (6) | `GETTING_STARTED_WIDGET=loading-indicator` |
| `Snackbar` | `snackbar` — `snackbar.md` | `SnackbarExamplePage` | `FeedbackPage` (6) | `GETTING_STARTED_WIDGET=snackbar` |
| `Dialog` | `dialog` — `dialog.md` | `DialogExamplePage` | `FeedbackPage` (6) | `GETTING_STARTED_WIDGET=dialog` |
| `Menu` | `menu` — `menu.md` | `MenuExamplePage` | `FeedbackPage` (6) | `GETTING_STARTED_WIDGET=menu` |
| `Tooltip` | `tooltip` — `tooltip.md` | `TooltipExamplePage` | `FeedbackPage` (6) | `GETTING_STARTED_WIDGET=tooltip` |
| `AppBar` | `app-bar` — `app-bar.md` | `AppBarExamplePage` | `NavigationPage` (7) | `GETTING_STARTED_WIDGET=app-bar` |
| `NavigationBar` | `navigation-bar` — `navigation-bar.md` | `NavigationBarExamplePage` | `NavigationPage` (7) | `GETTING_STARTED_WIDGET=navigation-bar` |
| `NavigationDrawer` | `navigation-drawer` — `navigation-drawer.md` | `NavigationDrawerExamplePage` | `DrawerPage` (8) | `GETTING_STARTED_WIDGET=navigation-drawer` |
| `Mesh` | `mesh` — `mesh.md` | `MeshExamplePage` | `MeshPage` (9) | `GETTING_STARTED_WIDGET=mesh` |

Each scene lives in `src/scenes/widgets/<Widget>ExamplePage.cpp` and is
declared in `src/scenes/widgets/WidgetExamples.hpp`. The selector is
`openWidgetExample()` in `src/scenes/widgets/WidgetExamples.cpp`.

## Page template

Each widget page is `docs/getting-started/<slug>.md` and uses this template.
Replace the angle-bracketed parts; keep the section order.

````markdown
# <Widget>

<One sentence: what the widget is for and when to use it.>

## Minimal example

```cpp
// src/scenes/widgets/<Widget>ExamplePage.cpp (excerpt)
#include <guillaume/entities/<header>.hpp>

// ...
```

## In-app example

- Scene: `<Widget>ExamplePage` in
  `src/scenes/widgets/<Widget>ExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **<Family>** -> **<Widget>**.
- By name: `GETTING_STARTED_WIDGET=<slug> ./build/bin/getting_started`.
- Interactions: <what each click, edit or selection prints as a
  `[gallery]` line, and what changes on screen.>

## See also

- [guillaume `<header>.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/<header>.hpp)
- Family page: [`<Family>Page`](../../src/scenes/gallery/<Family>Page.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
````

## Conventions

- **The scene is the source of truth.** A snippet is copied from
  `src/scenes/widgets/<Widget>ExamplePage.cpp`, not written for the page.
  When the scene changes, the page changes with it.
- **Link the API, do not restate it.** An API name links to its header at the
  pinned revision,
  `https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/`.
  The page shows one call in context; guillaume's own documentation stays the
  reference.
- **One page per widget.** The file name is the slug; add its row to the table
  above when the page is created.
- **Show the observable result.** Every interaction in the scene prints a
  `[gallery]` line. The page says what is printed and what changes on screen.
- **Keep the family pages.** A family page still shows its widgets next to
  each other. Its new button opens the single-widget page; the family page is
  not replaced by a list of links.

## Headers without a page

`headers/guillaume/entities/` has 44 headers at the pinned revision. The 32
above have a builder and a page. The other 12 are not widgets of their own:

| Header | Kind | Documented in |
| --- | --- | --- |
| `builder_base.hpp` | Base class of every widget builder | `view.md` (a custom builder is out of scope for a getting-started page); [source](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/builder_base.hpp) |
| `button_base.hpp` | Shared state of the button family | `button.md`, `icon-button.md` and `floating-action-button.md` |
| `button_style.hpp` | Style tables of the buttons | `button.md` |
| `fab_style.hpp` | Style of the floating action buttons | `floating-action-button.md` |
| `style_helpers.hpp` | Colour helpers used by the style tables | `button.md` and `floating-action-button.md` |
| `content_helpers.hpp` | Creates an icon or a text inside another widget | `button.md` and `card.md` |
| `interaction_helpers.hpp` | Press and hover helpers | `button.md` and `floating-action-button-menu.md` |
| `overlay_helpers.hpp` | Shows and hides an overlay widget | `snackbar.md`, `dialog.md` and `menu.md` |
| `placement_helpers.hpp` | Places entities in front of the view | `view.md` |
| `backdrop.hpp` | Sub-entity created by `Dialog` and by a modal `NavigationDrawer` | `dialog.md` and `navigation-drawer.md` |
| `navigation_bar_destination.hpp` | Sub-entity created by `NavigationBar` | `navigation-bar.md` |
| `navigation_drawer_destination.hpp` | Sub-entity created by `NavigationDrawer` | `navigation-drawer.md` |

The three sub-entities are created by their parent widget; the nine helper
headers are the builders' shared code. None of them needs a scene, because a
reader never constructs one directly.

## Related

- [The libraries behind the application](../README.md)
- [guillaume](../guillaume.md)
- [Top-level README, widget gallery](../../README.md#guillaume-the-widget-gallery)

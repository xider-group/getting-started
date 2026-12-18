# AppBar

An `AppBar` is the top bar of a screen: a title, an optional leading
navigation icon and optional trailing action icons. Use it to name the screen
and to give the user its main actions. Use a `NavigationBar` for bottom
destinations between screens, and a `NavigationDrawer` for a side menu.

## Minimal example

```cpp
// src/scenes/widgets/AppBarExamplePage.cpp (excerpt)
#include <guillaume/entities/app_bar.hpp>

// ...
using AppBar = entities::AppBar;
AppBar::Builder builder(registry, *row);
auto appBar = builder.withTitle("Gallery")
				.withNavigationIcon("menu")
				.withOnNavigation(logger("App bar navigation"), "Menu")
				.addAction("search", logger("App bar: search"), "Search")
				.addAction("more_vert", logger("App bar: more"), "More")
				.withFixedWidth(480.0f)
				.makeAppBar(row, AppBar::Variant::Small);
```

[`makeAppBar()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L247)
takes the entity that owns the bar, usually the row or the page, then the
variant. It registers the bar and resets the builder, like the other
`make...()` shortcuts. The builder itself takes the component registry and the
entity registry of the parent.

The returned `AppBar` owns its children: the navigation button, the title text
and one icon button per action. The navigation button and the actions are
chosen when the bar is created; the widget has no setter to add or remove
them later. The title, variant and elevation can still be changed after
creation.

## Variants

[`AppBar::Variant`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/app_bar.hpp#L64)
fixes the height of the bar and the typescale role of its title:

| Variant | Height | Title role | Notes |
| --- | --- | --- | --- |
| `Small` (default) | 64 dp | `TitleLarge` | Children start at the leading edge. |
| `CenterAligned` | 64 dp | `TitleLarge` | Centers a lone title; spreads the children across the bar when there is a navigation icon or an action. |
| `Medium` | 112 dp | `HeadlineSmall` | |
| `Large` | 152 dp | `HeadlineMedium` | |
| `Bottom` | 80 dp | `TitleLarge` | Always drawn with the elevated surface color. |

`systems::AppBar` lays out the children in the order navigation button, title,
actions, with `AppBar::HorizontalPadding` (4 dp) of padding on each side and
the same gap between children. It rewrites the layout, fill color and
elevation of the bar, and the title's content and typescale role, every frame:
change the bar through its setters rather than by writing those components.

## Builder calls

Each `with...()` and `addAction()` method returns the builder, so the calls
chain before `makeAppBar()` or `registerEntity(parent)`.

| Call | Effect | Default |
| --- | --- | --- |
| [`withTitle(title)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L169) | Text shown between the navigation button and the actions. An empty string builds no title child. | empty |
| [`withNavigationIcon(glyph)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L181) | Leading icon button, such as `"menu"` or `"arrow_back"`. An empty name builds no navigation button. The glyph name is also the accessible name until `withOnNavigation()` gives another one. | empty |
| [`withOnNavigation(onPress, label)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L216) | Press handler and accessible name of the navigation button. The button exists only when `withNavigationIcon()` gave it an icon. | `"Navigate up"` |
| [`addAction(glyph)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L190) | Trailing action icon button without a press handler. The glyph name is its accessible name. | — |
| [`addAction(glyph, onPress, label)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L201) | Trailing action icon button with a press handler and an accessible name. An empty label uses the glyph name. | label: the glyph |
| [`withElevated(true)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L226) | Level-2 elevation and the tinted surface color. `false` gives a flat bar. | `false` |
| [`withVariant(variant)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L161) | Variant used by `registerEntity()`. `makeAppBar(parent, variant)` sets the variant itself and overrides this call. | `Small` |
| [`withPose(pose)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L153) | Where the bar is placed before the parent layout moves it. | default pose |
| [`withFixedWidth(width)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp#L233) | Fixed width in dp. | 360 dp |

The glyph names of the navigation icon and the actions are Material Symbols
names, the same ones `Icon` uses (`"menu"`, `"search"`, `"more_vert"`, ...).

### The navigation icon is not a scene transition

`withNavigationIcon()` only draws the leading icon; `withOnNavigation()` sets
what pressing it does. An `AppBar` does not enter a scene by itself. A real
screen usually passes a handler that calls `goToScene()`, for example:

```cpp
.withNavigationIcon("arrow_back")
.withOnNavigation([this]() {
	goToScene<SomeScene>();
}, "Back")
```

The example page logs instead, so a press is visible in the terminal without
leaving the page.

### Fixed width

`AppBar::Builder` fixes the width at 360 dp by default. `withFixedWidth(width)`
replaces that width; the example uses 480 dp because the bar sits as one child
of a gallery row and needs room for its title and two actions, not the
narrower default. A fixed width is right when the bar is placed in a row or
another container that does not give it a width of its own: pick the width the
bar should occupy. A full-screen top bar should match the width of the page
(or the screen) instead of keeping the default 360 dp.

### Changing the bar after creation

The setters return the bar, so they chain, and each one restyles at once:

| Call | Effect |
| --- | --- |
| `setTitle(title)` | Replaces the title text; creates the title child on the first non-empty title. |
| `setVariant(variant)` | Changes the height, the title typescale role and, for `CenterAligned`, the alignment. |
| `setElevated(elevated)` | Raises or flattens the bar. |
| `getVariant()`, `isElevated()` | Report the current variant and elevation flag. |
| `getNavigationButton()` | The navigation `IconButton`, or `nullptr` when there is no navigation icon. |
| `getActionButton(index)` | The action `IconButton` at `index` (0 is the first added), or `nullptr` when out of range. |
| `getTitle()` | The title `Text` child, or `nullptr` when no title was built. |

`setTitle()` and `setElevated()` both call the system's `apply()` before
returning. The navigation action and the actions are chosen at creation, as
noted above; there is no setter for them on the widget.

## In-app example

`AppBarExamplePage` in
[`src/scenes/widgets/AppBarExamplePage.cpp`](../../src/scenes/widgets/AppBarExamplePage.cpp)
is the code this page documents. It builds one row per variant, each with the
same title, navigation icon and two actions, plus `withElevated(true)` on the
`Medium` row. Its whole `onEnter()`:

```cpp
// src/scenes/widgets/AppBarExamplePage.cpp
void AppBarExamplePage::onEnter(void)
{
	using AppBar   = entities::AppBar;
	auto &registry = getComponentRegistry();

	beginPage("AppBar");

	// Small: 64 dp high, the default variant.
	{
		auto row = beginRow();
		AppBar::Builder builder(registry, *row);
		auto appBar =
			builder.withTitle("Gallery")
				.withNavigationIcon("menu")
				.withOnNavigation(logger("App bar navigation"), "Menu")
				.addAction("search", logger("App bar: search"), "Search")
				.addAction("more_vert", logger("App bar: more"), "More")
				.withFixedWidth(480.0f)
				.makeAppBar(row, AppBar::Variant::Small);
		endRow(row, "Small", { appBar });
	}

	// CenterAligned: 64 dp high; it centers a lone title and spreads the
	// children when there are icons.
	{
		auto row = beginRow();
		AppBar::Builder builder(registry, *row);
		auto appBar =
			builder.withTitle("Gallery")
				.withNavigationIcon("menu")
				.withOnNavigation(logger("App bar navigation"), "Menu")
				.addAction("search", logger("App bar: search"), "Search")
				.addAction("more_vert", logger("App bar: more"), "More")
				.withFixedWidth(480.0f)
				.makeAppBar(row, AppBar::Variant::CenterAligned);
		endRow(row, "CenterAligned", { appBar });
	}

	// Medium: 112 dp high. withElevated() adds the level-2 shadow and the
	// tinted surface color.
	{
		auto row = beginRow();
		AppBar::Builder builder(registry, *row);
		auto appBar =
			builder.withTitle("Gallery")
				.withNavigationIcon("menu")
				.withOnNavigation(logger("App bar navigation"), "Menu")
				.addAction("search", logger("App bar: search"), "Search")
				.addAction("more_vert", logger("App bar: more"), "More")
				.withElevated(true)
				.withFixedWidth(480.0f)
				.makeAppBar(row, AppBar::Variant::Medium);
		endRow(row, "Medium", { appBar });
	}

	// Large: 152 dp high.
	{
		auto row = beginRow();
		AppBar::Builder builder(registry, *row);
		auto appBar =
			builder.withTitle("Gallery")
				.withNavigationIcon("menu")
				.withOnNavigation(logger("App bar navigation"), "Menu")
				.addAction("search", logger("App bar: search"), "Search")
				.addAction("more_vert", logger("App bar: more"), "More")
				.withFixedWidth(480.0f)
				.makeAppBar(row, AppBar::Variant::Large);
		endRow(row, "Large", { appBar });
	}

	// Bottom: 80 dp high, always drawn with the elevated surface color.
	{
		auto row = beginRow();
		AppBar::Builder builder(registry, *row);
		auto appBar =
			builder.withTitle("Gallery")
				.withNavigationIcon("menu")
				.withOnNavigation(logger("App bar navigation"), "Menu")
				.addAction("search", logger("App bar: search"), "Search")
				.addAction("more_vert", logger("App bar: more"), "More")
				.withFixedWidth(480.0f)
				.makeAppBar(row, AppBar::Variant::Bottom);
		endRow(row, "Bottom", { appBar });
	}

	endPageWithBack("Navigation", [this]() {
		goToScene<gallery::NavigationPage>();
	});
}
```

- **By tap**: **Home** -> **Widget gallery** -> **Navigation** -> **AppBar
  page**. The family page shows the small app bar plus the **AppBar page**
  button in its AppBar row.
- **By name**:
  `GETTING_STARTED_WIDGET=app-bar ./build/bin/getting_started`. To check the
  page without closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=app-bar ./build/bin/getting_started`.
- **Interactions**: every bar has the same three icon buttons. A click on any
  of them prints a `[gallery]` line:

| Click | What it prints | What changes on screen |
| --- | --- | --- |
| Navigation icon (`menu`, accessible name "Menu") | `[gallery] App bar navigation` | Nothing; the handler logs only. |
| Search action (`search`, accessible name "Search") | `[gallery] App bar: search` | Nothing; the handler logs only. |
| More action (`more_vert`, accessible name "More") | `[gallery] App bar: more` | Nothing; the handler logs only. |

The clicks are the same in each of the five rows. The **Navigation** back
button returns to `NavigationPage` and **Home** to `HomeScene`; neither prints
a `[gallery]` line.

## See also

- [guillaume `app_bar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/app_bar.hpp)
- [guillaume `components/app_bar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/app_bar.hpp)
- [guillaume `systems/app_bar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/app_bar.hpp)
- Family page:
  [`NavigationPage.cpp`](../../src/scenes/gallery/NavigationPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

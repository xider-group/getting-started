# Surface

A `Surface` is a panel that groups widgets on a visible background. Its fill
gets lighter or darker with an elevation level, and it can cast the shadow of
that level. Use it for a raised panel such as a card-like group, a dialog body
or a sheet; use a plain `View` when the box only arranges its children.

## What a Surface is

[`Surface`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/surface.hpp)
is a container: it holds children, arranges them in a row or a column, and
draws a background behind them. Two things separate it from a `View`:

- The fill is the `Surface` color of the active theme, tinted for an elevation
  level.
- In `Mode::Elevated`, the panel also casts a shadow whose size and darkness
  follow the same level.

Its state lives in `components::SurfaceTone` (the level and whether a shadow is
cast). Every frame, in the Measure phase,
[`systems::SurfaceTone`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/surface_tone.hpp)
writes the fill color and the shadow level from that component. Layout is the
same as for every other container: `systems::Layout` arranges the children
listed by `setChildren()` and writes the size of the panel.

## Elevation levels

`theme::ElevationLevel` has six levels, from flat to highest:

| Level | Look |
| --- | --- |
| `Level0` | No tint and no shadow: the plain surface color. |
| `Level1` | The lowest raised level. |
| `Level2` | Slightly lighter fill and a larger shadow. |
| `Level3` | The usual raised panel. |
| `Level4` | A high panel, above most content. |
| `Level5` | The highest level. |

The exact tint and shadow come from the active theme, so the levels keep their
order but not a fixed color. Change the theme to restyle every surface at
once; the [theme page](../../src/scenes/gallery/ThemePage.cpp) does that with
a few surfaces.

`Surface::Mode` chooses whether the shadow is drawn:

| Mode | Fill | Shadow |
| --- | --- | --- |
| `Mode::Flat` | Tinted by the level. | None. |
| `Mode::Elevated` | Tinted by the level. | The shadow of the level. |

The mode changes only the shadow. A flat `Level3` panel is the same color as an
elevated one, so the level is still worth setting when the shadow is not
wanted.

## The builder

`Surface::Builder` is created with the component registry and the entity
registry that owns the panel, usually the row it sits in. It builds the widget
with `makeSurface()`:

| `makeSurface()` argument | Meaning |
| --- | --- |
| `parent` | The entity the panel is attached to, usually the row. |
| `elevation` | The `theme::ElevationLevel`, from `Level0` to `Level5`. |
| `mode` | `Mode::Elevated` by default, or `Mode::Flat`. |

The same fields can be set one at a time, then built with
`registerEntity(parent)`; the scene's `withConfig` row does that:

| Option | Meaning |
| --- | --- |
| `withElevation(level)` | The elevation level of the next panel. |
| `withMode(mode)` | `Flat` or `Elevated`. |
| `withShape(role)` | The corner radius, from a `theme::ShapeRole` such as `Medium` or `Large`. |
| `withConfig(config)` | Replace the layout configuration: axis, alignment, spacing, padding, fixed size and corner radius. The pose is kept. |
| `withPose(pose)` | The position and orientation of the top-left corner. |

`makeSurface()` takes the elevation and the mode as arguments, so a call that
uses it does not need `withElevation()` or `withMode()`. The `with...()`
methods are for `registerEntity()`, where they are the only way to set them.

The layout methods are the ones of `SurfaceConfig`, shared with `View`:
`setAxis()`, `setMainAxisAlignment()`, `setCrossAxisAlignment()`,
`setSpacing()`, `setPadding()`, `setFixedWidth()`, `setFixedHeight()` and
`setBorderRadius()`. Without a fixed size the panel takes the size of its
children plus the padding.

`withConfig()` replaces the whole configuration, including the corner radius.
Call `withShape()` after it, not before:

```cpp
builder.withConfig(config).withShape(theme::ShapeRole::Large);
```

After the widget is built, `getSurfaceConfig()` reads the current components
back and `setSurfaceConfig()` applies a changed value at once.

## Changing a Surface after it is built

| Method | Effect |
| --- | --- |
| `setElevation(level)` / `getElevation()` | Change or read the level; the fill and the shadow are restyled at once. |
| `setMode(mode)` / `getMode()` | Turn the shadow on or off. |
| `setSurfaceConfig(config)` | Apply a changed layout or corner radius. |
| `setChildren(children)` | Choose and arrange the children of the panel. |
| `setColor(color)` | Write the `Color` component; the next frame replaces it. |

**`setColor()` does not last.** The panel's fill is recomputed from the
elevation in the Measure phase of every frame, so a color written by hand is
visible until the next frame and then lost. Change the elevation, the theme or
the `Surface` color role instead.

## Surface or View?

Both are containers, and a `Surface` can do everything a `View` does except
keep a color of its own:

| | `Surface` | `View` |
| --- | --- | --- |
| Fill | The surface color, tinted by the elevation. | Any color, written once with `setColor()` or `makeColorView()`. |
| Shadow | Optional, sized by the elevation. | None. |
| Color survives a frame | No: the elevation decides. | Yes. |
| Use it for | A raised panel, a card-like group, a sheet. | A flat background, a row or a column that only arranges children. |

When the color must be independent of elevation, use a colored `View`; see the
[`View` page](view.md).

## Minimal example

This is `onEnter()` of the scene this page documents, copied from
`src/scenes/widgets/SurfaceExamplePage.cpp`. The file also holds two helpers:
`levels`, the six elevation levels in order, and `elevationName()`, which turns
one into the name the buttons print.

```cpp
// src/scenes/widgets/SurfaceExamplePage.cpp (onEnter)
	void SurfaceExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		_level		= 3;
		_isElevated = true;

		beginPage("Surface");

		// Level0 to Level5, all elevated: the fill and the shadow grow with
		// the level.
		{
			auto row = beginRow();
			Surface::Builder builder(registry, *row);
			Entities widgets;
			for (const auto level: levels) {
				auto surface = builder.withShape(theme::ShapeRole::Medium)
								   .makeSurface(row, level);
				surface->setSurfaceConfig(surface->getSurfaceConfig()
											  .setFixedWidth(72.0f)
											  .setFixedHeight(48.0f));
				widgets.push_back(surface);
			}
			endRow(row, "Elevation levels", widgets);
		}

		// The same level in both modes: Flat keeps the tint and drops the
		// shadow, Elevated keeps both.
		{
			auto row = beginRow();
			Surface::Builder builder(registry, *row);
			Entities widgets;
			for (const auto mode:
				 { Surface::Mode::Flat, Surface::Mode::Elevated }) {
				auto surface =
					builder.withShape(theme::ShapeRole::Medium)
						.makeSurface(row, theme::ElevationLevel::Level3, mode);
				surface->setSurfaceConfig(surface->getSurfaceConfig()
											  .setFixedWidth(72.0f)
											  .setFixedHeight(48.0f));
				widgets.push_back(surface);
			}
			endRow(row, "Flat and elevated", widgets);
		}

		// with...() builds the same panel as makeSurface(): a fixed size, a
		// padding, a spacing and a column, with the two texts laid out in
		// it.
		{
			auto row = beginRow();
			Surface::Builder builder(registry, *row);
			_interactive =
				builder.withElevation(theme::ElevationLevel::Level3)
					.withMode(Surface::Mode::Elevated)
					.withConfig(
						entities::SurfaceConfig()
							.setAxis(
								guillaume::components::Layout::Axis::Vertical)
							.setSpacing(8.0f)
							.setPadding(16.0f)
							.setFixedWidth(200.0f)
							.setFixedHeight(96.0f))
					.withShape(theme::ShapeRole::Large)
					.registerEntity(row);

			entities::Text::Builder textBuilder(registry, *_interactive);
			_interactive->setChildren({
				textBuilder.makeText(_interactive, "Surface",
									 theme::TypeRole::TitleMedium,
									 color(SchemeColorRole::OnSurface)),
				textBuilder.makeText(_interactive, "Grouped widgets",
									 theme::TypeRole::BodySmall,
									 color(SchemeColorRole::OnSurfaceVariant)),
			});
			endRow(row, "withConfig", { _interactive });
		}

		// setElevation() and setMode() restyle the panel above and print
		// what they applied.
		{
			auto row = beginRow();
			entities::Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeButton(
				row, "Elevation",
				[this]() {
					_level			 = (_level + 1) % levels.size();
					const auto level = levels[_level];
					_interactive->setElevation(level);
					logger(std::string("Surface elevation: ")
						   + elevationName(level))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Mode",
				[this]() {
					_isElevated = !_isElevated;
					_interactive->setMode(_isElevated ? Surface::Mode::Elevated
													  : Surface::Mode::Flat);
					logger(_isElevated ? "Surface mode: elevated"
									   : "Surface mode: flat")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "Controls", widgets);
		}

		endPageWithBack("Containers", [this]() {
			goToScene<gallery::ContainersPage>();
		});
	}
```

## In-app example

- Scene: `SurfaceExamplePage` in
  `src/scenes/widgets/SurfaceExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Containers** -> **Surface page**.
- By name: `GETTING_STARTED_WIDGET=surface ./build/bin/getting_started`.
- The **Elevation levels** row shows `Level0` to `Level5` with a shadow, so
  the tint and the shadow can be compared side by side.
- The **Flat and elevated** row shows `Level3` in both modes: the fill is the
  same, the shadow is not.
- The **withConfig** row is a `Level3` panel built with the `with...()`
  methods instead of `makeSurface()`. It is 200 by 96 dp, with 16 dp of
  padding, 8 dp of spacing, `Large` corners and two texts in a column.
- **Elevation** cycles the panel of the `withConfig` row through `Level0` to
  `Level5`, starting from its `Level3`. The first click prints
  `[gallery] Surface elevation: Level4`, then `Level5`, `Level0`, and so on.
- **Mode** switches that panel between the two modes and prints
  `[gallery] Surface mode: flat` or `[gallery] Surface mode: elevated`. The
  fill does not change; the shadow appears or disappears.
- **Containers** returns to the family page, and **Home** to the start-up
  scene.
- The second example is the
  [theme page](../../src/scenes/gallery/ThemePage.cpp): its **Roundness** and
  color rows restyle a row of surfaces, because the panel is the widget the
  theme is checked on.

To see it without a person closing the window:

```sh
GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=surface ./build/bin/getting_started
```

## See also

- [guillaume `surface.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/surface.hpp)
- [guillaume `components/surface_tone.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/surface_tone.hpp)
- [guillaume `systems/surface_tone.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/surface_tone.hpp)
- [guillaume `components/layout.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/layout.hpp)
- [The `View` page](view.md)
- Family page: [`ContainersPage`](../../src/scenes/gallery/ContainersPage.cpp)
- Second example: [`ThemePage`](../../src/scenes/gallery/ThemePage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)

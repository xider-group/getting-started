# Badge

A `Badge` is a small colored pill or dot that shows a count or a short status
attached to another control. Use the `Dot` variant for a plain status
indicator, `Small` for a compact count and `Large` for a count that needs more
room.

## Minimal example

```cpp
// src/scenes/widgets/BadgeExamplePage.cpp (excerpt)
#include <guillaume/entities/badge.hpp>

// ...
Badge::Builder builder(registry, *row);
widgets.push_back(builder.makeBadge(row, "", Badge::Variant::Dot));
widgets.push_back(builder.makeBadge(row, "3", Badge::Variant::Small));
widgets.push_back(builder.makeBadge(row, "999+", Badge::Variant::Large));
```

[`makeBadge()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/badge.hpp#L162)
takes the entity that owns the badge, then the label and the variant:

| Argument | Meaning |
| --- | --- |
| `parent` | The entity the badge is attached to, usually a row. |
| `label` | The text drawn in the badge; ignored by `Dot`. |
| `variant` | `Badge::Variant::Dot`, `Small` or `Large`. |

The builder takes the component registry and the entity registry of the parent.
It returns to its defaults after each call, so one builder can create several
badges in a row. `Badge::create(registry, config, variant, label)` builds the
same widget without registering it in an entity registry; the caller owns it.

### Variants

`Badge::Variant` chooses the height and whether a label is shown:

| Variant | Height | Label |
| --- | --- | --- |
| `Dot` | 6 dp | none |
| `Small` | 16 dp | shown when non-empty |
| `Large` (the default) | 20 dp | shown when non-empty |

The height is the height of the variant, or the override of `setSize()`. The
width is the height, or more when the label is wider: the label width plus
3 dp on each side. The label font size is half the badge height.

### The label rule

A `Dot` badge has no label: `makeBadge()` stores the label, but the system
draws no text for a `Dot`, so `makeBadge(row, "9", Badge::Variant::Dot)` looks
the same as `makeBadge(row, "", Badge::Variant::Dot)`. The other two variants
show their label.

The label is a `Text` child owned by the badge. It is created the first time
the variant is not `Dot` and the label is not empty: at construction, or later
in `setLabel()` or `setVariant()`. It is never removed. A badge switched back
to `Dot` keeps its label child with an empty text, and switching to `Small` or
`Large` shows the stored label again.

## Methods

| Call | Effect |
| --- | --- |
| `setLabel(label)` | Replace the text and restyle at once. Creates the label child when the variant is not `Dot` and the label is not empty. |
| `setVariant(variant)` | Change the size class and resize at once. Leaving `Dot` with a non-empty label creates the label child; switching to `Dot` empties its text. |
| `setSize(size)` | Override the height of the variant, in dp; the label font size follows as half the height. Throws `std::invalid_argument` when `size` is not positive. |
| `clearSize()` | Drop the height override and return to the height of the variant. |
| `setContainerColor(color)` | Override the fill color of the pill. Without an override the `Error` color of the active theme is used. |
| `setContentColor(color)` | Override the color of the label. Without an override the `OnError` color of the active theme is used. |
| `setVisible(visible)` | Show or hide the badge with a 150 ms fade. A hidden badge is fully transparent but keeps its place in the layout. The fade starts from the current opacity, so it can be reversed midway. |
| `setColor(color)` | Inherited from `SurfaceBase`. Sets the fill color, but `systems::Badge` writes it again on every Layout pass, so the override does not last: use `setContainerColor()`. |
| `setBorderRadius(radius)` | Inherited from `SurfaceBase`. Sets the corner radius, but `systems::Badge` sets it to the full shape radius every Layout pass, so the override does not last: the badge is always a pill or a circle. |

The setters return the badge, so they chain. `setVisible()` starts the badge's
`components::Animation`; the other setters restyle at once.

### Builder options

Each `with...()` method returns the builder, so they chain, and
`registerEntity(parent)` builds and attaches the badge.

| Call | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | `Dot`, `Small` or `Large` | `Large` |
| `withLabel(label)` | The label text | empty |
| `withPose(pose)` | The pose of the top-left corner | a default pose |

Inside a row the layout system writes the position of each child, so the pose
set with `withPose()` is replaced by the row's layout.

## Where badges come from in the sample

- **Standalone**, in the lists page:
  [`ListsPage.cpp`](../../src/scenes/gallery/ListsPage.cpp) builds a `Dot`, a
  `Small` with `"3"` and a `Large` with `"999+"` with the same three
  `makeBadge()` calls as the minimal example.
- **On a navigation destination**, in the navigation page:
  [`NavigationPage.cpp`](../../src/scenes/gallery/NavigationPage.cpp) calls
  [`bar->setBadge(1, "3")`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp#L300)
  to show a badge on the second destination of a `NavigationBar`. The bar builds
  and owns that badge; an empty string switches it to the `Dot` variant.

## In-app example

- Scene: `BadgeExamplePage` in
  [`src/scenes/widgets/BadgeExamplePage.cpp`](../../src/scenes/widgets/BadgeExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Lists** -> **Badge page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=badge ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/BadgeExamplePage.cpp
void BadgeExamplePage::onEnter(void)
{
	using Badge	   = entities::Badge;
	using Button   = entities::Button;
	auto &registry = getComponentRegistry();

	beginPage("Badge");

	// Dot, Small and Large, as in the lists page. A Dot badge has no
	// label; the other two show theirs.
	{
		auto row = beginRow();
		Badge::Builder builder(registry, *row);
		gallery::Entities widgets;
		widgets.push_back(builder.makeBadge(row, "", Badge::Variant::Dot));
		widgets.push_back(
			builder.makeBadge(row, "3", Badge::Variant::Small));
		widgets.push_back(
			builder.makeBadge(row, "999+", Badge::Variant::Large));
		endRow(row, "Variant", widgets);
	}

	// A Dot ignores the label it is given: the component stores it, but
	// the system draws no text for a Dot.
	{
		auto row = beginRow();
		Badge::Builder builder(registry, *row);
		gallery::Entities widgets;
		widgets.push_back(builder.makeBadge(row, "9", Badge::Variant::Dot));
		widgets.push_back(
			builder.makeBadge(row, "12", Badge::Variant::Small));
		widgets.push_back(
			builder.makeBadge(row, "New", Badge::Variant::Large));
		endRow(row, "Label rule", widgets);
	}

	// One badge changed by the buttons: setLabel() and setVariant().
	{
		auto row = beginRow();
		Badge::Builder builder(registry, *row);
		auto badge = builder.makeBadge(row, "3", Badge::Variant::Large);
		Button::Builder buttonBuilder(registry, *row);
		gallery::Entities widgets { badge };

		auto labels = std::make_shared<std::vector<std::string>>(
			std::vector<std::string> { "3", "12", "999+", "" });
		auto labelIndex = std::make_shared<std::size_t>(0);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Next label",
			[badge, labels, labelIndex]() {
				*labelIndex = (*labelIndex + 1) % labels->size();
				const std::string &label = (*labels)[*labelIndex];
				badge->setLabel(label);
				gallery::logger(
					"Badge label: "
					+ (label.empty() ? std::string("(empty)") : label))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		auto variants = std::make_shared<std::vector<Badge::Variant>>(
			std::vector<Badge::Variant> { Badge::Variant::Large,
										  Badge::Variant::Small,
										  Badge::Variant::Dot });
		auto variantIndex = std::make_shared<std::size_t>(0);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Next variant",
			[badge, variants, variantIndex]() {
				*variantIndex	   = (*variantIndex + 1) % variants->size();
				const auto variant = (*variants)[*variantIndex];
				badge->setVariant(variant);
				gallery::logger(std::string("Badge variant: ")
								+ variantName(variant))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "setLabel, setVariant", widgets);
	}

	// setSize() overrides the height of the variant; the label font size
	// is half the height. clearSize() returns to the variant height.
	{
		auto row = beginRow();
		Badge::Builder builder(registry, *row);
		auto badge = builder.makeBadge(row, "42", Badge::Variant::Large);
		Button::Builder buttonBuilder(registry, *row);
		gallery::Entities widgets { badge };

		widgets.push_back(buttonBuilder.makeButton(
			row, "Size 32",
			[badge]() {
				badge->setSize(32.0f);
				gallery::logger(
					"Badge size: "
					+ std::to_string(static_cast<int>(badge->getSize())))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));
		widgets.push_back(buttonBuilder.makeButton(
			row, "Clear size",
			[badge]() {
				badge->clearSize();
				gallery::logger(
					"Badge size: "
					+ std::to_string(static_cast<int>(badge->getSize()))
					+ " (variant)")();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "setSize", widgets);
	}

	// setContainerColor() and setContentColor() override the Error and
	// OnError roles of the theme.
	{
		auto row = beginRow();
		Badge::Builder builder(registry, *row);
		auto badge = builder.makeBadge(row, "7", Badge::Variant::Large);
		badge->setContainerColor(gallery::color(SchemeColorRole::Primary));
		badge->setContentColor(gallery::color(SchemeColorRole::OnPrimary));
		Button::Builder buttonBuilder(registry, *row);
		gallery::Entities widgets { badge };

		auto palettes =
			std::make_shared<std::vector<Palette>>(std::vector<Palette> {
				{ "Primary", SchemeColorRole::Primary,
				  SchemeColorRole::OnPrimary },
				{ "Secondary", SchemeColorRole::Secondary,
				  SchemeColorRole::OnSecondary },
				{ "Tertiary", SchemeColorRole::Tertiary,
				  SchemeColorRole::OnTertiary },
				{ "Error", SchemeColorRole::Error,
				  SchemeColorRole::OnError },
			});
		auto paletteIndex = std::make_shared<std::size_t>(0);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Next colors",
			[badge, palettes, paletteIndex]() {
				*paletteIndex = (*paletteIndex + 1) % palettes->size();
				const auto &palette = (*palettes)[*paletteIndex];
				badge->setContainerColor(gallery::color(palette.container));
				badge->setContentColor(gallery::color(palette.content));
				gallery::logger(std::string("Badge colors: ")
								+ palette.name)();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "Color", widgets);
	}

	// setVisible() fades the badge out and in over 150 ms; a hidden
	// badge keeps its place in the row.
	{
		auto row = beginRow();
		Badge::Builder builder(registry, *row);
		auto badge = builder.makeBadge(row, "3", Badge::Variant::Large);
		Button::Builder buttonBuilder(registry, *row);
		gallery::Entities widgets { badge };

		widgets.push_back(buttonBuilder.makeButton(
			row, "Toggle visible",
			[badge]() {
				const bool visible = !badge->isVisible();
				badge->setVisible(visible);
				gallery::logger(std::string("Badge visible: ")
								+ (visible ? "true" : "false"))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "setVisible", widgets);
	}

	// setColor() and setBorderRadius() come from SurfaceBase;
	// systems::Badge writes both on every Layout pass, so the next frame
	// replaces them. Use setContainerColor() and setSize() instead.
	{
		auto row = beginRow();
		Badge::Builder builder(registry, *row);
		auto badge = builder.makeBadge(row, "3", Badge::Variant::Large);
		Button::Builder buttonBuilder(registry, *row);
		gallery::Entities widgets { badge };

		widgets.push_back(buttonBuilder.makeButton(
			row, "setColor",
			[badge]() {
				badge->setColor(gallery::color(SchemeColorRole::Primary));
				gallery::logger(
					"setColor: Primary (replaced by systems::Badge)")();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));
		widgets.push_back(buttonBuilder.makeButton(
			row, "setBorderRadius",
			[badge]() {
				badge->setBorderRadius(8.0f);
				gallery::logger(
					"setBorderRadius: 8 (replaced by systems::Badge)")();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "setColor, setBorderRadius", widgets);
	}

	endPageWithBack("Lists page", [this]() {
		goToScene<gallery::ListsPage>();
	});
}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Next label` | `[gallery] Badge label: 12`, then `999+`, `(empty)` and `3` | The label changes; `(empty)` leaves the pill without text. |
| `Next variant` | `[gallery] Badge variant: Small`, then `Dot` and `Large` | The badge resizes; `Dot` draws no label, and `Small`/`Large` draw the stored label again. |
| `Size 32` | `[gallery] Badge size: 32` | The badge grows to 32 dp high and its label follows. |
| `Clear size` | `[gallery] Badge size: 20 (variant)` | The badge returns to the 20 dp height of `Large`. |
| `Next colors` | `[gallery] Badge colors: Secondary`, then `Tertiary`, `Error` and `Primary` | The fill and label colors change; the badge starts with `Primary` and `OnPrimary`. |
| `Toggle visible` | `[gallery] Badge visible: false`, then `true` | The badge fades out and in over 150 ms and keeps its space in the row while hidden. |
| `setColor` | `[gallery] setColor: Primary (replaced by systems::Badge)` | The fill is replaced by the themed error color on the next Layout pass. |
| `setBorderRadius` | `[gallery] setBorderRadius: 8 (replaced by systems::Badge)` | The corners stay fully rounded on the next Layout pass. |
| `Lists page` | nothing | Returns to the family page; `Home` returns to the start-up scene. |

The two static rows show the three variants and the label rule: the `Dot`
built with `"9"` draws no text, and the `Small` and `Large` badges next to it
show theirs.

## See also

- [guillaume `badge.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/badge.hpp):
  the widget, the builder and the setters.
- [guillaume `components/badge.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/badge.hpp):
  `Variant` and the state of the badge.
- [guillaume `systems/badge.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/badge.hpp):
  the sizing, coloring and fade rules.
- [guillaume `navigation_bar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp):
  `NavigationBar::setBadge()`.
- Family page: [`ListsPage`](../../src/scenes/gallery/ListsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

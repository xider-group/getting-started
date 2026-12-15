# Icon

An `Icon` is one glyph of the bundled Material Symbols font, chosen by name and
drawn as text, so it stays sharp at any size instead of scaling a bitmap. Use
it for a symbol that carries no text of its own, next to a label or inside a
button.

## Minimal example

This is the `onEnter()` of `IconExamplePage`, the scene this page documents:

```cpp
// src/scenes/widgets/IconExamplePage.cpp (excerpt)
#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/icon.hpp>

// ...

void IconExamplePage::onEnter(void)
{
	auto &registry = getComponentRegistry();

	beginPage("Icon");

	// The glyphs the gallery uses. A name outside the font's code point
	// table is drawn as "?", so this set is the safe list.
	{
		auto row = beginRow();
		entities::Icon::Builder builder(registry, *row);
		gallery::Entities widgets;
		for (const std::string glyph:
			 { "home", "search", "settings", "favorite", "delete" }) {
			widgets.push_back(builder.makeIcon(
				row, glyph, 32.0f, gallery::color(SchemeColorRole::Primary),
				components::Glyph::Style::Outlined));
		}
		endRow(row, "Glyphs", widgets);
	}

	// An icon has no size of its own: the font size is what sizes it.
	{
		auto row = beginRow();
		entities::Icon::Builder builder(registry, *row);
		gallery::Entities widgets;
		for (const float size: { 16.0f, 24.0f, 32.0f, 48.0f }) {
			widgets.push_back(
				builder.makeIcon(row, "home", size,
								 gallery::color(SchemeColorRole::OnSurface),
								 components::Glyph::Style::Outlined));
		}
		endRow(row, "Sizes", widgets);
	}

	// The colour comes from a scheme role, like every other widget.
	{
		auto row = beginRow();
		entities::Icon::Builder builder(registry, *row);
		gallery::Entities widgets;
		for (const SchemeColorRole role:
			 { SchemeColorRole::Primary, SchemeColorRole::Secondary,
			   SchemeColorRole::Tertiary, SchemeColorRole::Error,
			   SchemeColorRole::OnSurface }) {
			widgets.push_back(builder.makeIcon(
				row, "favorite", 32.0f, gallery::color(role),
				components::Glyph::Style::Outlined));
		}
		endRow(row, "Colours", widgets);
	}

	// with...() configures the same fields as makeIcon() and builds the
	// widget with registerEntity().
	{
		auto row = beginRow();
		entities::Icon::Builder builder(registry, *row);
		auto settings =
			builder.withGlyphName("settings")
				.withFontSize(48.0f)
				.withColor(gallery::color(SchemeColorRole::Secondary))
				.withStyle(components::Glyph::Style::Rounded)
				.registerEntity(row);
		endRow(row, "Builder options", { settings });
	}

	// One icon, changed by the buttons. The style selects the Material
	// Symbols family the glyph is measured and drawn with.
	{
		auto row = beginRow();
		entities::Icon::Builder builder(registry, *row);
		auto icon =
			builder.makeIcon(row, "favorite", 48.0f,
							 gallery::color(SchemeColorRole::Primary),
							 components::Glyph::Style::Outlined);
		icon->setAccessibilityLabel("Icon changed by the buttons");

		entities::Button::Builder buttonBuilder(registry, *row);
		gallery::Entities widgets { icon };

		auto glyphs = std::make_shared<std::vector<std::string>>(
			std::vector<std::string> { "favorite", "home", "search",
									   "settings", "delete" });
		auto index = std::make_shared<std::size_t>(0);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Next glyph",
			[icon, glyphs, index]() {
				*index = (*index + 1) % glyphs->size();
				icon->setGlyphName((*glyphs)[*index]);
				gallery::logger("Glyph: " + (*glyphs)[*index])();
			},
			entities::Button::Color::Tonal, entities::Button::Shape::Round,
			entities::Button::Size::Small, false));

		auto fontSize = std::make_shared<float>(48.0f);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Smaller",
			[icon, fontSize]() {
				*fontSize = std::max(16.0f, *fontSize - 8.0f);
				icon->setFontSize(*fontSize);
				gallery::logger(
					"Font size: "
					+ std::to_string(static_cast<int>(*fontSize)))();
			},
			entities::Button::Color::Tonal, entities::Button::Shape::Round,
			entities::Button::Size::Small, false));
		widgets.push_back(buttonBuilder.makeButton(
			row, "Larger",
			[icon, fontSize]() {
				*fontSize = std::min(72.0f, *fontSize + 8.0f);
				icon->setFontSize(*fontSize);
				gallery::logger(
					"Font size: "
					+ std::to_string(static_cast<int>(*fontSize)))();
			},
			entities::Button::Color::Tonal, entities::Button::Shape::Round,
			entities::Button::Size::Small, false));

		const std::vector<std::pair<std::string, components::Glyph::Style>>
			styles {
				{ "Outlined", components::Glyph::Style::Outlined },
				{ "Rounded", components::Glyph::Style::Rounded },
				{ "Sharp", components::Glyph::Style::Sharp },
			};
		for (const auto &[label, style]: styles) {
			widgets.push_back(buttonBuilder.makeButton(
				row, label,
				[icon, label, style]() {
					icon->setStyle(style);
					gallery::logger("Style: " + label)();
				},
				entities::Button::Color::Tonal,
				entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
		}
		endRow(row, "Change", widgets);
	}

	endPageWithBack("Text page", [this]() {
		goToScene<gallery::TextPage>();
	});
}
```

The four arguments of
[`makeIcon()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/icon.hpp)
are:

| Argument | Meaning |
| --- | --- |
| `iconName` | A Material Symbols name such as `"home"`, not a path or a character. |
| `fontSize` | The size of the glyph, in dp. |
| `color` | The colour, usually `guillaume::getActiveColor(SchemeColorRole::...)`. |
| `style` | A `components::Glyph::Style`: `Outlined`, `Rounded` or `Sharp`. |

The same fields can be configured one at a time with `withGlyphName()`,
`withFontSize()`, `withColor()` and `withStyle()`, then built with
`registerEntity(parent)`; see the "Builder options" row above. The builder
returns to its defaults after each widget, so one builder can build a row of
icons.

### Names and pitfalls

- **A name missing from the font's code point table is drawn as `?`.** The
  five names the gallery uses (`home`, `search`, `settings`, `favorite`,
  `delete`) are a safe list; check a new name in the scene before relying on
  it.
- **The `Bound` is overwritten every frame with the measured size.** Size an
  icon with its font size; there is no separate size to set.
- **The style selects the Material Symbols family.** Since `v2026.9.0`
  `Outlined`, `Rounded` and `Sharp` load
  `fonts/Material_Symbols_<Style>/` from the resource root, so an
  application must ship the directory of every style it draws; this one
  copies the three from guillaume's example assets.

### Accessibility

An icon is decorative for assistive technologies until
`setAccessibilityLabel()` gives it a non-empty label, which adds an
`Accessibility` component with the `Image` role. A later empty label clears it
and makes the icon decorative again. The icon in the "Change" row of the scene
has the label "Icon changed by the buttons".

### Icon, Text and Image

- A `Text` holds a string, styled by a `TypeRole`. It can contain a symbol
  copied as a character, but it is still text: the font is the text font, and
  the string is the content.
- An `Icon` selects a glyph by name from the icon font, and its font size is
  its size. It cannot hold a string.
- An `Image` draws a texture file and has an explicit size. An icon has no
  bitmap: it is one font glyph, coloured by the theme role you pass.

## In-app example

- Scene: `IconExamplePage` in
  `src/scenes/widgets/IconExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Text** -> **Icon page**.
- By name: `GETTING_STARTED_WIDGET=icon ./build/bin/getting_started`.
- Interactions:
  - **Next glyph** cycles the big icon through `favorite`, `home`, `search`,
    `settings` and `delete`, and prints `[gallery] Glyph: <name>`.
  - **Smaller** and **Larger** change the font size in steps of 8 dp between
    16 and 72, and print `[gallery] Font size: <dp>`.
  - **Outlined**, **Rounded** and **Sharp** redraw the icon in that family
    and print `[gallery] Style: <style>`.
  - **Text page** returns to the family page, and **Home** to the start-up
    scene.

To see it without a person closing the window:

```sh
GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=icon ./build/bin/getting_started
```

## See also

- [guillaume `icon.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/icon.hpp)
- [guillaume `glyph.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/glyph.hpp)
- Family page: [`TextPage`](../../src/scenes/gallery/TextPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)

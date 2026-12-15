# Divider

A `Divider` is a thin horizontal line separating two pieces of content. It is
a leaf widget: it has no children and no interaction of its own. Use it to
group rows of a page or to split a list of items without drawing a full border
around each one.

## What a Divider is

[`Divider`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/divider.hpp)
holds its state in
[`components::Divider`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/divider.hpp):
variant, length, thickness, inset, color and origin pose. Every frame
[`systems::Divider`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/divider.hpp)
turns that state into the entity's `Transform`, `Bound`, `Line` and `Color`,
and the line renderer draws the stroke.

Lengths, thicknesses and insets are in dp. The entity's `Transform`, `Bound`,
`Line` thickness and `Color` are overwritten from the component every frame:
change the divider through its setters, not by writing those components.

## Variants

`Variant` is `guillaume::entities::Divider::Variant`. It chooses which ends of
the line the inset shortens:

- `FullWidth`: spans the whole length, no inset.
- `Inset`: leaves the inset on the leading (left) end.
- `Middle`: leaves the inset on both ends.

```text
FullWidth   ┌────────────────────────────┐   200 dp total, 200 dp drawn
            └────────────────────────────┘

Inset       ┌────────────────────────────┐   200 dp total, 184 dp drawn
            │    └──────────────────────┘   16 dp inset on the leading end

Middle      ┌────────────────────────────┐   200 dp total, 168 dp drawn
            │    └────────────────┘    │   16 dp inset on both ends
```

The drawn line is the total length minus the inset of each shortened end, and
never negative. The inset is 16 dp by default.

## Creating a divider

[`Divider::Builder`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/divider.hpp)
takes the component registry and the entity registry that owns the divider
(the row or the view it is placed in). `makeDivider(parent, length, variant)`
builds the divider, registers it under `parent` and resets the builder to its
defaults:

```cpp
using Divider = entities::Divider;
Divider::Builder builder(registry, *row);
auto divider = builder.makeDivider(
	row, 200.0f, Divider::Variant::FullWidth);
```

`length` is the total length in dp, insets included, and `variant` chooses
which ends are shortened. One builder can create several dividers in a row
because each call resets it.

The `with...` methods configure the next built divider and chain:

| Call | Effect | Default |
| --- | --- | --- |
| `withThickness(thickness)` | stroke thickness in dp | `HairlineThickness` |
| `withInset(inset)` | how much an inset end is shortened, in dp | 16 dp |
| `withColor(color)` | stroke color | the `OutlineVariant` color of the active theme when the builder was reset |
| `withPose(pose)` | origin pose of the line before the leading inset | default pose |
| `withLength(length)` | total length in dp, insets included | 100 dp |
| `withVariant(variant)` | which ends are inset | `FullWidth` |

`makeDivider()` takes the length and the variant as its own arguments and
overrides `withLength()` and `withVariant()`, so set the other options before
the call:

```cpp
auto divider = builder.withThickness(Divider::BoldThickness)
				   .withInset(24.0f)
				   .withColor(gallery::color(SchemeColorRole::Primary))
				   .makeDivider(row, 200.0f, Divider::Variant::Middle);
```

## Thickness

`Divider` has two thickness constants:

| Constant | Value | Use |
| --- | --- | --- |
| `Divider::HairlineThickness` | 0.5 dp | the default stroke |
| `Divider::BoldThickness` | 1.0 dp | a stronger separation |

Pass either to `withThickness()` when creating the divider, or switch after
creation with `setBold(true)` / `setBold(false)`. `isBold()` reports whether
the current thickness is at least `BoldThickness`, whichever setter wrote it.

## Changing a divider after creation

The setters return the divider, so they chain, and each one updates the drawn
line at once:

| Call | Effect |
| --- | --- |
| `setVariant(variant)` | changes which ends are inset and moves the line |
| `setLength(length)` | changes the total length in dp |
| `setThickness(thickness)` | changes the stroke thickness in dp |
| `setBold(bold)` | switches between `HairlineThickness` and `BoldThickness` |
| `setInset(inset)` | changes the inset in dp; no effect with `FullWidth` |
| `setColor(color)` | changes the stroke color |
| `getVariant()` | returns the current variant |

## Where a Divider is not needed

A `List` already inserts a divider between its rows:
`List::divider()` is an item of the list that draws one. Do not add a separate
`Divider` between two list items. A `NavigationDrawer` has the same shorthand
with `addDivider()`.

```cpp
auto list = builder.makeList(
	row, List::Variant::TwoLine,
	{ List::subheader("Mail"), inbox, sent, List::divider(), folders });
```

## Minimal example

This is an excerpt from `onEnter()` of the scene that this page documents,
copied from `src/scenes/widgets/DividerExamplePage.cpp`:

```cpp
// src/scenes/widgets/DividerExamplePage.cpp (excerpt)
using Divider = entities::Divider;	// at the top of onEnter()

auto row = beginRow();
Divider::Builder builder(registry, *row);
auto divider =
	builder.makeDivider(row, 200.0f, Divider::Variant::Inset);
endRow(row, "Inset", { divider });
```

The scene builds a page with one row per variant and per thickness. Each row
calls `beginRow()`, creates the divider with the row as its parent, and passes
it to `endRow()`, which puts the caption and the widget in the row.

## In-app example

- Scene: `DividerExamplePage` in
  [`src/scenes/widgets/DividerExamplePage.cpp`](../../src/scenes/widgets/DividerExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Lists** -> **Divider page**.
- By name:
  `GETTING_STARTED_WIDGET=divider ./build/bin/getting_started`.
- Without a person closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=divider ./build/bin/getting_started`.

The page shows the three variants (`FullWidth`, `Inset`, `Middle`), the
`Hairline` and `Bold` thicknesses, and a divider changed after creation with
four buttons. Each click prints a `[gallery]` line:

| Click | What it prints | What changes on screen |
| --- | --- | --- |
| **Variant** | `divider variant: Inset`, `divider variant: Middle` or `divider variant: FullWidth` | Which ends of the after-creation divider are shortened, cycling through the three variants. |
| **Thickness** | `divider thickness: bold` or `divider thickness: hairline` | The stroke of the after-creation divider between 1 dp and 0.5 dp. |
| **Inset** | `divider inset: 32` or `divider inset: 16` | How much the inset ends of the after-creation divider are shortened. Visible with `Inset` and `Middle`. |
| **Color** | `divider color: primary` or `divider color: outline` | The stroke color of the after-creation divider between `Primary` and `OutlineVariant`. |

**Back** returns to `ListsPage`; **Home** returns to `HomeScene`.

This is the whole `onEnter()` of the scene:

```cpp
// src/scenes/widgets/DividerExamplePage.cpp
	void DividerExamplePage::onEnter(void)
	{
		using Divider  = entities::Divider;
		auto &registry = getComponentRegistry();

		_variant	 = Divider::Variant::FullWidth;
		_isBold		 = false;
		_isWideInset = false;
		_isPrimary	 = false;

		beginPage("Divider");

		// The three variants, 200 dp long. The inset is 16 dp by default.
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto divider =
				builder.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "FullWidth", { divider });
		}
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto divider =
				builder.makeDivider(row, 200.0f, Divider::Variant::Inset);
			endRow(row, "Inset", { divider });
		}
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto divider =
				builder.makeDivider(row, 200.0f, Divider::Variant::Middle);
			endRow(row, "Middle", { divider });
		}

		// The two thicknesses: the hairline is the default, the bold stroke
		// is one dp.
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto hairline =
				builder.withThickness(Divider::HairlineThickness)
					.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "Hairline", { hairline });
		}
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto bold =
				builder.withThickness(Divider::BoldThickness)
					.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "Bold", { bold });
		}

		// A divider changed after creation. Each button calls one setter and
		// prints what changed.
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			_sample =
				builder.withThickness(Divider::HairlineThickness)
					.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "After creation", { _sample });
		}
		{
			auto row = beginRow();
			entities::Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeButton(
				row, "Variant",
				[this]() {
					switch (_variant) {
						case entities::Divider::Variant::FullWidth:
							_variant = entities::Divider::Variant::Inset;
							logger("divider variant: Inset")();
							break;
						case entities::Divider::Variant::Inset:
							_variant = entities::Divider::Variant::Middle;
							logger("divider variant: Middle")();
							break;
						case entities::Divider::Variant::Middle:
							_variant = entities::Divider::Variant::FullWidth;
							logger("divider variant: FullWidth")();
							break;
					}
					_sample->setVariant(_variant);
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Thickness",
				[this]() {
					_isBold = !_isBold;
					_sample->setBold(_isBold);
					logger(_isBold ? "divider thickness: bold"
								   : "divider thickness: hairline")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Inset",
				[this]() {
					_isWideInset = !_isWideInset;
					_sample->setInset(_isWideInset ? 32.0f : 16.0f);
					logger(_isWideInset ? "divider inset: 32"
										: "divider inset: 16")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Color",
				[this]() {
					_isPrimary = !_isPrimary;
					_sample->setColor(
						color(_isPrimary ? SchemeColorRole::Primary
										 : SchemeColorRole::OutlineVariant));
					logger(_isPrimary ? "divider color: primary"
									  : "divider color: outline")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "Controls", widgets);
		}

		endPageWithBack("Lists", [this]() {
			goToScene<gallery::ListsPage>();
		});
	}

```

## See also

- [guillaume `divider.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/divider.hpp)
- [guillaume `components/divider.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/divider.hpp)
- [guillaume `systems/divider.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/divider.hpp)
- [guillaume `list.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/list.hpp)
- Family page: [`ListsPage`](../../src/scenes/gallery/ListsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)

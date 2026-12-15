# Card

A `Card` is a rounded panel that groups a cover image, a title, a text and
action buttons about one subject. Use it for one item of content, such as an
article, a product or a place, when the item needs an image and its own
actions. Use a `Surface` for a plain raised panel, and a `View` when the box
only arranges its children.

## Minimal example

```cpp
// src/scenes/widgets/CardExamplePage.cpp (excerpt)
#include <guillaume/entities/card.hpp>

using gallery::logger;

// ...
auto elevated = builder.makeCard(row, Card::Variant::Elevated);
elevated->setTitle("Elevated", "Card");
elevated->setOnPress(logger("Elevated card pressed"));
```

[`makeCard()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L237)
takes the entity that owns the card, usually the row, then the variant. It
registers the card and resets the builder, like the other `make...()`
shortcuts. The returned card has no section yet; the `set...()` and
`addAction()` calls below fill it.

## Variants

[`Card::Variant`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/card.hpp#L70)
chooses the look of the panel:

| Variant | Fill | Shadow | While pressed |
| --- | --- | --- | --- |
| `Elevated` (default) | tinted surface | level 1 | raised to level 2 |
| `Filled` | the `SurfaceVariant` color | none | no elevation change |
| `Outlined` | the `Surface` color | none, a 1 dp `OutlineVariant` stroke instead | no elevation change |

The variant changes the panel only. The sections and the `[gallery]` line of
a card are the same in the three variants.

## Sections

The card is composed of four sections, always laid out in this order: cover,
title, content, actions.

| Call | Section it creates | Size |
| --- | --- | --- |
| [`setCover(texturePath)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L327) | an `Image` at the top | `Card::CoverHeight` high, the inner width of the card |
| [`setTitle(title, subtitle)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L343) | a section with a `BodyLarge` title and, if given, a `BodyMedium` subtitle | at least `Card::TitleMinHeight` |
| [`setContent(content)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L355) | a one-line `BodyMedium` text under the title | follows the text |
| [`addAction(label, onPress)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L369) | a `Text` button at the end of an actions row | follows the button |
| [`setOnPress(onPress)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L292) | no section: makes the whole panel pressable | — |
| [`setDisabled(disabled)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L310) | no section: makes the panel ignore presses | — |

A few rules follow from how the sections are built:

- The sections are created by the first call that gives them a non-empty
  value. Later calls only change their text or texture, and an action cannot
  be removed.
- The card owns its cover, its title section, its content text and its
  actions row; the actions row owns the buttons. Destroying the card
  destroys them.
- A section takes the inner width of the card when it is created, so set the
  width before composing. With the default 16 dp padding, the inside of a
  240 dp card is 208 dp wide.
- `systems::Card` writes the fill, the stroke, the elevation and the title's
  accessibility label every frame. Colours set directly on those components
  do not last; the corner radius does.

## Sizes

Two constants size the sections that need a fixed height:

| Constant | Value | Used by |
| --- | --- | --- |
| [`Card::CoverHeight`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L118) | 195 dp | the cover image, which is as wide as the inside of the card |
| [`Card::TitleMinHeight`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L124) | 72 dp | the title section, which never shrinks below it |

A card is 240 dp wide by default and its height follows the sections, so a
card with a cover, a title, a content text and an actions row is roughly
195 + 72 + text + actions + padding high. `withWidth()` and `withHeight()`
change both.

## Builder options

`makeCard()` takes the variant as an argument, so a call that uses it needs
no other option. The same fields are available one at a time for a card
built over several statements and attached with `registerEntity(parent)`, as
the Options row of the example does:

| Option | Sets |
| --- | --- |
| [`withVariant(variant)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L181) | `Elevated`, `Filled` or `Outlined` |
| [`withWidth(width)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L189) | the fixed width in dp, 240 by default; the sections are sized from it |
| [`withHeight(height)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L197) | a forced height in dp; by default the height follows the sections |
| [`withBorderRadius(radius)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L206) | the corner radius in dp; the `Medium` shape of the active theme by default |
| [`withOnPress(onPress)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L214) | makes the card pressable, as `setOnPress()` does |
| [`withDisabled(disabled)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L222) | builds the card disabled or enabled |
| [`withPose(pose)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp#L173) | where the top-left corner of the card sits |

`makeCard()` calls `withVariant()` itself, so a `withVariant()` placed before
it would be overwritten by the argument. Use `registerEntity()` when the
variant comes from the option chain.

## In-app example

`CardExamplePage` in
[`src/scenes/widgets/CardExamplePage.cpp`](../../src/scenes/widgets/CardExamplePage.cpp)
is the code this page documents. Its whole `onEnter()`:

```cpp
// src/scenes/widgets/CardExamplePage.cpp
void CardExamplePage::onEnter(void)
{
	using Card	   = entities::Card;
	auto &registry = getComponentRegistry();

	beginPage("Card");

	// The three variants side by side. Only the Elevated card is
	// pressable, so a click on the other two does nothing.
	{
		auto row = beginRow();
		Card::Builder builder(registry, *row);
		Entities widgets;

		auto elevated = builder.makeCard(row, Card::Variant::Elevated);
		elevated->setTitle("Elevated", "Card");
		elevated->setOnPress(logger("Elevated card pressed"));
		widgets.push_back(elevated);

		auto filled = builder.makeCard(row, Card::Variant::Filled);
		filled->setTitle("Filled", "Card");
		widgets.push_back(filled);

		auto outlined = builder.makeCard(row, Card::Variant::Outlined);
		outlined->setTitle("Outlined", "Card");
		widgets.push_back(outlined);

		endRow(row, "Variant", widgets);
	}

	// Every section, in the order the card lays them out: a cover, a
	// title with a subtitle, a content text and a row of actions. The
	// card itself is pressable too.
	{
		auto row = beginRow();
		Card::Builder builder(registry, *row);
		auto card = builder.makeCard(row, Card::Variant::Elevated);
		card->setCover("textures/default_texture.png");
		card->setTitle("Mont Blanc", "4806 m");
		card->setContent("The highest summit of the Alps.");
		card->addAction("Share", logger("Card action: share"));
		card->addAction("Open", logger("Card action: open"));
		card->setOnPress(logger("Card pressed"));
		endRow(row, "Sections", { card });
	}

	// The with... options configure the card before registerEntity()
	// attaches it to the row. makeCard() sets the variant itself.
	{
		auto row = beginRow();
		Card::Builder builder(registry, *row);
		auto card = builder.withVariant(Card::Variant::Outlined)
						.withWidth(280.0f)
						.withHeight(160.0f)
						.withBorderRadius(28.0f)
						.withOnPress(logger("Options card pressed"))
						.withDisabled(false)
						.registerEntity(row);
		card->setTitle("Options", "withWidth, withHeight");
		card->setContent("A fixed size and a custom radius.");
		endRow(row, "Options", { card });
	}

	// A disabled card ignores presses. The Toggle button enables and
	// disables it at run time with setDisabled().
	{
		auto row = beginRow();
		Card::Builder builder(registry, *row);
		auto card = builder.makeCard(row, Card::Variant::Filled);
		card->setTitle("Disabled", "Press to check");
		card->setOnPress(logger("Disabled card pressed"));
		card->setDisabled(true);

		entities::Button::Builder buttonBuilder(registry, *row);
		auto toggle = buttonBuilder.makeButton(
			row, "Toggle",
			[target = card.get()]() {
				target->setDisabled(!target->isDisabled());
				logger(target->isDisabled() ? "Card disabled: on"
											: "Card disabled: off")();
			},
			entities::Button::Color::Tonal, entities::Button::Shape::Round,
			entities::Button::Size::Small, false);
		endRow(row, "Disabled", { card, toggle });
	}

	endPageWithBack("Containers", [this]() {
		goToScene<gallery::ContainersPage>();
	});
}
```

- **By tap**: **Home** -> **Widget gallery** -> **Containers** -> **Card
  page**. The family page shows the same three cards plus the **Card page**
  button in the Card row.
- **By name**: `GETTING_STARTED_WIDGET=card ./build/bin/getting_started`.
  To check the page without closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=card ./build/bin/getting_started`.
- **Interactions**:
  - **Variant** row: a click on **Elevated** prints
    `[gallery] Elevated card pressed`; **Filled** and **Outlined** have no
    press handler and print nothing.
  - **Sections** row: a click on the panel prints `[gallery] Card pressed`;
    **Share** prints `[gallery] Card action: share` and **Open** prints
    `[gallery] Card action: open`, without pressing the card.
  - **Options** row: a click on the card prints
    `[gallery] Options card pressed`.
  - **Disabled** row: the card starts disabled, so a click prints nothing.
    **Toggle** prints `[gallery] Card disabled: off` and enables the card; a
    click on the card then prints `[gallery] Disabled card pressed`. A
    second **Toggle** prints `[gallery] Card disabled: on` and the card
    ignores clicks again.
  - **Containers** returns to the family page and **Home** to the start
    scene; neither prints a `[gallery]` line.

## See also

- [guillaume `card.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/card.hpp)
- [guillaume `components/card.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/card.hpp)
- Family page:
  [`ContainersPage.cpp`](../../src/scenes/gallery/ContainersPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

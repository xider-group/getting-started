# Tooltip

A `Tooltip` is a small label that appears next to another entity while the
pointer or a hand hovers that entity. Use it to name an icon-only control or to
explain an action. Never put information that a person needs in order to use a
control into a tooltip: the label appears only on hover, so the anchor must
make sense without it.

## Minimal example

```cpp
// src/scenes/widgets/TooltipExamplePage.cpp (excerpt)
#include <guillaume/entities/tooltip.hpp>

// ...
auto plain = builder.makeTooltip(
	row, Tooltip::Variant::Plain, "A plain tooltip");
plain->setAnchor(anchor);
```

[`makeTooltip()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/tooltip.hpp#L221)
takes the entity that owns the tooltip, then the variant, the body text and an
optional title:

| Argument | Meaning |
| --- | --- |
| `parent` | The entity the tooltip is attached to, usually the row. It is **not** the anchor. |
| `variant` | `Tooltip::Variant::Plain` or `Tooltip::Variant::Rich`. |
| `text` | The body text. |
| `title` | The title of a `Rich` tooltip; `""` by default. |

The builder takes the component registry and the entity registry of the
parent, and resets after each call, so one builder can create several tooltips.
The tooltip is created hidden and does nothing until
[`setAnchor()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/tooltip.hpp#L293)
gives it an anchor. `Tooltip::create(...)` builds the same widget without
registering it in an entity registry; the caller owns it.

### Variants

[`Tooltip::Variant`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/tooltip.hpp#L63)
chooses the look and the content:

| Variant | Height | Content | Fill |
| --- | --- | --- | --- |
| `Plain` (the default) | 32 dp | one text | inverse surface color |
| `Rich` | 64 dp | a title above the body text | surface container color, elevated while shown |

The title uses the `TitleSmall` type role and is fixed when the tooltip is
created. `setVariant()` switches the variant at run time and restyles at once;
switching back to `Plain` takes the title out of the layout. `setText()`
replaces the body text, creating the text child on first use.

## The anchor

`setAnchor(anchor)` is what makes a tooltip work. It takes the entity whose
hover shows the tooltip and returns the tooltip for chaining:

- The anchor needs a `MouseHoverInteraction` or a `HandHoverInteraction`, and
  must be enabled, for its hover to be seen. A `Button` already has both.
- The tooltip stores the identifier of the anchor, not the entity: it does not
  keep the anchor alive.
- `setAnchor(nullptr)` detaches the tooltip, stops its timer and hides it.

The tooltip places itself; it does **not** join the layout. Do not pass it to
`endRow()` or `setEntities()` with the row's children. When shown, it is
centered horizontally on the anchor and placed just under it. It is placed
when it is shown, not every frame, so it does not follow an anchor that moves
while it is visible. Use `setViewport(width, height)` to give it an area to
stay inside: a tooltip that would cross the bottom edge then goes above the
anchor and is clamped to the area. Without a viewport it always stays under
the anchor.

`show()` shows the tooltip at once, without waiting for the enter delay, and
`hide()` hides it at once, without waiting for the leave delay. Pressing Escape
also hides it while it is the topmost visible overlay. There is no dismiss
callback.

## Delays and fixed width

From the moment `setAnchor()` is called, the tooltip shows itself once the
anchor has been hovered for the enter delay and hides itself once the anchor
has been left for the leave delay:

| Call | Default | Effect |
| --- | --- | --- |
| `setEnterDelay(seconds)` | 0.5 s (`Tooltip::DefaultEnterDelay`) | how long the anchor must be hovered before the tooltip shows |
| `setLeaveDelay(seconds)` | 1.5 s (`Tooltip::DefaultLeaveDelay`) | how long the tooltip stays after the anchor is left |

Both setters take seconds, return the tooltip for chaining and throw
`std::invalid_argument` when the value is negative. The tooltip's own
`components::Animation` counts the delays and starts when `setAnchor()` is
called.

The builder options configure a tooltip before it is built:

| Option | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | `Plain` or `Rich` | `Plain` |
| `withText(text)` | Body text | empty |
| `withTitle(title)` | Title shown by `Rich` | empty |
| `withFixedWidth(width)` | Fixed width in dp; the body wraps inside it | none, the width follows the content |
| `withPose(pose)` | Initial pose; a shown anchored tooltip replaces it | a default pose |

`makeTooltip()` overwrites the variant, text and title set before it, but
keeps the pose and the fixed width, so set `withFixedWidth()` before calling
it, as the example does.

## Accessibility

The tooltip is exposed as `Text` with a polite live region, and its body text
is also its accessible name. A tooltip is **not** a substitute for an
accessibility label: it appears only on hover, while an accessibility label
names the control itself. An icon-only `Button` still needs
`withAccessibilityLabel()`; see the
[Button page](button.md#options). Use the tooltip to add context, not to carry
the control's name or any instruction a person needs to act.

## In-app example

- Scene: `TooltipExamplePage` in
  [`src/scenes/widgets/TooltipExamplePage.cpp`](../../src/scenes/widgets/TooltipExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Feedback** -> **Tooltip page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=tooltip ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/TooltipExamplePage.cpp
void TooltipExamplePage::onEnter(void)
{
	using Button   = entities::Button;
	using Tooltip  = entities::Tooltip;
	auto &registry = getComponentRegistry();

	beginPage("Tooltip");

	// A plain tooltip and a rich tooltip, each anchored to a button.
	// The tooltip places itself under its anchor and is not added to
	// the row's children, so it does not join the layout.
	{
		auto row = beginRow();
		Button::Builder buttonBuilder(registry, *row);
		Tooltip::Builder builder(registry, *row);

		auto plainAnchor = buttonBuilder.makeButton(
			row, "Hover me", logger("Tooltip anchor clicked"),
			Button::Color::Outlined, Button::Shape::Round,
			Button::Size::Small, false);
		auto plain = builder.makeTooltip(row, Tooltip::Variant::Plain,
										 "A plain tooltip");
		plain->setAnchor(plainAnchor);

		auto richAnchor = buttonBuilder.makeButton(
			row, "Hover me too", logger("Rich tooltip anchor clicked"),
			Button::Color::Outlined, Button::Shape::Round,
			Button::Size::Small, false);
		auto rich = builder.makeTooltip(row, Tooltip::Variant::Rich,
										"A rich tooltip adds a title",
										"Rich tooltip");
		rich->setAnchor(richAnchor);

		endRow(row, "Plain and Rich", { plainAnchor, richAnchor });
	}

	// A fixed-width tooltip with the default delays. The buttons show
	// and hide it at once, and change the enter and leave delays.
	{
		auto row = beginRow();
		Button::Builder buttonBuilder(registry, *row);

		auto anchor = buttonBuilder.makeButton(
			row, "Hover slowly", logger("Slow anchor clicked"),
			Button::Color::Outlined, Button::Shape::Round,
			Button::Size::Small, false);
		Tooltip::Builder builder(registry, *row);
		auto tooltip = builder.withFixedWidth(180.0f).makeTooltip(
			row, Tooltip::Variant::Rich,
			"The body wraps inside the fixed width", "Fixed width");
		tooltip->setAnchor(anchor);

		Entities widgets { anchor };
		widgets.push_back(buttonBuilder.makeButton(
			row, "Show",
			[tooltip]() {
				tooltip->show();
				logger("Tooltip shown")();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));
		widgets.push_back(buttonBuilder.makeButton(
			row, "Hide",
			[tooltip]() {
				tooltip->hide();
				logger("Tooltip hidden")();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		auto enters = std::make_shared<std::vector<float>>(
			std::vector<float> { 0.0f, 0.5f, 1.0f, 2.0f });
		auto enterIndex = std::make_shared<std::size_t>(1);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Enter delay",
			[tooltip, enters, enterIndex]() {
				*enterIndex			= (*enterIndex + 1) % enters->size();
				const float seconds = (*enters)[*enterIndex];
				tooltip->setEnterDelay(seconds);
				logger("Tooltip enter delay: " + formatSeconds(seconds))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		auto leaves = std::make_shared<std::vector<float>>(
			std::vector<float> { 0.0f, 1.5f, 3.0f });
		auto leaveIndex = std::make_shared<std::size_t>(1);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Leave delay",
			[tooltip, leaves, leaveIndex]() {
				*leaveIndex			= (*leaveIndex + 1) % leaves->size();
				const float seconds = (*leaves)[*leaveIndex];
				tooltip->setLeaveDelay(seconds);
				logger("Tooltip leave delay: " + formatSeconds(seconds))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "Delays and width", widgets);
	}

	endPageWithBack("Feedback", [this]() {
		goToScene<gallery::FeedbackPage>();
	});
}
```

Hovering an anchor shows its tooltip; leaving it hides the tooltip after the
leave delay. Every click prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Hover me` | `[gallery] Tooltip anchor clicked` | nothing changes on click; hovering shows the plain tooltip `A plain tooltip` after the enter delay |
| `Hover me too` | `[gallery] Rich tooltip anchor clicked` | nothing changes on click; hovering shows the rich tooltip `Rich tooltip` with its title above the body text |
| `Hover slowly` | `[gallery] Slow anchor clicked` | nothing changes on click; hovering shows the fixed-width rich tooltip, its body wrapped at 180 dp |
| `Show` | `[gallery] Tooltip shown` | the fixed-width tooltip appears under `Hover slowly` at once, without waiting for the enter delay; the leave delay hides it again when the anchor is not hovered |
| `Hide` | `[gallery] Tooltip hidden` | the fixed-width tooltip disappears at once, without waiting for the leave delay |
| `Enter delay` | `[gallery] Tooltip enter delay: 1.0 s`, then `2.0 s`, `0.0 s` and `0.5 s` | the time `Hover slowly` must be hovered before the tooltip shows changes; it starts at the default 0.5 s |
| `Leave delay` | `[gallery] Tooltip leave delay: 3.0 s`, then `0.0 s` and `1.5 s` | the time the tooltip stays after `Hover slowly` is left changes; it starts at the default 1.5 s |
| `Feedback` | nothing | returns to the family page; `Home` returns to the start-up scene |

The two tooltips of the first row are not in the row's children: the row lays
out only the two buttons, and each tooltip places itself under its anchor.

## See also

- [guillaume `tooltip.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/tooltip.hpp):
  the widget, the builder and the setters.
- [guillaume `components/tooltip.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/tooltip.hpp):
  `Variant`, the delays and the running state.
- [guillaume `systems/tooltip.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/tooltip.hpp):
  the placement, the hover delays and the styling rules.
- Family page: [`FeedbackPage`](../../src/scenes/gallery/FeedbackPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

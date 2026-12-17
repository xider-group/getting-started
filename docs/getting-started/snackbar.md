# Snackbar

A `Snackbar` is a short message bar that hides itself after a few seconds,
optionally with an action such as "Undo". Use it for a transient confirmation
or undo affordance, not as a persistent status line: the bar dismisses itself
when its duration elapses, when the user presses Escape, or after the action
is pressed. A message that must stay on screen belongs in a `Text` or another
widget.

## Minimal example

```cpp
// src/scenes/widgets/SnackbarExamplePage.cpp (excerpt)
#include <guillaume/entities/snackbar.hpp>

// ...
Snackbar::Builder builder(registry, *row);
auto snackbar = builder.makeSnackbar(
	row, Snackbar::Variant::WithAction, "Message sent", "Undo");
snackbar->setOnAction(logger("Snackbar action"));
snackbar->setOnDismiss(logger("Snackbar dismissed"));
snackbar->setVisible(false);
```

[`makeSnackbar()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/snackbar.hpp#L255)
takes the entity that owns the snackbar, the variant, the message and the
action label:

| Argument | Meaning |
| --- | --- |
| `parent` | The entity the snackbar is attached to, usually a row. |
| `variant` | `Snackbar::Variant::SingleLine`, `MultiLine` or `WithAction`. |
| `message` | The text shown in the bar; also its accessible name. |
| `action` | The label of the action, used by `WithAction` only. The default is empty, which builds no action. |

The builder takes the component registry and the entity registry of the
parent. It returns to its defaults after each call, so one builder can create
several snackbars in a row. `Snackbar::create(registry, config, variant,
message, action)` builds the same widget without registering it in an entity
registry; the caller owns it.

### Variants

`Snackbar::Variant` chooses the height of the bar and whether it has an action
label:

| Variant | Height | Content |
| --- | --- | --- |
| `SingleLine` (the default) | 48 dp | a message |
| `MultiLine` | 68 dp | a longer message |
| `WithAction` | 48 dp | a message followed by the action label |

Only `WithAction` builds the action label: the `action` argument is ignored
by the other two variants. The action label is fixed at creation; the message
can be changed later with `setMessage()`.

### Lifecycle

A snackbar is shown as soon as it is created unless it is hidden with
`setVisible(false)` (or the builder was given `withVisible(false)`). The
sample creates it hidden and shows it from a button:

| Call | Effect |
| --- | --- |
| `setVisible(false)` / `hide()` | Hides the bar without calling the dismiss handler. A hidden snackbar keeps its place in its parent's layout and is painted transparent. |
| `show()` / `setVisible(true)` | Shows the bar; showing a hidden snackbar restarts its auto-dismiss countdown. |
| `setDuration(seconds)` | Sets how long the bar stays shown, in seconds. `0` never dismisses itself. It does not restart a running countdown. Throws `std::invalid_argument` when `seconds` is negative. |
| `setOnAction(handler)` | Sets the handler called when the user presses the action label. The bar then hides and calls the dismiss handler. An empty handler removes it. |
| `setOnDismiss(handler)` | Sets the handler called when the snackbar dismisses itself: after its duration, on Escape, or after the action is pressed. `hide()` and `setVisible(false)` do not call it. An empty handler removes it. |
| `pressAction()` | Activates the action as a press on its label would: calls the action handler, hides the bar and calls the dismiss handler. Does nothing while hidden. |
| `setMessage(message)` | Replaces the message text. Creates the message child on first use and restyles at once. |
| `setVariant(variant)` | Changes the variant and restyles at once. |
| `isVisible()` | Returns whether the bar is shown. |
| `getVariant()`, `getMessage()`, `getDuration()` | Return the current state. |

The setters return the snackbar, so they chain. Showing and hiding use the
overlay helpers: the snackbar writes its visibility to its `components::Overlay`
and `systems::Overlay` opens or closes it and counts down its duration.

### Duration constants

`Snackbar` has three duration constants, in seconds:

| Constant | Value | Use |
| --- | --- | --- |
| `Snackbar::DurationShort` | 4 s | a brief confirmation |
| `Snackbar::DurationMedium` | 7 s | the default |
| `Snackbar::DurationLong` | 10 s | a message that needs more time to read |

Pass one to `withDuration()` when creating the snackbar or to
`setDuration()` after creation.

### Builder options

Each `with...()` method returns the builder, so they chain, and
`makeSnackbar()` builds and attaches the snackbar. `makeSnackbar()` overrides
`withVariant()`, `withMessage()` and `withAction()` with its own arguments;
the other options are kept.

| Call | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | `SingleLine`, `MultiLine` or `WithAction` | `SingleLine` |
| `withMessage(message)` | The message text | empty, which builds no message child |
| `withAction(action)` | The action label, used by `WithAction` only | empty, which builds no action |
| `withVisible(visible)` | Whether the bar is shown once built | `true` |
| `withDuration(seconds)` | Display time in seconds; `0` never dismisses | `DurationMedium` (7 s) |
| `withOnDismiss(handler)` | Dismiss handler | none |
| `withOnAction(handler)` | Action handler | none |
| `withPose(pose)` | Pose of the bar | a default pose |

Inside a row the layout system writes the position of each child, so the pose
set with `withPose()` is replaced by the row's layout. The bar is built 344 dp
wide, and `systems::Snackbar` rewrites its layout settings, height, color,
corner radius and elevation every frame: change the snackbar through its
setters, not by writing those components.

## In-app example

- Scene: `SnackbarExamplePage` in
  [`src/scenes/widgets/SnackbarExamplePage.cpp`](../../src/scenes/widgets/SnackbarExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Feedback** -> **Snackbar page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=snackbar ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/SnackbarExamplePage.cpp
void SnackbarExamplePage::onEnter(void)
	{
		using Snackbar = entities::Snackbar;
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("Snackbar");

		// SingleLine: a message in a 48 dp high bar. The bar is created
		// hidden and show() starts its countdown.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::SingleLine, "Draft saved");
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			auto *snackbarPointer = snackbar.get();
			gallery::Entities widgets {
				buttonBuilder.makeButton(
					row, "Show SingleLine",
					[snackbarPointer]() {
						snackbarPointer->show();
						gallery::logger("Snackbar shown: SingleLine")();
					},
					Button::Color::Tonal, Button::Shape::Round,
					Button::Size::Small, false),
				snackbar
			};
			endRow(row, "SingleLine", widgets);
		}

		// MultiLine: a longer message in a 68 dp high bar.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::MultiLine,
				"No connection. Changes will sync when you are back online.");
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			auto *snackbarPointer = snackbar.get();
			gallery::Entities widgets {
				buttonBuilder.makeButton(
					row, "Show MultiLine",
					[snackbarPointer]() {
						snackbarPointer->show();
						gallery::logger("Snackbar shown: MultiLine")();
					},
					Button::Color::Tonal, Button::Shape::Round,
					Button::Size::Small, false),
				snackbar
			};
			endRow(row, "MultiLine", widgets);
		}

		// WithAction: a message followed by the action label. Pressing the
		// action logs, hides the bar and logs the dismissal.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::WithAction, "Message sent", "Undo");
			snackbar->setOnAction(logger("Snackbar action"));
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			auto *snackbarPointer = snackbar.get();
			gallery::Entities widgets {
				buttonBuilder.makeButton(
					row, "Show WithAction",
					[snackbarPointer]() {
						snackbarPointer->show();
						gallery::logger("Snackbar shown: WithAction")();
					},
					Button::Color::Tonal, Button::Shape::Round,
					Button::Size::Small, false),
				snackbar
			};
			endRow(row, "WithAction", widgets);
		}

		// setDuration(): DurationShort (4 s), DurationMedium (7 s, the
		// default) and DurationLong (10 s). setVisible(false) hides the bar
		// without calling setOnDismiss(); show() restarts the countdown.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::SingleLine, "Draft saved");
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets;

			widgets.push_back(buttonBuilder.makeButton(
				row, "Short (4 s)",
				[snackbar]() {
					snackbar->setDuration(Snackbar::DurationShort);
					gallery::logger("Snackbar duration: 4 s")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Medium (7 s)",
				[snackbar]() {
					snackbar->setDuration(Snackbar::DurationMedium);
					gallery::logger("Snackbar duration: 7 s")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Long (10 s)",
				[snackbar]() {
					snackbar->setDuration(Snackbar::DurationLong);
					gallery::logger("Snackbar duration: 10 s")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Show",
				[snackbar]() {
					snackbar->show();
					gallery::logger("Snackbar shown: Duration")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Hide",
				[snackbar]() {
					snackbar->setVisible(false);
					gallery::logger("Snackbar hidden")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(snackbar);
			endRow(row, "setDuration, show, setVisible", widgets);
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}
```

The three variant rows each build their snackbar hidden with
`setVisible(false)` and show it from a button with `show()`. The last row
keeps one snackbar hidden and offers the duration constants and the hide and
show controls.

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Show SingleLine` | `[gallery] Snackbar shown: SingleLine`, then `[gallery] Snackbar dismissed` after 7 s | A 48 dp high bar shows `Draft saved`, then hides itself. |
| `Show MultiLine` | `[gallery] Snackbar shown: MultiLine`, then `[gallery] Snackbar dismissed` after 7 s | A 68 dp high bar shows the two-line message, then hides itself. |
| `Show WithAction` | `[gallery] Snackbar shown: WithAction`; pressing `Undo` prints `[gallery] Snackbar action` then `[gallery] Snackbar dismissed` | A 48 dp high bar shows `Message sent` and the `Undo` action. Pressing `Undo`, pressing Escape or waiting 7 s dismisses it. |
| `Short (4 s)` | `[gallery] Snackbar duration: 4 s` | The duration row's bar will count down for 4 s the next time it is shown. |
| `Medium (7 s)` | `[gallery] Snackbar duration: 7 s` | The duration row's bar will count down for 7 s the next time it is shown. |
| `Long (10 s)` | `[gallery] Snackbar duration: 10 s` | The duration row's bar will count down for 10 s the next time it is shown. |
| `Show` | `[gallery] Snackbar shown: Duration`, then `[gallery] Snackbar dismissed` when the countdown ends | The duration row's bar shows `Draft saved` and hides itself after its duration. |
| `Hide` | `[gallery] Snackbar hidden` | The duration row's bar hides at once. There is no `Snackbar dismissed` line: `setVisible(false)` does not call the dismiss handler. |
| `Feedback page` | nothing | Returns to the family page; `Home` returns to the start-up scene. |

## See also

- [guillaume `snackbar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/snackbar.hpp):
  the widget, the builder, the setters and the duration constants.
- [guillaume `components/snackbar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/snackbar.hpp):
  `Variant` and the state of the snackbar.
- [guillaume `systems/snackbar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/snackbar.hpp):
  the styling and dismissal rules.
- [guillaume `overlay_helpers.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/overlay_helpers.hpp):
  the helpers that show and hide an overlay widget.
- Family page: [`FeedbackPage`](../../src/scenes/gallery/FeedbackPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

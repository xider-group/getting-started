# Dialog

A `Dialog` is a modal panel shown above the rest of the interface, with a
title, a message and a row of action buttons. Use it to ask for a decision,
confirm a destructive action or show a short message that needs an answer.

## What a Dialog is

[`Dialog`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/dialog.hpp)
is a `SurfaceBase` whose state lives in
[`components::Dialog`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/dialog.hpp)
(variant, title, message, actions, icon and child identifiers) and
`components::Overlay` (visibility and the dismiss handler). Every frame
[`systems::Dialog`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/dialog.hpp)
styles the panel, stacks the icon, title, message and action row, and shows or
hides the backdrop.

The dialog is the entity registry of its children: it builds and owns the
backdrop, the optional icon, the title, the message and the action row, and
destroys them with itself.

## Variants

`Variant` is `guillaume::entities::Dialog::Variant`:

| Variant | Look |
| --- | --- |
| `Alert` | The default look: a 320 dp wide panel with rounded corners. |
| `Simple` | An alias of `Alert`; the same default look. |
| `Confirmation` | Same look as `Alert`, and shows the `"info"` icon when no icon is set. |
| `FullScreen` | A 640 dp high panel, square corners, no backdrop. A click outside does not dismiss it. |

## Creating a dialog

[`Dialog::Builder`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/dialog.hpp)
takes the component registry and the entity registry that owns the dialog
(the row or view it is attached to). `makeDialog()` builds the dialog, its
children and registers it under the parent:

| `makeDialog()` argument | Meaning |
| --- | --- |
| `parent` | The entity the dialog is attached to, usually the row. |
| `variant` | `Alert`, `Simple`, `Confirmation` or `FullScreen`. |
| `title` | Title text; an empty title builds no title child. |
| `message` | Message text; an empty message builds no message child. |
| `actions` | Labels of extra actions without a press handler; optional. |

`makeDialog()` returns the dialog hidden. The arguments replace the variant,
title and message set before, and the action labels are appended to the
actions already added with `addAction()`. The icon and the dismiss handler set
before are kept. The builder resets to its defaults after the call, so one
builder can build several dialogs in a row.

`addAction(label, onPress)` appends an action, shown as a text button at the
end of the action row. The handler is optional and may be empty. Pressing an
action button calls its handler only: the dialog stays open until the handler
or other code hides it. An action with an empty label gets no button.

`Dialog::create(registry, config, variant, title, message, actions, icon,
onDismiss)` builds the same widget without registering it in an entity
registry; the caller owns it.

### Builder options

Each `with...()` method returns the builder, so they chain. Use
`registerEntity(parent)` to build a dialog from the options; `makeDialog()`
is the shortcut that takes the variant, title, message and action labels as
arguments.

| Call | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | `Alert`, `Simple`, `Confirmation` or `FullScreen` | `Alert` |
| `withTitle(title)` | the title shown above the message | empty |
| `withMessage(message)` | the message shown under the title | empty |
| `withIcon(iconGlyph)` | the glyph shown above the title | empty; a `Confirmation` dialog then shows `"info"` |
| `withOnDismiss(onDismiss)` | the handler called when the dialog is dismissed | none |
| `withPose(pose)` | the pose of the panel | a default pose |
| `addAction(label, onPress)` | appends an action with its handler | no action |

The pose is kept: `systems::Dialog` never writes the panel's `Transform` and
nothing centres the dialog. A dialog that should be centred needs an explicit
placement step. The panel's layout, width, color, corner radius and elevation
are rewritten every frame, so values set with the `SurfaceBase` setters do not
last.

## Lifecycle

- A dialog is **created hidden**. `show()` (or `open()`) shows the dialog and,
  except for `FullScreen`, its backdrop. `hide()` (or `close()`) hides both
  without calling the dismiss handler. `isVisible()` / `isOpen()` report the
  current state.
- `setOnDismiss(handler)` sets the handler called when the dialog is dismissed.
  `dismiss()` hides the dialog and calls the handler; it does nothing while
  the dialog is hidden.
- `systems::Overlay` dismisses the topmost visible overlay on Escape or on a
  click outside it. A `FullScreen` dialog ignores outside clicks.
- In the sample, each dialog is opened from a button whose click handler calls
  `show()`.

`setVariant()`, `setTitle()` and `setMessage()` change a dialog after
creation; the title and message setters build the missing child when needed.
The actions are fixed at creation: build them with `addAction()` or pass their
labels to `makeDialog()`.

## The backdrop

A dialog builds its own backdrop child and shows it while the dialog is
visible, except for the `FullScreen` variant. Do not create a backdrop
yourself: the dialog owns it, sizes it from the panel and destroys it. The
backdrop follows the pose and size of the panel;
`getBackdropIdentifier()` returns its identifier.

## Minimal example

```cpp
// src/scenes/widgets/DialogExamplePage.cpp (excerpt)
#include <guillaume/entities/dialog.hpp>

// ...
Dialog::Builder builder(registry, *row);
auto dialog =
    builder.withOnDismiss(logger("Dialog dismissed"))
        .addAction("Cancel", logger("Dialog action: Cancel"))
        .addAction("Discard", logger("Dialog action: Discard"))
        .makeDialog(row, Dialog::Variant::Alert, "Discard draft?",
                    "This cannot be undone.");
dialog->show();
```

The same call with the action labels passed to `makeDialog()` instead of
`addAction()` is the one in the feedback page:

```cpp
// src/scenes/gallery/FeedbackPage.cpp (excerpt)
auto dialog = dialogBuilder.makeDialog(
    row, entities::Dialog::Variant::Alert, "Discard draft?",
    "This cannot be undone.", { "Cancel", "Discard" });
dialog->setOnDismiss(logger("Dialog dismissed"));
```

## In-app example

- Scene: `DialogExamplePage` in
  [`src/scenes/widgets/DialogExamplePage.cpp`](../../src/scenes/widgets/DialogExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Feedback** -> **Dialog page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=dialog ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/DialogExamplePage.cpp
void DialogExamplePage::onEnter(void)
	{
		using Button   = entities::Button;
		using Dialog   = entities::Dialog;
		auto &registry = getComponentRegistry();

		beginPage("Dialog");

		// Alert: makeDialog() takes the variant, title and message, and
		// addAction() appends a labelled button with a handler.
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Cancel", logger("Dialog action: Cancel"))
					.addAction("Discard", logger("Dialog action: Discard"))
					.makeDialog(row, Dialog::Variant::Alert, "Discard draft?",
								"This cannot be undone.");
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "Alert",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "Alert", { open });
		}

		// Simple: the with...() chain and addAction() with handlers, built
		// by registerEntity().
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withVariant(Dialog::Variant::Simple)
					.withTitle("Save changes?")
					.withMessage("Your draft is kept on this device.")
					.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Cancel", logger("Dialog action: Cancel"))
					.addAction("Save", logger("Dialog action: Save"))
					.registerEntity(row);
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "Simple",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "Simple", { open });
		}

		// Confirmation: shows the "info" icon unless withIcon() sets
		// another glyph.
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withVariant(Dialog::Variant::Confirmation)
					.withIcon("delete")
					.withTitle("Delete 3 items?")
					.withMessage("This cannot be undone.")
					.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Cancel", logger("Dialog action: Cancel"))
					.addAction("Delete", logger("Dialog action: Delete"))
					.registerEntity(row);
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "Confirmation",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "Confirmation", { open });
		}

		// FullScreen: the full-height panel without a backdrop. The pose is
		// kept because systems::Dialog never writes it.
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withVariant(Dialog::Variant::FullScreen)
					.withTitle("New message")
					.withMessage("A full screen dialog has no backdrop.")
					.withPose(utility::graphic::PoseF())
					.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Close", logger("Dialog action: Close"))
					.registerEntity(row);
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "FullScreen",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "FullScreen", { open });
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Alert` | nothing | Opens the `Alert` dialog with the title, message and two actions. |
| `Cancel` / `Discard` in `Alert` | `[gallery] Dialog action: Cancel` / `[gallery] Dialog action: Discard` | Calls the action handler; the dialog stays open. |
| `Simple` | nothing | Opens the `Simple` dialog built by the `with...()` chain. |
| `Cancel` / `Save` in `Simple` | `[gallery] Dialog action: Cancel` / `[gallery] Dialog action: Save` | Calls the action handler; the dialog stays open. |
| `Confirmation` | nothing | Opens the `Confirmation` dialog with the `"delete"` icon and two actions. |
| `Cancel` / `Delete` in `Confirmation` | `[gallery] Dialog action: Cancel` / `[gallery] Dialog action: Delete` | Calls the action handler; the dialog stays open. |
| `FullScreen` | nothing | Opens the `FullScreen` dialog with the title, message and one action, without a backdrop. |
| `Close` in `FullScreen` | `[gallery] Dialog action: Close` | Calls the action handler; the dialog stays open. |
| Escape or a click outside a dialog | `[gallery] Dialog dismissed` | Closes the dialog and runs its dismiss handler; a `FullScreen` dialog ignores the outside click. |
| `Feedback page` | nothing | Returns to the family page; `Home` returns to the start-up scene. |

## See also

- [guillaume `dialog.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/dialog.hpp):
  the widget, the builder, the setters and the `Variant` enum.
- [guillaume `components/dialog.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/dialog.hpp):
  the dialog state and `Variant`.
- [guillaume `systems/dialog.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/dialog.hpp):
  styling, child stacking, the backdrop and dismissal.
- [guillaume `backdrop.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/backdrop.hpp):
  the child that dims the content behind the dialog.
- Family page: [`FeedbackPage`](../../src/scenes/gallery/FeedbackPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

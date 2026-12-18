# Menu

A `Menu` is a pop-up column of pressable items that opens next to an anchor
widget. Use it for a dropdown triggered by a button, for a context menu, or
anywhere a short list of actions should appear on demand without taking space
in the layout.

## What a Menu is

[`Menu`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/menu.hpp)
is an overlay: it is created closed and shows only when `show()` or `open()` is
called. Its state lives in
[`components::Menu`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/menu.hpp)
(variant, mode, items, row identifiers and anchor) and in `components::Overlay`
(whether it is visible and its dismiss handler). Every frame
[`systems::Menu`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/menu.hpp)
sizes the menu and its rows, styles them, and moves the menu next to its
anchor. The menu's layout, colors, corners, elevation and overlay flags are
overwritten from its components every frame: change the menu through its
setters, not by writing those components.

Each item is backed by a private row entity: a bare layout surface that is not
an `entities::View`. Row entities are an implementation detail; configure and
inspect items through the item API.

### Variants

`Menu::Variant` records how the application opens the menu:

| Variant | Meaning |
| --- | --- |
| `Dropdown` (default) | Opened by clicking a trigger such as a button. |
| `Context` | Opened for a specific target, such as the item under the pointer. |
| `Cascading` | Reserved for submenus; not implemented. |

The three variants look and behave the same: `systems::Menu` stores the
variant but does not read it. Choose the variant that describes the intent of
the scene; the builder's `withVariant()` and `makeMenu()` write it.

### Mode

`Menu::Mode` chooses how the surface stands out from what is behind it:

| Mode | Surface |
| --- | --- |
| `Elevated` (default) | Level-2 shadow and the elevated surface tint. |
| `Flat` | No shadow, with the `SurfaceContainer` color. |

Change the mode after creation with `setMode()`. It restyles the menu at once.

### AnchorPosition

`Menu::AnchorPosition` chooses on which side of the anchor the menu opens:

| Position | Placement |
| --- | --- |
| `Bottom` (default) | 4 dp below the anchor, left edges aligned. |
| `Top` | 4 dp above the anchor, left edges aligned. |

Change it with `setAnchorPosition()`. The menu moves at once.

## Menu::Item

`Menu::Item` describes one row of the menu:

| Field | Meaning | Default |
| --- | --- | --- |
| `label` | Text drawn in the row. | empty |
| `leadingIcon` | Material Symbols name of the icon before the label; empty for none. | empty |
| `trailingIcon` | Material Symbols name of the icon after the label; empty for none. | empty |
| `onPress` | Handler called when the user presses the row. | empty |
| `disabled` | True when the row ignores presses and is drawn disabled. | `false` |
| `dense` | True for a 32 dp high row instead of the regular 48 dp row. | `false` |

The menu is as wide as its widest row, kept between `Menu::MinWidth` (112 dp)
and `Menu::MaxWidth` (280 dp). Pressing an item calls its `onPress` handler and
leaves the menu open; close it from the handler with `close()` or `dismiss()`
when the action should close the menu.

## Creating a menu

[`Menu::Builder`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/menu.hpp#L147)
takes the component registry and the entity registry that owns the menu, usually
the row it sits in. There are two ways to build a menu.

`makeMenu(parent, variant, items)` is the shortcut: it takes the variant and
the items, builds and registers the menu under `parent`, and resets the
builder:

```cpp
Menu::Builder builder(registry, *row);
auto menu = builder.makeMenu(
	row, Menu::Variant::Dropdown, { cut, copy, paste });
```

The builder can also be configured one option at a time, then built with
`registerEntity(parent)`:

| Call | Effect |
| --- | --- |
| `withVariant(variant)` | Choose `Dropdown`, `Context` or `Cascading`. Default: `Dropdown`. |
| `withPose(pose)` | Set the pose of the menu while it has no anchor. Default: a default-constructed pose. |
| `addItem(label, leadingIcon)` | Append an enabled item without a press handler. |
| `addItem(item)` | Append an item described in full, including its handler and flags. |
| `registerEntity(parent)` | Build the menu, attach it to `parent`, register it and reset the builder. |

`makeMenu()` takes its variant and items as arguments and appends them after
the items already added with `addItem()`. A builder resets after every
`registerEntity()` (and therefore after every `makeMenu()`), so one builder can
create several menus in a row. `Menu::create(registry, config, variant, items)`
builds the same widget without registering it in an entity registry; the
caller owns it.

## The anchor and showing the menu

A menu is closed at creation. `show()` positions the menu next to its anchor
and makes it visible:

```cpp
auto menu = builder.makeMenu(
	row, Menu::Variant::Dropdown, { cut, copy, paste });
menu->setAnchor(trigger->getIdentifier());
auto *menuPointer = menu.get();
trigger->setOnClick([menuPointer]() {
	menuPointer->show();
});
```

`setAnchor()` takes the identifier of the anchor entity. While the anchor has
a `Transform` and a `Bound`, `systems::Menu` aligns the menu's left edge with
the anchor and places it 4 dp below or above it. Passing
`ecs::Entity::InvalidIdentifier` removes the anchor; the menu then keeps its
current pose, which is where `withPose()` matters. Without an anchor at
creation, a menu with no `withPose()` call uses the default pose. `open()` is
the same as `show()`.

The sample wires the anchor's click handler to `show()`. The anchor does not
toggle the menu: a second click on the trigger calls `show()` again. The menu
is never modal and closes on Escape or on a click outside. Pressing an item
does not close it; the item's handler decides.

## Changing a menu after creation

The setters return the menu, so they chain, and each one restyles or rebuilds
at once:

| Call | Effect |
| --- | --- |
| `setVariant(variant)` / `getVariant()` | Change or read the stored variant. The look and behavior do not change. Existing row identifiers stay valid. |
| `setMode(mode)` / `getMode()` | Switch between `Elevated` and `Flat` and restyle at once. |
| `setItems(items)` | Replace every item: remove every row, build new rows and restyle at once. Row identifiers returned earlier by `getItemIdentifier()` become invalid. |
| `getItemCount()` | Number of items in the menu. |
| `getItemIdentifier(index)` | Identifier of the row entity for an item, or `ecs::Entity::InvalidIdentifier` when the index is out of range. |
| `setItemDisabled(index, disabled)` | Enable or disable one item and restyle at once. A disabled item ignores presses. Out-of-range indices are ignored. |
| `setAnchor(identifier)` / `getAnchor()` | Set or read the anchor entity. |
| `setAnchorPosition(position)` / `getAnchorPosition()` | Choose or read `Bottom` or `Top`; the menu moves at once. |
| `setOnDismiss(handler)` | Set the handler called when the menu is dismissed. |
| `dismiss()` | Close the menu as the user would: hide it, then call the dismiss handler. Does nothing when already closed. |
| `open()` / `show()` | Show the menu; `show()` moves it next to its anchor first. |
| `close()` / `hide()` | Hide the menu without calling the dismiss handler. |
| `isOpen()` / `isVisible()` | Whether the menu is shown. |

`setOnDismiss()` stores the handler in the menu's `components::Overlay`.
`dismiss()` and Escape call it; `close()` and `hide()` do not. The overlay
helpers `entities::setOverlayVisible()` and `entities::isOverlayVisible()` in
[`overlay_helpers.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/overlay_helpers.hpp)
read and write the same `visible` flag.

## Menu or FloatingActionButtonMenu?

A `Menu` is a pop-up list of items anchored to another widget, such as a
button. The trigger belongs to the scene, the menu is a separate entity, and
the scene positions it with `setAnchor()`.

A [`FloatingActionButtonMenu`](floating-action-button-menu.md) is a standalone
speed dial: its trigger belongs to the menu, is part of the layout, and is the
only button visible until the user opens it. Use a `Menu` for a list of
commands opened from a button or another control; use a
`FloatingActionButtonMenu` for a compact group of actions that opens above a
floating button.

## Minimal example

This is an excerpt from `onEnter()` of the scene that this page documents,
copied from `src/scenes/widgets/MenuExamplePage.cpp`:

```cpp
// src/scenes/widgets/MenuExamplePage.cpp (excerpt)
			Menu::Item cut;
			cut.label		= "Cut";
			cut.leadingIcon = "content_cut";
			cut.onPress		= logger("Menu: cut");
			Menu::Item copy;
			copy.label		 = "Copy";
			copy.leadingIcon = "content_copy";
			copy.onPress	 = logger("Menu: copy");
			Menu::Item paste;
			paste.label		  = "Paste (disabled)";
			paste.leadingIcon = "content_paste";
			paste.disabled	  = true;

			Menu::Builder builder(registry, *row);
			auto menu = builder.makeMenu(row, Menu::Variant::Dropdown,
										 { cut, copy, paste });
			menu->setAnchor(trigger->getIdentifier());
			menu->setOnDismiss(logger("Menu dismissed"));
			auto *menuPointer = menu.get();
			trigger->setOnClick([menuPointer]() {
				menuPointer->show();
			});
```

The scene builds a dropdown anchored to a button, a context menu with a
trailing icon and a dense row, and a menu whose mode, anchor position, item
disabled state and items are changed by buttons. Each row calls `beginRow()`,
creates its widgets with the row as their parent, and passes them to
`endRow()`.

## In-app example

- Scene: `MenuExamplePage` in
  [`src/scenes/widgets/MenuExamplePage.cpp`](../../src/scenes/widgets/MenuExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Feedback** -> **Menu page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=menu ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/MenuExamplePage.cpp
	void MenuExamplePage::onEnter(void)
	{
		using Button   = entities::Button;
		using Menu	   = entities::Menu;
		auto &registry = getComponentRegistry();

		beginPage("Menu");

		// A dropdown anchored to a button: pressing an item prints its
		// message and leaves the menu open; the disabled item ignores
		// presses. Dismissing it prints "Menu dismissed".
		{
			auto row = beginRow();
			Button::Builder buttonBuilder(registry, *row);
			auto trigger = buttonBuilder.makeButton(
				row, "Menu", {}, Button::Color::Tonal, Button::Shape::Round,
				Button::Size::Small, false);

			Menu::Item cut;
			cut.label		= "Cut";
			cut.leadingIcon = "content_cut";
			cut.onPress		= logger("Menu: cut");
			Menu::Item copy;
			copy.label		 = "Copy";
			copy.leadingIcon = "content_copy";
			copy.onPress	 = logger("Menu: copy");
			Menu::Item paste;
			paste.label		  = "Paste (disabled)";
			paste.leadingIcon = "content_paste";
			paste.disabled	  = true;

			Menu::Builder builder(registry, *row);
			auto menu = builder.makeMenu(row, Menu::Variant::Dropdown,
										 { cut, copy, paste });
			menu->setAnchor(trigger->getIdentifier());
			menu->setOnDismiss(logger("Menu dismissed"));
			auto *menuPointer = menu.get();
			trigger->setOnClick([menuPointer]() {
				menuPointer->show();
			});

			endRow(row, "Dropdown", { trigger });
		}

		// A context menu built with withVariant() and addItem(): a trailing
		// icon and a dense row. The trigger opens it like the dropdown.
		{
			auto row = beginRow();
			Button::Builder buttonBuilder(registry, *row);
			auto trigger = buttonBuilder.makeButton(
				row, "Context", {}, Button::Color::Outlined,
				Button::Shape::Round, Button::Size::Small, false);

			Menu::Item rename;
			rename.label		= "Rename";
			rename.leadingIcon	= "edit";
			rename.trailingIcon = "chevron_right";
			rename.onPress		= logger("Menu: rename");
			rename.dense		= true;
			Menu::Item share;
			share.label		   = "Share";
			share.leadingIcon  = "send";
			share.trailingIcon = "arrow_forward";
			share.onPress	   = logger("Menu: share");

			Menu::Builder builder(registry, *row);
			auto menu = builder.withVariant(Menu::Variant::Context)
							.withPose(utility::graphic::PoseF())
							.addItem(rename)
							.addItem(share)
							.registerEntity(row);
			menu->setAnchor(trigger->getIdentifier());
			menu->setOnDismiss(logger("Menu dismissed"));
			auto *menuPointer = menu.get();
			trigger->setOnClick([menuPointer]() {
				menuPointer->show();
			});

			endRow(row, "Context", { trigger });
		}

		// One menu changed after creation: setMode(), setAnchorPosition(),
		// setItemDisabled() and setItems().
		{
			auto row = beginRow();
			Button::Builder buttonBuilder(registry, *row);
			auto trigger = buttonBuilder.makeButton(
				row, "Actions", {}, Button::Color::Filled, Button::Shape::Round,
				Button::Size::Small, false);

			Menu::Item open;
			open.label	 = "Open";
			open.onPress = logger("Menu: open");
			Menu::Item archive;
			archive.label		= "Archive";
			archive.leadingIcon = "archive";
			archive.onPress		= logger("Menu: archive");

			Menu::Builder builder(registry, *row);
			auto menu = builder.makeMenu(row, Menu::Variant::Dropdown,
										 { open, archive });
			menu->setAnchor(trigger->getIdentifier());
			menu->setOnDismiss(logger("Menu dismissed"));
			auto *menuPointer = menu.get();
			trigger->setOnClick([menuPointer]() {
				menuPointer->show();
			});

			auto itemDisabled  = std::make_shared<bool>(false);
			auto itemsReplaced = std::make_shared<bool>(false);

			Entities widgets { trigger };

			widgets.push_back(buttonBuilder.makeButton(
				row, "Mode",
				[menuPointer]() {
					const bool flat =
						menuPointer->getMode() == Menu::Mode::Flat;
					menuPointer->setMode(flat ? Menu::Mode::Elevated
											  : Menu::Mode::Flat);
					logger(flat ? "Menu mode: Elevated" : "Menu mode: Flat")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			widgets.push_back(buttonBuilder.makeButton(
				row, "Anchor",
				[menuPointer]() {
					const bool top = menuPointer->getAnchorPosition()
						== Menu::AnchorPosition::Top;
					menuPointer->setAnchorPosition(
						top ? Menu::AnchorPosition::Bottom
							: Menu::AnchorPosition::Top);
					logger(top ? "Menu anchor: Bottom" : "Menu anchor: Top")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			widgets.push_back(buttonBuilder.makeButton(
				row, "Item",
				[menuPointer, itemDisabled]() {
					*itemDisabled = !*itemDisabled;
					menuPointer->setItemDisabled(1, *itemDisabled);
					logger (*itemDisabled ? "Menu item disabled: true"
										  : "Menu item disabled: false")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			widgets.push_back(buttonBuilder.makeButton(
				row, "Items",
				[menuPointer, itemDisabled, itemsReplaced]() {
					*itemsReplaced = !*itemsReplaced;
					*itemDisabled  = false;
					if (*itemsReplaced) {
						Menu::Item added;
						added.label	  = "New";
						added.onPress = logger("Menu: new");
						Menu::Item last;
						last.label	  = "Last (disabled)";
						last.disabled = true;
						menuPointer->setItems({ added, last });
						logger("Menu items: replaced")();
					} else {
						Menu::Item open;
						open.label	 = "Open";
						open.onPress = logger("Menu: open");
						Menu::Item archive;
						archive.label		= "Archive";
						archive.leadingIcon = "archive";
						archive.onPress		= logger("Menu: archive");
						menuPointer->setItems({ open, archive });
						logger("Menu items: restored")();
					}
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "After creation", widgets);
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| **Menu** trigger | nothing | Opens the dropdown 4 dp below the trigger. |
| **Cut** / **Copy** | `[gallery] Menu: cut` / `[gallery] Menu: copy` | The menu stays open after the item press. |
| **Paste (disabled)** | nothing | The group is drawn disabled and ignores presses. |
| Click outside, or press Escape | `[gallery] Menu dismissed` | The menu hides; the anchor stays where it is. |
| **Context** trigger | nothing | Opens the context menu with a dense row (`Rename`) and trailing icons on both rows. |
| **Rename** / **Share** | `[gallery] Menu: rename` / `[gallery] Menu: share` | The menu stays open. |
| **Actions** trigger | nothing | Opens the third menu with `Open` and `Archive`. |
| **Mode** | `[gallery] Menu mode: Flat`, then `[gallery] Menu mode: Elevated` | An open menu drops its shadow and uses the flat container color, then gets them back. |
| **Anchor** | `[gallery] Menu anchor: Top`, then `[gallery] Menu anchor: Bottom` | An open menu moves above its anchor, then below it. |
| **Item** | `[gallery] Menu item disabled: true`, then `[gallery] Menu item disabled: false` | The `Archive` row dims and ignores presses, then becomes active again. |
| **Items** | `[gallery] Menu items: replaced`, then `[gallery] Menu items: restored` | The rows are rebuilt from `New` and `Last (disabled)`, then back to `Open` and `Archive`. |
| **Feedback page** | nothing | Returns to `FeedbackPage`; **Home** returns to the start-up scene. |

## See also

- [guillaume `menu.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/menu.hpp):
  the widget, the builder, `Mode`, `AnchorPosition` and the setters.
- [guillaume `components/menu.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/menu.hpp):
  `Variant`, `Mode`, `AnchorPosition`, `Item` and the menu state.
- [guillaume `systems/menu.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/menu.hpp):
  the sizing, styling, anchoring and dismissal rules.
- [guillaume `overlay_helpers.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/overlay_helpers.hpp):
  the visible flag of overlay widgets.
- [`FloatingActionButtonMenu`](floating-action-button-menu.md): the speed dial
  that owns its trigger instead of anchoring to another widget.
- Family page: [`FeedbackPage`](../../src/scenes/gallery/FeedbackPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

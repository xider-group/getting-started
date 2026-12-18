# NavigationDrawer

A `NavigationDrawer` is a side sheet that lists the destinations of an
application, grouped by section titles and dividers, with exactly one
destination selected. Use it when the destinations need more room than a
`NavigationBar` gives them, or when the list is grouped into sections.

## Minimal example

```cpp
// src/scenes/widgets/NavigationDrawerExamplePage.cpp (excerpt)
#include <guillaume/entities/navigation_drawer.hpp>

// ...
auto drawer = builder.makeNavigationDrawer(
	row, Drawer::Variant::Standard,
	{ { "inbox", "Inbox" }, { "send", "Sent" } });
drawer->setOnIndexChange([](std::size_t index) {
	logger("Drawer: " + std::to_string(index))();
});
```

[`makeNavigationDrawer()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer.hpp#L239)
takes the entity that owns the drawer, usually the row, then the variant and
a list of `(glyph, label)` destination pairs. It appends those destinations
after the entries already added to the builder, registers the drawer under the
parent and resets the builder, like the other `make...()` shortcuts.

The same drawer can be built one entry at a time with the builder methods:

```cpp
auto drawer = builder.addSection("Mail")
	.addDestination("inbox", "Inbox", "24")
	.addDestination("send", "Sent")
	.addDivider()
	.withOnIndexChange(onIndexChange)
	.makeNavigationDrawer(row, Drawer::Variant::Modal, {});
```

`withVariant(variant)` chooses the variant for the `with...()` form and
`registerEntity(parent)` builds and attaches the drawer.

## Variants

[`NavigationDrawer::Variant`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/navigation_drawer.hpp#L65)
chooses how the drawer is presented:

| Variant | Size | Look | When to use |
| --- | --- | --- | --- |
| `Standard` (default) | 320 dp wide, 640 dp high | a `Surface` sheet docked beside the content, trailing corners rounded | a permanent side sheet on a wide page |
| `Modal` | 320 dp wide, 640 dp high | a `SurfaceContainerLow` sheet above a backdrop that dims the page and captures input | a temporary sheet that covers the page until dismissed |
| `Collapsed` | 80 dp wide, 640 dp high | a narrow rail with the icon above the label, square corners | a compact rail when the page needs the width |

The system sets the size, fill, corners, padding and spacing of the drawer
every frame from the variant; change the variant, not those components. A
`Collapsed` drawer has no section titles and hides the trailing text of its
destinations. Switching between `Collapsed` and another variant removes and
rebuilds the entry children, so identifiers returned earlier by
`getDestinationIdentifier()`, `getRightIdentifier()` and
`getSectionIdentifier()` become invalid; the selected destination index is
kept.

## Entries

A drawer entry is one of the three values of
[`EntryKind`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/navigation_drawer.hpp#L76):

| Builder call | `EntryKind` | Effect |
| --- | --- | --- |
| [`addDestination(iconGlyph, label, right, disabled)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer.hpp#L194) | `EntryKind::Destination` | a pressable row with an icon, a label, an optional trailing text and a disabled flag |
| [`addSection(title)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer.hpp#L206) | `EntryKind::Section` | a `TitleSmall` section title, skipped by `Collapsed` |
| [`addDivider()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer.hpp#L213) | `EntryKind::Divider` | a horizontal divider as wide as the entries |

`right` is the trailing text of a destination, such as a count:

```cpp
builder.addDestination("inbox", "Inbox", "24");
```

`getRightIdentifier(index)` returns that text child, or
`ecs::Entity::InvalidIdentifier` when the destination has none or the variant
is `Collapsed`.

### Destinations are internal

The drawer creates and owns one internal destination child per destination
entry (in `navigation_drawer_destination.hpp`). Do not create
`NavigationDrawerDestination` entities by hand and do not add them to a
drawer: build the list with `addDestination()`, `makeNavigationDrawer()` or
`components::NavigationDrawer::Entry` values, and use the drawer methods
afterwards (`select()`, `setDestinationDisabled()`, `setVariant()`).

### Selection and `setOnIndexChange()`

A destination index counts destinations only, starting at 0: section titles
and dividers are skipped. The first enabled destination is selected when the
drawer is created.

[`setOnIndexChange(handler)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer.hpp#L341)
(written in the builder as
[`withOnIndexChange(handler)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer.hpp#L223))
is called with the index of the newly selected destination when the user
presses another enabled destination. Pressing the already selected
destination prints nothing, a disabled destination ignores presses, and
`select(index)` called from code changes the selection without calling the
handler.

## The modal backdrop

A `Modal` drawer builds its own backdrop child: the dimmed layer that covers
the page while the drawer is open. Do not create a `Backdrop` for it. The
backdrop exists for every variant but is shown only for `Modal` while its
overlay is open. `open()` (or `show()`) opens the drawer and its backdrop;
a click outside the drawer or Escape dismisses it, and `close()` (or
`hide()`) closes it from code. `getBackdropIdentifier()` returns the child
when a backdrop-related check is needed.

A `Modal` drawer starts closed (`isOpen()` is false) until `open()` is
called.

## In-app example

- Scene: `NavigationDrawerExamplePage` in
  [`src/scenes/widgets/NavigationDrawerExamplePage.cpp`](../../src/scenes/widgets/NavigationDrawerExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Drawers** ->
  **NavigationDrawer page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=navigation-drawer ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/NavigationDrawerExamplePage.cpp
void NavigationDrawerExamplePage::onEnter(void)
{
	using Button   = entities::Button;
	using Drawer   = entities::NavigationDrawer;
	auto &registry = getComponentRegistry();

	beginPage("NavigationDrawer");

	auto onIndexChange = [](std::size_t index) {
		logger("Drawer: " + std::to_string(index))();
	};

	// Standard, modal and collapsed side by side. The sheets show a
	// section, a destination with trailing text and a divider; the rail
	// keeps the destinations only.
	{
		auto row = beginRow();
		Drawer::Builder builder(registry, *row);
		Entities widgets;

		auto standard =
			builder.addSection("Mail")
				.addDestination("inbox", "Inbox", "24")
				.addDestination("send", "Sent")
				.addDivider()
				.addDestination("delete", "Trash")
				.makeNavigationDrawer(row, Drawer::Variant::Standard, {});
		standard->setOnIndexChange(onIndexChange);
		widgets.push_back(standard);

		auto modal =
			builder.addSection("Folders")
				.addDestination("inbox", "Inbox")
				.addDestination("send", "Sent")
				.addDivider()
				.addDestination("delete", "Trash")
				.withOnIndexChange(onIndexChange)
				.makeNavigationDrawer(row, Drawer::Variant::Modal, {});
		auto modalPointer = modal.get();
		widgets.push_back(modal);

		auto collapsed = builder.makeNavigationDrawer(
			row, Drawer::Variant::Collapsed,
			{ { "inbox", "Inbox" }, { "send", "Sent" } });
		collapsed->setOnIndexChange(onIndexChange);
		widgets.push_back(collapsed);

		Button::Builder buttonBuilder(registry, *row);
		widgets.push_back(buttonBuilder.makeButton(
			row, "Open modal",
			[modalPointer]() {
				modalPointer->open();
				logger("Modal drawer opened")();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "Standard, Modal, Collapsed", widgets);
	}

	endPageWithBack("Drawers", [this]() {
		goToScene<gallery::DrawerPage>();
	});
}
```

- **Interactions**:
  - **Standard**: the **Mail** section and its divider take no press. Click
    **Inbox**, **Sent** or **Trash** to select it and print
    `[gallery] Drawer: 0`, `[gallery] Drawer: 1` or
    `[gallery] Drawer: 2` when the selection changes. Pressing the already
    selected destination prints nothing. **Inbox** shows its trailing
    `24`.
  - **Modal**: the drawer starts closed. **Open modal** calls `open()`,
    prints `[gallery] Modal drawer opened` and shows the backdrop over the
    page. A click on **Inbox**, **Sent** or **Trash** prints
    `[gallery] Drawer: 0`, `[gallery] Drawer: 1` or
    `[gallery] Drawer: 2`. A click outside the drawer or Escape dismisses
    it and hides the backdrop.
  - **Collapsed**: the rail shows the icon above the label. Click **Inbox**
    or **Sent** to print `[gallery] Drawer: 0` or
    `[gallery] Drawer: 1`. It has no section title, no divider and no
    trailing text.
  - **Drawers** returns to the family page and **Home** to the start
    scene; neither prints a `[gallery]` line.

## See also

- [guillaume `navigation_drawer.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer.hpp)
- [guillaume `components/navigation_drawer.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/navigation_drawer.hpp)
- [guillaume `systems/navigation_drawer.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/navigation_drawer.hpp)
- [guillaume `navigation_drawer_destination.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_drawer_destination.hpp)
- Family page:
  [`DrawerPage.cpp`](../../src/scenes/gallery/DrawerPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

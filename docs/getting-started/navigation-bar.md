# NavigationBar

A `NavigationBar` is the bottom bar of an app that switches between three to
five top-level destinations, each with an icon, a label and an optional
badge. Exactly one destination is selected at a time, and the first one is
selected at creation. Use it for top-level views, not as a general toolbar,
tab strip or list of actions: use an [`AppBar`](app-bar.md) for a title and
actions at the top of a screen, and a
[`NavigationDrawer`](navigation-drawer.md) when the app has more destinations
than fit comfortably in a bottom bar.

## Minimal example

```cpp
// src/scenes/widgets/NavigationBarExamplePage.cpp (excerpt)
#include <guillaume/entities/navigation_bar.hpp>

// ...
using Bar = entities::NavigationBar;
Bar::Builder builder(registry, *row);
auto bar = builder.makeNavigationBar(
	row, Bar::Variant::WithLabels,
	{ { "home", "Home" }, { "explore", "Explore" }, { "person", "Profile" } });
bar->setOnIndexChange([](std::size_t index) {
	logger("Navigation bar: " + std::to_string(index))();
});
bar->setBadge(1, "3");
```

[`makeNavigationBar()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp#L204)
takes the entity that owns the bar, then the variant and the destinations:

| Argument | Meaning |
| --- | --- |
| `parent` | The entity the bar becomes a child of, usually a row. |
| `variant` | `NavigationBar::Variant::WithLabels` or `WithoutLabels`. |
| `destinations` | One `(icon glyph, label)` pair per destination, in display order. |

The builder is constructed with the component registry and the entity
registry of the parent, as the other builders are. It resets after
`makeNavigationBar()`, so one builder can create several bars in a row.

### Variants

[`NavigationBar::Variant`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/navigation_bar.hpp#L62)
chooses which labels are drawn:

| Variant | Labels |
| --- | --- |
| `WithLabels` (the default) | every destination shows its label |
| `WithoutLabels` | only the selected destination shows its label |

The bar is 80 dp high (`components::NavigationBar::Height`) and 360 dp wide
by default. Its destinations share the inner width equally, and the bar
restyles their size and placement every frame. Use `withVariant()` on the
builder or `setVariant()` on the bar to change the variant after creation.

### Destinations

Each destination is an icon glyph name and a label. The index of a
destination is its position in the list, starting at 0. A destination can
also carry a focused icon, shown while it is selected, and a badge; use
`Builder::addDestination()` or a `NavigationBar::Destination` to set those:

```cpp
NavigationBar::Destination destination { "home", "Home", "home_filled", "2" };
bar->addDestination(destination);
```

[`addDestination()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp#L272)
appends a destination at run time. It keeps the current selection (the first
destination of an empty bar becomes selected) and only appends: the children
of existing destinations are kept, so identifiers returned by the getters
remain valid.

The bar owns its destinations. Each destination child is created and managed
by the bar itself — do not create `NavigationBarDestination` entities by hand
or add children to the bar. Build the destination list through the builder,
`addDestination()`, or a `Destination` value.

### Callbacks

| Call | Called |
| --- | --- |
| [`setOnIndexChange(handler)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp#L311) | when the user selects another destination, with the new index, after the selection changes |
| [`setOnTabPress(handler)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp#L321) | on every destination press, even the selected one, with the pressed index, before the selection changes |

A press therefore runs `onTabPress`, selects the destination, then runs
`onIndexChange` only when the selected index changed. `select(index)` changes
the selection from code without calling either handler. Pressing the
destination that is already selected calls `onTabPress` but not
`onIndexChange`.

### Badge

[`setBadge(index, text)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp#L300)
shows a badge on a destination. The bar builds and owns the badge child
(`Badge`), the same way it owns the destination. An index past the last
destination is ignored. An empty string turns an existing badge into a dot;
it does not remove it.

## In-app example

`NavigationBarExamplePage` in
[`src/scenes/widgets/NavigationBarExamplePage.cpp`](../../src/scenes/widgets/NavigationBarExamplePage.cpp)
is the code this page documents. Its whole `onEnter()`:

```cpp
// src/scenes/widgets/NavigationBarExamplePage.cpp
void NavigationBarExamplePage::onEnter(void)
{
	using Bar	   = entities::NavigationBar;
	using Button   = entities::Button;
	auto &registry = getComponentRegistry();

	beginPage("NavigationBar");

	// WithLabels: every destination shows its label. The bar selects
	// the first destination at creation; only a press that changes the
	// selection calls the index-change handler. setBadge() puts the
	// label "3" on the second destination.
	std::shared_ptr<Bar> withLabels;
	{
		auto row = beginRow();
		Bar::Builder builder(registry, *row);
		withLabels =
			builder.makeNavigationBar(row, Bar::Variant::WithLabels,
									  { { "home", "Home" },
										{ "explore", "Explore" },
										{ "person", "Profile" } });
		withLabels->setOnIndexChange(onIndexChange());
		withLabels->setBadge(1, "3");
		endRow(row, "WithLabels", { withLabels });
	}

	// WithoutLabels: only the selected destination shows its label.
	// setOnTabPress() runs on every press, even on the selected
	// destination, before the selection changes.
	{
		auto row = beginRow();
		Bar::Builder builder(registry, *row);
		auto bar =
			builder.makeNavigationBar(row, Bar::Variant::WithoutLabels,
									  { { "home", "Home" },
										{ "explore", "Explore" },
										{ "person", "Profile" } });
		bar->setOnIndexChange(onIndexChange());
		bar->setOnTabPress([](std::size_t index) {
			logger("Navigation tab: " + std::to_string(index))();
		});
		endRow(row, "WithoutLabels", { bar });
	}

	// addDestination() appends a fourth destination and keeps the
	// current selection. Next badge cycles the badge label of the
	// second destination; an empty label turns the badge into a dot.
	{
		auto row = beginRow();
		Button::Builder builder(registry, *row);
		Entities widgets;

		widgets.push_back(builder.makeButton(
			row, "Add destination",
			[withLabels]() {
				withLabels->addDestination("settings", "Settings");
				logger(
					"Navigation bar: destinations "
					+ std::to_string(withLabels->getDestinationCount()))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		auto badges = std::make_shared<std::vector<std::string>>(
			std::vector<std::string> { "3", "12", "" });
		auto badgeIndex = std::make_shared<std::size_t>(0);
		widgets.push_back(builder.makeButton(
			row, "Next badge",
			[withLabels, badges, badgeIndex]() {
				*badgeIndex = (*badgeIndex + 1) % badges->size();
				const std::string &badge = (*badges)[*badgeIndex];
				withLabels->setBadge(1, badge);
				logger("Navigation bar badge: "
					   + (badge.empty() ? std::string("(dot)") : badge))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "addDestination, setBadge", widgets);
	}

	endPageWithBack("Navigation", [this]() {
		goToScene<gallery::NavigationPage>();
	});
}
```

- Scene: `NavigationBarExamplePage` in
  [`src/scenes/widgets/NavigationBarExamplePage.cpp`](../../src/scenes/widgets/NavigationBarExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Navigation** ->
  **NavigationBar page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=navigation-bar ./build/bin/getting_started`,
  which closes the window after 120 frames.
- At rest: the first destination is selected in both bars, the `WithLabels`
  bar shows the badge `3` on Explore, and the `WithoutLabels` bar shows only
  the label of the selected destination.

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| A destination of `WithLabels` | `[gallery] Navigation bar: N` when the selection changes; nothing when clicking the selected destination | The indicator and focused icon move to the pressed destination; the badge stays on Explore. |
| A destination of `WithoutLabels` | `[gallery] Navigation tab: N` on every press, then `[gallery] Navigation bar: N` when the selection changes | The indicator moves; only the selected destination shows its label. |
| `Add destination` | `[gallery] Navigation bar: destinations 4`, then `5` and so on | A `Settings` destination is appended to the `WithLabels` bar; the current selection does not change. |
| `Next badge` | `[gallery] Navigation bar badge: 12`, then `(dot)`, then `3` | The badge on the second destination cycles through `12`, an empty dot and `3`. |
| `Navigation` | nothing | Returns to the `Navigation` family page; `Home` returns to the start-up scene. |

## See also

- [guillaume `navigation_bar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/navigation_bar.hpp):
  the widget, the builder and the setters.
- [guillaume `components/navigation_bar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/navigation_bar.hpp):
  `Variant`, `Destination` and the state of the bar.
- [guillaume `systems/navigation_bar.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/navigation_bar.hpp):
  the layout, selection and badge rules.
- Related widgets: [`AppBar`](app-bar.md) and
  [`NavigationDrawer`](navigation-drawer.md).
- Family page: [`NavigationPage`](../../src/scenes/gallery/NavigationPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

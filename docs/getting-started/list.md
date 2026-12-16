# List

A `List` is a vertical stack of pressable rows with optional leading and
trailing icons, supporting text, subheaders, dividers and accordions. Use it
for a menu, an inbox or a set of settings — anything made of rows that lead
somewhere or fold open.

## Minimal example

```cpp
// src/scenes/widgets/ListExamplePage.cpp (excerpt)
#include <guillaume/entities/list.hpp>

// ...
List::Item inbox;
inbox.headline	   = "Inbox";
inbox.supporting   = "3 unread";
inbox.leadingIcon  = "inbox";
inbox.trailingIcon = "chevron_right";
inbox.onPress	   = logger("List: inbox");
```

```cpp
List::Builder builder(registry, *row);
_list = builder.makeList(row, List::Variant::TwoLine, mailItems());
```

[`makeList()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/list.hpp#L198)
takes the entity that owns the list, the variant and the entries, in display
order. The builder takes the component registry and the entity registry of the
parent and returns to its defaults after each call.

`mailItems()` in the scene is a lambda returning the entry vector; it is shown
in full under [In-app example](#in-app-example). In an application scene the
parent is the view the list belongs to; in the sample it is a row of the page
(`beginRow()`).

## `List::Item` fields

[`List::Item`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/list.hpp#L88)
describes one entry:

| Field | Type | Meaning |
| --- | --- | --- |
| `headline` | `std::string` | The main text of the row; a subheader only uses this field. |
| `supporting` | `std::string` | The second text, drawn under the headline; empty for none. Hidden by `SingleLine`. |
| `leadingIcon` | `std::string` | Material Symbols name of the icon before the texts; empty for none. |
| `trailingIcon` | `std::string` | Material Symbols name of the icon at the far edge; empty for none. An accordion replaces it with a chevron. |
| `leadingImage` | `std::string` | Path of an image before the texts, used instead of `leadingIcon`; empty for none. |
| `onPress` | `std::function<void(void)>` | Called when the row is pressed; an accordion toggles first, then calls it. |
| `disabled` | `bool` | True when the row ignores presses and is drawn in the disabled color. |
| `kind` | `ItemKind` | `Item` (the default), `Subheader` or `Divider`. |
| `children` | `std::vector<Item>` | Rows shown under this one while it is expanded. Only top-level entries may have children; a child that has children of its own is refused with `std::invalid_argument`. |
| `expanded` | `bool` | True while an accordion shows its children. |

## Variants

`List::Variant` chooses how much of a row is shown and how tall the pressable
rows are:

| Variant | Supporting text | Row height |
| --- | --- | --- |
| `SingleLine` | hidden | 56 dp |
| `TwoLine` | shown | 72 dp |
| `ThreeLine` | shown | 88 dp |

`TwoLine` and `ThreeLine` both draw the supporting text; they differ in the
row height. Subheaders and dividers keep their own heights. The constants are
on `components::List` (`SingleLineHeight`, `TwoLineHeight`,
`ThreeLineHeight`).

## Subheaders, dividers and accordions

Two helpers build the non-row entries:

- [`List::subheader(title)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/list.hpp#L211)
  makes a section title that is not pressable; an empty title builds no row.
- [`List::divider()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/list.hpp#L219)
  makes a horizontal line as wide as the list.

A top-level `Item` with a non-empty `children` vector is an accordion: its
trailing icon becomes a `expand_more` chevron, a press toggles the children
and then calls `onPress`, and the expanded chevron is `expand_less`. Only one
accordion level exists; nesting deeper is refused when the list is built. A
child row is inset by 40 dp and can be a normal or a disabled row.

Indexes passed to the setters are positions among the top-level entries,
starting at 0: subheaders and dividers count.

## Methods

| Call | Effect |
| --- | --- |
| `setVariant(variant)` | Change the variant and restyle at once; the rows are kept. |
| `setItems(items)` | Replace every entry: removes the rows, builds new ones and restyles before returning. Identifiers from `getItemIdentifier()`, `getChildIdentifier()` and `getContentIdentifier()` are invalid afterwards. |
| `setItemDisabled(index, disabled)` | Enable or disable a top-level entry and restyle; a disabled row ignores presses. |
| `setExpanded(index, expanded)` | Expand or collapse a top-level accordion and arrange the list again. Does not call the entry's press handler. |
| `isExpanded(index)` | True when the entry exists and is expanded. |
| `getItemCount()` | Number of top-level entries, subheaders and dividers included. |
| `getItemIdentifier(index)` | Root entity of a top-level entry: row container, subheader text or divider. |
| `getChildIdentifier(index, childIndex)` | Root entity of a row nested in an accordion. |
| `getContentIdentifier(index)` | Content column of a top-level row (its headline and supporting text). |

The setters return the list, so they chain. `List::create(registry, config,
variant, items)` builds the same widget without registering it in an entity
registry; the caller owns it.

### Builder options

Each `with...()` method returns the builder, so they chain, and
`registerEntity(parent)` builds and attaches the list.

| Call | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | `SingleLine`, `TwoLine` or `ThreeLine` | `SingleLine` |
| `withItems(items)` | The entries, in display order | none |
| `withFixedWidth(width)` | Width of the list and its rows, in dp | 360 dp (`components::List::DefaultWidth`) |
| `withPose(pose)` | Pose of the top-left corner | a default pose |

The list owns its rows and rewrites its own layout, color and corners every
Layout pass, so set the width with `withFixedWidth()` on the builder.

## In-app example

- Scene: `ListExamplePage` in
  [`src/scenes/widgets/ListExamplePage.cpp`](../../src/scenes/widgets/ListExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Lists** -> **List page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=list ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene. The two helpers in the
  file's anonymous namespace, `variantName()` and `nextVariant()`, name the
  variants for the `[gallery]` lines and the `Next variant` button.

```cpp
// src/scenes/widgets/ListExamplePage.cpp
void ListExamplePage::onEnter(void)
{
	using Button   = entities::Button;
	using List	   = entities::List;
	auto &registry = getComponentRegistry();

	_disabled	   = false;
	_itemsReplaced = false;

	// The mail list: the sample list with a subheader, a divider and an
	// accordion whose children are Work and a disabled Travel row.
	auto mailItems = []() {
		List::Item inbox;
		inbox.headline	   = "Inbox";
		inbox.supporting   = "3 unread";
		inbox.leadingIcon  = "inbox";
		inbox.trailingIcon = "chevron_right";
		inbox.onPress	   = logger("List: inbox");

		List::Item sent;
		sent.headline	 = "Sent";
		sent.supporting	 = "8 sent";
		sent.leadingIcon = "send";
		sent.onPress	 = logger("List: sent");

		List::Item folders;
		folders.headline	= "Folders (click to expand)";
		folders.supporting	= "2 folders";
		folders.leadingIcon = "folder";
		folders.onPress		= logger("List: folders");

		List::Item work;
		work.headline	= "Work";
		work.supporting = "Projects and tasks";
		work.onPress	= logger("List: work");

		List::Item travel = work;
		travel.headline	  = "Travel (disabled)";
		travel.supporting = "Disabled child";
		travel.disabled	  = true;
		folders.children  = { work, travel };

		return std::vector<List::Item> { List::subheader("Mail"), inbox,
										 sent, List::divider(), folders };
	};

	// What setItems() replaces the mail list with: the same top-level
	// shape, so the controls keep addressing the row at index 1 and the
	// accordion at index 4.
	auto archiveItems = []() {
		List::Item all;
		all.headline	 = "All mail";
		all.supporting	 = "12 messages";
		all.leadingIcon	 = "inbox";
		all.trailingIcon = "chevron_right";
		all.onPress		 = logger("List: all mail");

		List::Item starred;
		starred.headline	= "Starred";
		starred.supporting	= "4 starred";
		starred.leadingIcon = "star";
		starred.onPress		= logger("List: starred");

		List::Item drafts;
		drafts.headline	  = "Drafts";
		drafts.supporting = "2 drafts";
		drafts.onPress	  = logger("List: drafts");

		List::Item more;
		more.headline	 = "More (click to expand)";
		more.supporting	 = "1 folder";
		more.leadingIcon = "folder";
		more.onPress	 = logger("List: more");
		more.children	 = { drafts };

		return std::vector<List::Item> { List::subheader("Archive"), all,
										 starred, List::divider(), more };
	};

	beginPage("List");

	// SingleLine hides the supporting text and sizes rows at 56 dp;
	// ThreeLine shows it and sizes them at 88 dp. The SingleLine list is
	// built with withFixedWidth() and the with...() builder options.
	{
		auto row = beginRow();
		List::Builder builder(registry, *row);

		List::Item inbox;
		inbox.headline	   = "Inbox";
		inbox.supporting   = "Hidden in SingleLine";
		inbox.leadingIcon  = "inbox";
		inbox.trailingIcon = "chevron_right";
		inbox.onPress	   = logger("List: inbox");
		auto singleLine	   = builder.withVariant(List::Variant::SingleLine)
							  .withFixedWidth(240.0f)
							  .withItems({ inbox })
							  .registerEntity(row);

		List::Item meeting;
		meeting.headline	 = "Team meeting";
		meeting.supporting	 = "10:00 - 11:00, Room 3";
		meeting.leadingIcon	 = "event";
		meeting.trailingIcon = "chevron_right";
		meeting.onPress		 = logger("List: meeting");
		auto threeLine =
			builder.makeList(row, List::Variant::ThreeLine, { meeting });

		endRow(row, "SingleLine, ThreeLine", { singleLine, threeLine });
	}

	// The TwoLine list the controls change.
	{
		auto row = beginRow();
		List::Builder builder(registry, *row);
		_list = builder.makeList(row, List::Variant::TwoLine, mailItems());
		endRow(row, "TwoLine", { _list });
	}

	// The setters: setVariant(), setItemDisabled(), setExpanded() and
	// setItems().
	{
		auto row = beginRow();
		Button::Builder builder(registry, *row);
		Entities widgets;

		widgets.push_back(builder.makeButton(
			row, "Next variant",
			[this]() {
				const auto variant = nextVariant(_list->getVariant());
				_list->setVariant(variant);
				logger(std::string("List variant: ")
					   + variantName(variant))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		widgets.push_back(builder.makeButton(
			row, "Toggle disabled",
			[this]() {
				_disabled = !_disabled;
				_list->setItemDisabled(1, _disabled);
				logger(std::string("List item disabled: ")
					   + (_disabled ? "true" : "false"))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		widgets.push_back(builder.makeButton(
			row, "Toggle expanded",
			[this]() {
				const bool expanded = !_list->isExpanded(4);
				_list->setExpanded(4, expanded);
				logger(std::string("List accordion expanded: ")
					   + (expanded ? "true" : "false"))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		widgets.push_back(builder.makeButton(
			row, "Replace items",
			[this, mailItems, archiveItems]() {
				_itemsReplaced = !_itemsReplaced;
				_list->setItems(_itemsReplaced ? archiveItems()
											   : mailItems());
				_disabled = false;
				logger(std::string("List items: ")
					   + (_itemsReplaced ? "archive" : "mail"))();
			},
			Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
			false));

		endRow(row, "Controls", widgets);
	}

	endPageWithBack("Lists page", [this]() {
		goToScene<gallery::ListsPage>();
	});
}
```

The page shows a `SingleLine` list (240 dp wide, its supporting text hidden)
and a `ThreeLine` list side by side, then the `TwoLine` list with the
subheader, the divider and the accordion, then four buttons.

Every press prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| **Inbox** row (`SingleLine` and `TwoLine`) | `[gallery] List: inbox` | The row highlights while pressed. The `SingleLine` list draws no supporting text. |
| **Team meeting** row (`ThreeLine`) | `[gallery] List: meeting` | The row is 88 dp high and shows its supporting text. |
| **Sent** row | `[gallery] List: sent` | The row highlights while pressed. |
| **Folders (click to expand)** | `[gallery] List: folders` | The accordion toggles: `Work` and `Travel (disabled)` appear or fold away, and the chevron flips between `expand_more` and `expand_less`. |
| **Work** child | `[gallery] List: work` | Only reachable while the accordion is expanded. |
| **Travel (disabled)** child | nothing | The row is dimmed and ignores presses. |
| **Next variant** | `[gallery] List variant: ThreeLine`, then `SingleLine`, then `TwoLine` | The `TwoLine` list cycles through the three heights; `SingleLine` hides the supporting texts. |
| **Toggle disabled** | `[gallery] List item disabled: true`, then `false` | Disables and re-enables the row at index 1 (Inbox; All mail after Replace items); a disabled row ignores presses. |
| **Toggle expanded** | `[gallery] List accordion expanded: true`, then `false` | Expands and collapses the accordion at index 4 (Folders; More after Replace items). |
| **Replace items** | `[gallery] List items: archive`, then `mail` | `setItems()` replaces every row with the archive entries, or back; the accordion starts collapsed and the disabled row is enabled again. |
| **Lists page** | nothing | Returns to the family page; **Home** returns to the start-up scene. |

## See also

- [guillaume `list.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/list.hpp):
  the widget, the builder, the helpers and the setters.
- [guillaume `components/list.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/list.hpp):
  `Variant`, `Item`, `ItemKind` and the row identifiers.
- [guillaume `systems/list.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/list.hpp):
  the sizing, stacking, coloring and folding rules.
- Family page: [`ListsPage`](../../src/scenes/gallery/ListsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)

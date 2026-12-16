/*
 Copyright (c) 2026 ETIB Corporation

 Permission is hereby granted, free of charge, to any person obtaining a copy of
 this software and associated documentation files (the "Software"), to deal in
 the Software without restriction, including without limitation the rights to
 use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
 of the Software, and to permit persons to whom the Software is furnished to do
 so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all
 copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
 */

/**
 * @file
 * @brief The List example page: variants, subheader, divider, accordion and
 * setters.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>
#include <vector>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/list.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

	namespace
	{
		/**
		 * @brief Name of a list variant, for a `[gallery]` line.
		 * @param variant The list variant.
		 * @return The name used by the documentation page.
		 */
		const char *variantName(entities::List::Variant variant)
		{
			switch (variant) {
				case entities::List::Variant::SingleLine:
					return "SingleLine";
				case entities::List::Variant::TwoLine:
					return "TwoLine";
				case entities::List::Variant::ThreeLine:
					return "ThreeLine";
			}
			return "Unknown";
		}

		/**
		 * @brief The variant after one press of Next variant.
		 * @param variant The current variant.
		 * @return The next variant in the cycle.
		 */
		entities::List::Variant nextVariant(entities::List::Variant variant)
		{
			switch (variant) {
				case entities::List::Variant::SingleLine:
					return entities::List::Variant::TwoLine;
				case entities::List::Variant::TwoLine:
					return entities::List::Variant::ThreeLine;
				case entities::List::Variant::ThreeLine:
					return entities::List::Variant::SingleLine;
			}
			return entities::List::Variant::SingleLine;
		}
	}	 // namespace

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

	void ListExamplePage::onExit(void)
	{
		gallery::Page::onExit();
		_list.reset();
	}

}	 // namespace app::scenes::widgets

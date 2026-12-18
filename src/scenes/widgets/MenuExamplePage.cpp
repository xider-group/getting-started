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
 * @brief The Menu example page: a dropdown and a context menu anchored to a
 * button, and a menu changed after creation.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <memory>

#include <utility/graphic/pose.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/menu.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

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

}	 // namespace app::scenes::widgets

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
 * @brief The NavigationDrawer example page: the three variants, a section,
 * a divider, trailing text and the index-change handler.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <string>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/navigation_drawer.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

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

}	 // namespace app::scenes::widgets

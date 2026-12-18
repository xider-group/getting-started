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
 * @brief The NavigationBar example page: the two variants, a badge, the
 * callbacks and the setters.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/navigation_bar.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

	namespace
	{
		/**
		 * @brief Handler called when the user selects another destination.
		 * @return A callback that prints the new index.
		 */
		std::function<void(std::size_t)> onIndexChange(void)
		{
			return [](std::size_t index) {
				logger("Navigation bar: " + std::to_string(index))();
			};
		}
	}	 // namespace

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

}	 // namespace app::scenes::widgets

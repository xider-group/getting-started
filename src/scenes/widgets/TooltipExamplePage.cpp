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
 * @brief The Tooltip example page: the Plain and Rich variants, the anchor,
 * the hover delays and the fixed width.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/tooltip.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

	namespace
	{
		/**
		 * @brief Format a delay for a `[gallery]` line.
		 * @param seconds The delay, in seconds.
		 * @return The delay with one decimal, such as "0.5 s".
		 */
		std::string formatSeconds(float seconds)
		{
			std::ostringstream stream;
			stream << std::fixed << std::setprecision(1) << seconds << " s";
			return stream.str();
		}
	}	 // namespace

	void TooltipExamplePage::onEnter(void)
	{
		using Button   = entities::Button;
		using Tooltip  = entities::Tooltip;
		auto &registry = getComponentRegistry();

		beginPage("Tooltip");

		// A plain tooltip and a rich tooltip, each anchored to a button.
		// The tooltip places itself under its anchor and is not added to
		// the row's children, so it does not join the layout.
		{
			auto row = beginRow();
			Button::Builder buttonBuilder(registry, *row);
			Tooltip::Builder builder(registry, *row);

			auto plainAnchor = buttonBuilder.makeButton(
				row, "Hover me", logger("Tooltip anchor clicked"),
				Button::Color::Outlined, Button::Shape::Round,
				Button::Size::Small, false);
			auto plain = builder.makeTooltip(row, Tooltip::Variant::Plain,
											 "A plain tooltip");
			plain->setAnchor(plainAnchor);

			auto richAnchor = buttonBuilder.makeButton(
				row, "Hover me too", logger("Rich tooltip anchor clicked"),
				Button::Color::Outlined, Button::Shape::Round,
				Button::Size::Small, false);
			auto rich = builder.makeTooltip(row, Tooltip::Variant::Rich,
											"A rich tooltip adds a title",
											"Rich tooltip");
			rich->setAnchor(richAnchor);

			endRow(row, "Plain and Rich", { plainAnchor, richAnchor });
		}

		// A fixed-width tooltip with the default delays. The buttons show
		// and hide it at once, and change the enter and leave delays.
		{
			auto row = beginRow();
			Button::Builder buttonBuilder(registry, *row);

			auto anchor = buttonBuilder.makeButton(
				row, "Hover slowly", logger("Slow anchor clicked"),
				Button::Color::Outlined, Button::Shape::Round,
				Button::Size::Small, false);
			Tooltip::Builder builder(registry, *row);
			auto tooltip = builder.withFixedWidth(180.0f).makeTooltip(
				row, Tooltip::Variant::Rich,
				"The body wraps inside the fixed width", "Fixed width");
			tooltip->setAnchor(anchor);

			Entities widgets { anchor };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Show",
				[tooltip]() {
					tooltip->show();
					logger("Tooltip shown")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Hide",
				[tooltip]() {
					tooltip->hide();
					logger("Tooltip hidden")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			auto enters = std::make_shared<std::vector<float>>(
				std::vector<float> { 0.0f, 0.5f, 1.0f, 2.0f });
			auto enterIndex = std::make_shared<std::size_t>(1);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Enter delay",
				[tooltip, enters, enterIndex]() {
					*enterIndex			= (*enterIndex + 1) % enters->size();
					const float seconds = (*enters)[*enterIndex];
					tooltip->setEnterDelay(seconds);
					logger("Tooltip enter delay: " + formatSeconds(seconds))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			auto leaves = std::make_shared<std::vector<float>>(
				std::vector<float> { 0.0f, 1.5f, 3.0f });
			auto leaveIndex = std::make_shared<std::size_t>(1);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Leave delay",
				[tooltip, leaves, leaveIndex]() {
					*leaveIndex			= (*leaveIndex + 1) % leaves->size();
					const float seconds = (*leaves)[*leaveIndex];
					tooltip->setLeaveDelay(seconds);
					logger("Tooltip leave delay: " + formatSeconds(seconds))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "Delays and width", widgets);
		}

		endPageWithBack("Feedback", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}

}	 // namespace app::scenes::widgets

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
 * @brief The Snackbar example page: the three variants, the duration
 * constants and the lifecycle calls.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/snackbar.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::logger;

	void SnackbarExamplePage::onEnter(void)
	{
		using Snackbar = entities::Snackbar;
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("Snackbar");

		// SingleLine: a message in a 48 dp high bar. The bar is created
		// hidden and show() starts its countdown.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::SingleLine, "Draft saved");
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			auto *snackbarPointer = snackbar.get();
			gallery::Entities widgets {
				buttonBuilder.makeButton(
					row, "Show SingleLine",
					[snackbarPointer]() {
						snackbarPointer->show();
						gallery::logger("Snackbar shown: SingleLine")();
					},
					Button::Color::Tonal, Button::Shape::Round,
					Button::Size::Small, false),
				snackbar
			};
			endRow(row, "SingleLine", widgets);
		}

		// MultiLine: a longer message in a 68 dp high bar.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::MultiLine,
				"No connection. Changes will sync when you are back online.");
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			auto *snackbarPointer = snackbar.get();
			gallery::Entities widgets {
				buttonBuilder.makeButton(
					row, "Show MultiLine",
					[snackbarPointer]() {
						snackbarPointer->show();
						gallery::logger("Snackbar shown: MultiLine")();
					},
					Button::Color::Tonal, Button::Shape::Round,
					Button::Size::Small, false),
				snackbar
			};
			endRow(row, "MultiLine", widgets);
		}

		// WithAction: a message followed by the action label. Pressing the
		// action logs, hides the bar and logs the dismissal.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::WithAction, "Message sent", "Undo");
			snackbar->setOnAction(logger("Snackbar action"));
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			auto *snackbarPointer = snackbar.get();
			gallery::Entities widgets {
				buttonBuilder.makeButton(
					row, "Show WithAction",
					[snackbarPointer]() {
						snackbarPointer->show();
						gallery::logger("Snackbar shown: WithAction")();
					},
					Button::Color::Tonal, Button::Shape::Round,
					Button::Size::Small, false),
				snackbar
			};
			endRow(row, "WithAction", widgets);
		}

		// setDuration(): DurationShort (4 s), DurationMedium (7 s, the
		// default) and DurationLong (10 s). setVisible(false) hides the bar
		// without calling setOnDismiss(); show() restarts the countdown.
		{
			auto row = beginRow();
			Snackbar::Builder builder(registry, *row);
			auto snackbar = builder.makeSnackbar(
				row, Snackbar::Variant::SingleLine, "Draft saved");
			snackbar->setOnDismiss(logger("Snackbar dismissed"));
			snackbar->setVisible(false);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets;

			widgets.push_back(buttonBuilder.makeButton(
				row, "Short (4 s)",
				[snackbar]() {
					snackbar->setDuration(Snackbar::DurationShort);
					gallery::logger("Snackbar duration: 4 s")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Medium (7 s)",
				[snackbar]() {
					snackbar->setDuration(Snackbar::DurationMedium);
					gallery::logger("Snackbar duration: 7 s")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Long (10 s)",
				[snackbar]() {
					snackbar->setDuration(Snackbar::DurationLong);
					gallery::logger("Snackbar duration: 10 s")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Show",
				[snackbar]() {
					snackbar->show();
					gallery::logger("Snackbar shown: Duration")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Hide",
				[snackbar]() {
					snackbar->setVisible(false);
					gallery::logger("Snackbar hidden")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(snackbar);
			endRow(row, "setDuration, show, setVisible", widgets);
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}

}	 // namespace app::scenes::widgets

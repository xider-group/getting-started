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
 * @brief The ProgressIndicator example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/progress_indicator.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using guillaume::SchemeColorRole;

	namespace
	{
		/// Color of the fill of one indicator palette.
		struct Palette {
			const char *name;		 ///< Name for a `[gallery]` line.
			SchemeColorRole role;	 ///< Color role of the fill.
		};
	}	 // namespace

	void ProgressIndicatorExamplePage::onEnter(void)
	{
		using Progress = entities::ProgressIndicator;
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("ProgressIndicator");

		// The four variants, as in the feedback page.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::LinearDeterminate, 0.6f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::LinearIndeterminate, 0.0f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::CircularDeterminate, 0.3f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::CircularIndeterminate, 0.0f));
			endRow(row, "Variant", widgets);
		}

		// The indeterminate variants ignore their value: these two loop
		// the same way as the ones built with 0.0 above.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::LinearIndeterminate, 0.8f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::CircularIndeterminate, 0.8f));
			endRow(row, "Indeterminate value 0.8", widgets);
		}

		// setValue() moves the fill to the new progress over 200 ms.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			auto progress = builder.makeProgressIndicator(
				row, Progress::Variant::LinearDeterminate, 0.0f);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { progress };

			auto values = std::make_shared<std::vector<float>>(
				std::vector<float> { 0.25f, 0.5f, 0.75f, 1.0f, 0.0f });
			auto valueIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next value",
				[progress, values, valueIndex]() {
					const float value = (*values)[*valueIndex];
					*valueIndex		  = (*valueIndex + 1) % values->size();
					progress->setValue(value);
					gallery::logger(
						"Progress value: "
						+ std::to_string(static_cast<int>(value * 100.0f))
						+ "%")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setValue", widgets);
		}

		// withWidth() sets the length of a bar and withSize() the
		// diameter of a ring. Both are chosen before the widget is built.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.withWidth(320.0f).makeProgressIndicator(
				row, Progress::Variant::LinearDeterminate, 0.7f));
			widgets.push_back(builder.withSize(64.0f).makeProgressIndicator(
				row, Progress::Variant::CircularDeterminate, 0.7f));
			endRow(row, "withWidth, withSize", widgets);
		}

		// setIndicatorColor() recolors the fill; setVisible() fades the
		// indicator out and in over 200 ms.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			auto progress = builder.makeProgressIndicator(
				row, Progress::Variant::CircularDeterminate, 0.6f);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { progress };

			auto palettes =
				std::make_shared<std::vector<Palette>>(std::vector<Palette> {
					{ "Primary", SchemeColorRole::Primary },
					{ "Secondary", SchemeColorRole::Secondary },
					{ "Tertiary", SchemeColorRole::Tertiary },
					{ "Error", SchemeColorRole::Error },
				});
			auto paletteIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next color",
				[progress, palettes, paletteIndex]() {
					*paletteIndex = (*paletteIndex + 1) % palettes->size();
					const auto &palette = (*palettes)[*paletteIndex];
					progress->setIndicatorColor(gallery::color(palette.role));
					gallery::logger(std::string("Progress color: ")
									+ palette.name)();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle visible",
				[progress]() {
					const bool visible = !progress->isVisible();
					progress->setVisible(visible);
					gallery::logger(std::string("Progress visible: ")
									+ (visible ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setIndicatorColor, setVisible", widgets);
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}

}	 // namespace app::scenes::widgets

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
 * @brief The LoadingIndicator example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/loading_indicator.hpp>

#include <utility/graphic/pose.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::color;
	using gallery::Entities;
	using gallery::logger;
	using guillaume::SchemeColorRole;
	using utility::graphic::PoseF;

	namespace
	{
		/// Color role of one indicator palette.
		struct Palette {
			const char *name;		 ///< Name for a `[gallery]` line.
			SchemeColorRole role;	 ///< Color role of the indicator.
		};
	}	 // namespace

	void LoadingIndicatorExamplePage::onEnter(void)
	{
		using Loading  = entities::LoadingIndicator;
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("LoadingIndicator");

		// Both variants, as in the feedback page. They start animating as
		// soon as they are created.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(
				builder.makeLoadingIndicator(row, Loading::Variant::Circular));
			widgets.push_back(
				builder.makeLoadingIndicator(row, Loading::Variant::Linear));
			endRow(row, "Variant", widgets);
		}

		// withPose(), withVariant() and withSize() configure the next
		// indicator built with registerEntity(). Inside a row the layout
		// writes the position, so the pose is replaced.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.withVariant(Loading::Variant::Circular)
								  .withSize(64.0f)
								  .withPose(PoseF())
								  .registerEntity(row));
			widgets.push_back(builder.withVariant(Loading::Variant::Linear)
								  .withPose(PoseF())
								  .registerEntity(row));
			endRow(row, "withVariant, withSize, withPose", widgets);
		}

		// A new indicator is already running. stop() fades it out over
		// 200 ms and start() fades it back in; isRunning() reports which.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

			widgets.push_back(buttonBuilder.makeButton(
				row, "Start",
				[loading]() {
					loading->start();
					logger(std::string("Loading running: ")
						   + (loading->isRunning() ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Stop",
				[loading]() {
					loading->stop();
					logger(std::string("Loading running: ")
						   + (loading->isRunning() ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "start, stop", widgets);
		}

		// setSize() changes the diameter of a circular indicator (and its
		// stroke, one twelfth of the diameter). The linear variant ignores
		// it.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

			auto sizes = std::make_shared<std::vector<float>>(
				std::vector<float> { 24.0f, 32.0f, 48.0f, 64.0f });
			auto sizeIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next size",
				[loading, sizes, sizeIndex]() {
					const float size = (*sizes)[*sizeIndex];
					*sizeIndex		 = (*sizeIndex + 1) % sizes->size();
					loading->setSize(size);
					logger("Loading size: "
						   + std::to_string(static_cast<int>(size)))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setSize", widgets);
		}

		// setIndicatorColor() overrides the theme's Primary color of the
		// arc or the bar.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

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
				[loading, palettes, paletteIndex]() {
					*paletteIndex = (*paletteIndex + 1) % palettes->size();
					const auto &palette = (*palettes)[*paletteIndex];
					loading->setIndicatorColor(color(palette.role));
					logger(std::string("Loading color: ") + palette.name)();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setIndicatorColor", widgets);
		}

		// setHidesWhenStopped() decides what a stopped indicator does. This
		// one is stopped and does not hide, so it stays visible and still;
		// toggling hides when stopped fades it out and back in.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			loading->setHidesWhenStopped(false).stop();
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

			auto hides = std::make_shared<bool>(false);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle hides",
				[loading, hides]() {
					*hides = !*hides;
					loading->setHidesWhenStopped(*hides);
					logger(std::string("Loading hides when stopped: ")
						   + (*hides ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setHidesWhenStopped", widgets);
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}

}	 // namespace app::scenes::widgets

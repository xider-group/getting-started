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
 * @brief The Icon example page: one glyph of the Material Symbols font.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/icon.hpp>

namespace app::scenes::widgets
{
	namespace entities	 = guillaume::entities;
	namespace components = guillaume::components;

	using guillaume::SchemeColorRole;

	void IconExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		beginPage("Icon");

		// The glyphs the gallery uses. A name outside the font's code point
		// table is drawn as "?", so this set is the safe list.
		{
			auto row = beginRow();
			entities::Icon::Builder builder(registry, *row);
			gallery::Entities widgets;
			for (const std::string glyph:
				 { "home", "search", "settings", "favorite", "delete" }) {
				widgets.push_back(builder.makeIcon(
					row, glyph, 32.0f, gallery::color(SchemeColorRole::Primary),
					components::Glyph::Style::Outlined));
			}
			endRow(row, "Glyphs", widgets);
		}

		// An icon has no size of its own: the font size is what sizes it.
		{
			auto row = beginRow();
			entities::Icon::Builder builder(registry, *row);
			gallery::Entities widgets;
			for (const float size: { 16.0f, 24.0f, 32.0f, 48.0f }) {
				widgets.push_back(
					builder.makeIcon(row, "home", size,
									 gallery::color(SchemeColorRole::OnSurface),
									 components::Glyph::Style::Outlined));
			}
			endRow(row, "Sizes", widgets);
		}

		// The colour comes from a scheme role, like every other widget.
		{
			auto row = beginRow();
			entities::Icon::Builder builder(registry, *row);
			gallery::Entities widgets;
			for (const SchemeColorRole role:
				 { SchemeColorRole::Primary, SchemeColorRole::Secondary,
				   SchemeColorRole::Tertiary, SchemeColorRole::Error,
				   SchemeColorRole::OnSurface }) {
				widgets.push_back(builder.makeIcon(
					row, "favorite", 32.0f, gallery::color(role),
					components::Glyph::Style::Outlined));
			}
			endRow(row, "Colours", widgets);
		}

		// with...() configures the same fields as makeIcon() and builds the
		// widget with registerEntity().
		{
			auto row = beginRow();
			entities::Icon::Builder builder(registry, *row);
			auto settings =
				builder.withGlyphName("settings")
					.withFontSize(48.0f)
					.withColor(gallery::color(SchemeColorRole::Secondary))
					.withStyle(components::Glyph::Style::Rounded)
					.registerEntity(row);
			endRow(row, "Builder options", { settings });
		}

		// One icon, changed by the buttons. The style selects the Material
		// Symbols family the glyph is measured and drawn with.
		{
			auto row = beginRow();
			entities::Icon::Builder builder(registry, *row);
			auto icon =
				builder.makeIcon(row, "favorite", 48.0f,
								 gallery::color(SchemeColorRole::Primary),
								 components::Glyph::Style::Outlined);
			icon->setAccessibilityLabel("Icon changed by the buttons");

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { icon };

			auto glyphs = std::make_shared<std::vector<std::string>>(
				std::vector<std::string> { "favorite", "home", "search",
										   "settings", "delete" });
			auto index = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next glyph",
				[icon, glyphs, index]() {
					*index = (*index + 1) % glyphs->size();
					icon->setGlyphName((*glyphs)[*index]);
					gallery::logger("Glyph: " + (*glyphs)[*index])();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));

			auto fontSize = std::make_shared<float>(48.0f);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Smaller",
				[icon, fontSize]() {
					*fontSize = std::max(16.0f, *fontSize - 8.0f);
					icon->setFontSize(*fontSize);
					gallery::logger(
						"Font size: "
						+ std::to_string(static_cast<int>(*fontSize)))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Larger",
				[icon, fontSize]() {
					*fontSize = std::min(72.0f, *fontSize + 8.0f);
					icon->setFontSize(*fontSize);
					gallery::logger(
						"Font size: "
						+ std::to_string(static_cast<int>(*fontSize)))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));

			const std::vector<std::pair<std::string, components::Glyph::Style>>
				styles {
					{ "Outlined", components::Glyph::Style::Outlined },
					{ "Rounded", components::Glyph::Style::Rounded },
					{ "Sharp", components::Glyph::Style::Sharp },
				};
			for (const auto &[label, style]: styles) {
				widgets.push_back(buttonBuilder.makeButton(
					row, label,
					[icon, label, style]() {
						icon->setStyle(style);
						gallery::logger("Style: " + label)();
					},
					entities::Button::Color::Tonal,
					entities::Button::Shape::Round,
					entities::Button::Size::Small, false));
			}
			endRow(row, "Change", widgets);
		}

		endPageWithBack("Text page", [this]() {
			goToScene<gallery::TextPage>();
		});
	}

}	 // namespace app::scenes::widgets

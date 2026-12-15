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
 * @brief The Badge example page: variants, label rule, setters and the
 * SurfaceBase pitfalls.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include <guillaume/theme.hpp>

#include <guillaume/entities/badge.hpp>
#include <guillaume/entities/button.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using guillaume::SchemeColorRole;

	namespace
	{
		/**
		 * @brief Name of a badge variant, for a `[gallery]` line.
		 * @param variant The badge variant.
		 * @return The name used by the documentation page.
		 */
		const char *variantName(entities::Badge::Variant variant)
		{
			switch (variant) {
				case entities::Badge::Variant::Dot:
					return "Dot";
				case entities::Badge::Variant::Small:
					return "Small";
				case entities::Badge::Variant::Large:
					return "Large";
			}
			return "Unknown";
		}

		/// Container and content colors of one badge palette.
		struct Palette {
			const char *name;			  ///< Name for a `[gallery]` line.
			SchemeColorRole container;	  ///< Container color role.
			SchemeColorRole content;	  ///< Content color role.
		};
	}	 // namespace

	void BadgeExamplePage::onEnter(void)
	{
		using Badge	   = entities::Badge;
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("Badge");

		// Dot, Small and Large, as in the lists page. A Dot badge has no
		// label; the other two show theirs.
		{
			auto row = beginRow();
			Badge::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.makeBadge(row, "", Badge::Variant::Dot));
			widgets.push_back(
				builder.makeBadge(row, "3", Badge::Variant::Small));
			widgets.push_back(
				builder.makeBadge(row, "999+", Badge::Variant::Large));
			endRow(row, "Variant", widgets);
		}

		// A Dot ignores the label it is given: the component stores it, but
		// the system draws no text for a Dot.
		{
			auto row = beginRow();
			Badge::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.makeBadge(row, "9", Badge::Variant::Dot));
			widgets.push_back(
				builder.makeBadge(row, "12", Badge::Variant::Small));
			widgets.push_back(
				builder.makeBadge(row, "New", Badge::Variant::Large));
			endRow(row, "Label rule", widgets);
		}

		// One badge changed by the buttons: setLabel() and setVariant().
		{
			auto row = beginRow();
			Badge::Builder builder(registry, *row);
			auto badge = builder.makeBadge(row, "3", Badge::Variant::Large);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { badge };

			auto labels = std::make_shared<std::vector<std::string>>(
				std::vector<std::string> { "3", "12", "999+", "" });
			auto labelIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next label",
				[badge, labels, labelIndex]() {
					*labelIndex = (*labelIndex + 1) % labels->size();
					const std::string &label = (*labels)[*labelIndex];
					badge->setLabel(label);
					gallery::logger(
						"Badge label: "
						+ (label.empty() ? std::string("(empty)") : label))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			auto variants = std::make_shared<std::vector<Badge::Variant>>(
				std::vector<Badge::Variant> { Badge::Variant::Large,
											  Badge::Variant::Small,
											  Badge::Variant::Dot });
			auto variantIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next variant",
				[badge, variants, variantIndex]() {
					*variantIndex	   = (*variantIndex + 1) % variants->size();
					const auto variant = (*variants)[*variantIndex];
					badge->setVariant(variant);
					gallery::logger(std::string("Badge variant: ")
									+ variantName(variant))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setLabel, setVariant", widgets);
		}

		// setSize() overrides the height of the variant; the label font size
		// is half the height. clearSize() returns to the variant height.
		{
			auto row = beginRow();
			Badge::Builder builder(registry, *row);
			auto badge = builder.makeBadge(row, "42", Badge::Variant::Large);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { badge };

			widgets.push_back(buttonBuilder.makeButton(
				row, "Size 32",
				[badge]() {
					badge->setSize(32.0f);
					gallery::logger(
						"Badge size: "
						+ std::to_string(static_cast<int>(badge->getSize())))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Clear size",
				[badge]() {
					badge->clearSize();
					gallery::logger(
						"Badge size: "
						+ std::to_string(static_cast<int>(badge->getSize()))
						+ " (variant)")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setSize", widgets);
		}

		// setContainerColor() and setContentColor() override the Error and
		// OnError roles of the theme.
		{
			auto row = beginRow();
			Badge::Builder builder(registry, *row);
			auto badge = builder.makeBadge(row, "7", Badge::Variant::Large);
			badge->setContainerColor(gallery::color(SchemeColorRole::Primary));
			badge->setContentColor(gallery::color(SchemeColorRole::OnPrimary));
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { badge };

			auto palettes =
				std::make_shared<std::vector<Palette>>(std::vector<Palette> {
					{ "Primary", SchemeColorRole::Primary,
					  SchemeColorRole::OnPrimary },
					{ "Secondary", SchemeColorRole::Secondary,
					  SchemeColorRole::OnSecondary },
					{ "Tertiary", SchemeColorRole::Tertiary,
					  SchemeColorRole::OnTertiary },
					{ "Error", SchemeColorRole::Error,
					  SchemeColorRole::OnError },
				});
			auto paletteIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next colors",
				[badge, palettes, paletteIndex]() {
					*paletteIndex = (*paletteIndex + 1) % palettes->size();
					const auto &palette = (*palettes)[*paletteIndex];
					badge->setContainerColor(gallery::color(palette.container));
					badge->setContentColor(gallery::color(palette.content));
					gallery::logger(std::string("Badge colors: ")
									+ palette.name)();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "Color", widgets);
		}

		// setVisible() fades the badge out and in over 150 ms; a hidden
		// badge keeps its place in the row.
		{
			auto row = beginRow();
			Badge::Builder builder(registry, *row);
			auto badge = builder.makeBadge(row, "3", Badge::Variant::Large);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { badge };

			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle visible",
				[badge]() {
					const bool visible = !badge->isVisible();
					badge->setVisible(visible);
					gallery::logger(std::string("Badge visible: ")
									+ (visible ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setVisible", widgets);
		}

		// setColor() and setBorderRadius() come from SurfaceBase;
		// systems::Badge writes both on every Layout pass, so the next frame
		// replaces them. Use setContainerColor() and setSize() instead.
		{
			auto row = beginRow();
			Badge::Builder builder(registry, *row);
			auto badge = builder.makeBadge(row, "3", Badge::Variant::Large);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { badge };

			widgets.push_back(buttonBuilder.makeButton(
				row, "setColor",
				[badge]() {
					badge->setColor(gallery::color(SchemeColorRole::Primary));
					gallery::logger(
						"setColor: Primary (replaced by systems::Badge)")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "setBorderRadius",
				[badge]() {
					badge->setBorderRadius(8.0f);
					gallery::logger(
						"setBorderRadius: 8 (replaced by systems::Badge)")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setColor, setBorderRadius", widgets);
		}

		endPageWithBack("Lists page", [this]() {
			goToScene<gallery::ListsPage>();
		});
	}

}	 // namespace app::scenes::widgets

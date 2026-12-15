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
 * @brief The Divider example page: the three variants, the two thicknesses
 * and the builder options.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/divider.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::color;
	using gallery::Entities;
	using gallery::logger;
	using guillaume::SchemeColorRole;

	void DividerExamplePage::onEnter(void)
	{
		using Divider  = entities::Divider;
		auto &registry = getComponentRegistry();

		_variant	 = Divider::Variant::FullWidth;
		_isBold		 = false;
		_isWideInset = false;
		_isPrimary	 = false;

		beginPage("Divider");

		// The three variants, 200 dp long. The inset is 16 dp by default.
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto divider =
				builder.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "FullWidth", { divider });
		}
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto divider =
				builder.makeDivider(row, 200.0f, Divider::Variant::Inset);
			endRow(row, "Inset", { divider });
		}
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto divider =
				builder.makeDivider(row, 200.0f, Divider::Variant::Middle);
			endRow(row, "Middle", { divider });
		}

		// The two thicknesses: the hairline is the default, the bold stroke
		// is one dp.
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto hairline =
				builder.withThickness(Divider::HairlineThickness)
					.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "Hairline", { hairline });
		}
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			auto bold =
				builder.withThickness(Divider::BoldThickness)
					.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "Bold", { bold });
		}

		// A divider changed after creation. Each button calls one setter and
		// prints what changed.
		{
			auto row = beginRow();
			Divider::Builder builder(registry, *row);
			_sample =
				builder.withThickness(Divider::HairlineThickness)
					.makeDivider(row, 200.0f, Divider::Variant::FullWidth);
			endRow(row, "After creation", { _sample });
		}
		{
			auto row = beginRow();
			entities::Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeButton(
				row, "Variant",
				[this]() {
					switch (_variant) {
						case entities::Divider::Variant::FullWidth:
							_variant = entities::Divider::Variant::Inset;
							logger("divider variant: Inset")();
							break;
						case entities::Divider::Variant::Inset:
							_variant = entities::Divider::Variant::Middle;
							logger("divider variant: Middle")();
							break;
						case entities::Divider::Variant::Middle:
							_variant = entities::Divider::Variant::FullWidth;
							logger("divider variant: FullWidth")();
							break;
					}
					_sample->setVariant(_variant);
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Thickness",
				[this]() {
					_isBold = !_isBold;
					_sample->setBold(_isBold);
					logger(_isBold ? "divider thickness: bold"
								   : "divider thickness: hairline")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Inset",
				[this]() {
					_isWideInset = !_isWideInset;
					_sample->setInset(_isWideInset ? 32.0f : 16.0f);
					logger(_isWideInset ? "divider inset: 32"
										: "divider inset: 16")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Color",
				[this]() {
					_isPrimary = !_isPrimary;
					_sample->setColor(
						color(_isPrimary ? SchemeColorRole::Primary
										 : SchemeColorRole::OutlineVariant));
					logger(_isPrimary ? "divider color: primary"
									  : "divider color: outline")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "Controls", widgets);
		}

		endPageWithBack("Lists", [this]() {
			goToScene<gallery::ListsPage>();
		});
	}

	void DividerExamplePage::onExit(void)
	{
		gallery::Page::onExit();
		_sample.reset();
	}

}	 // namespace app::scenes::widgets

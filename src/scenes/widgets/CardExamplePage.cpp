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
 * @brief The Card example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/card.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

	void CardExamplePage::onEnter(void)
	{
		using Card	   = entities::Card;
		auto &registry = getComponentRegistry();

		beginPage("Card");

		// The three variants side by side. Only the Elevated card is
		// pressable, so a click on the other two does nothing.
		{
			auto row = beginRow();
			Card::Builder builder(registry, *row);
			Entities widgets;

			auto elevated = builder.makeCard(row, Card::Variant::Elevated);
			elevated->setTitle("Elevated", "Card");
			elevated->setOnPress(logger("Elevated card pressed"));
			widgets.push_back(elevated);

			auto filled = builder.makeCard(row, Card::Variant::Filled);
			filled->setTitle("Filled", "Card");
			widgets.push_back(filled);

			auto outlined = builder.makeCard(row, Card::Variant::Outlined);
			outlined->setTitle("Outlined", "Card");
			widgets.push_back(outlined);

			endRow(row, "Variant", widgets);
		}

		// Every section, in the order the card lays them out: a cover, a
		// title with a subtitle, a content text and a row of actions. The
		// card itself is pressable too.
		{
			auto row = beginRow();
			Card::Builder builder(registry, *row);
			auto card = builder.makeCard(row, Card::Variant::Elevated);
			card->setCover("textures/default_texture.png");
			card->setTitle("Mont Blanc", "4806 m");
			card->setContent("The highest summit of the Alps.");
			card->addAction("Share", logger("Card action: share"));
			card->addAction("Open", logger("Card action: open"));
			card->setOnPress(logger("Card pressed"));
			endRow(row, "Sections", { card });
		}

		// The with... options configure the card before registerEntity()
		// attaches it to the row. makeCard() sets the variant itself.
		{
			auto row = beginRow();
			Card::Builder builder(registry, *row);
			auto card = builder.withVariant(Card::Variant::Outlined)
							.withWidth(280.0f)
							.withHeight(160.0f)
							.withBorderRadius(28.0f)
							.withOnPress(logger("Options card pressed"))
							.withDisabled(false)
							.registerEntity(row);
			card->setTitle("Options", "withWidth, withHeight");
			card->setContent("A fixed size and a custom radius.");
			endRow(row, "Options", { card });
		}

		// A disabled card ignores presses. The Toggle button enables and
		// disables it at run time with setDisabled().
		{
			auto row = beginRow();
			Card::Builder builder(registry, *row);
			auto card = builder.makeCard(row, Card::Variant::Filled);
			card->setTitle("Disabled", "Press to check");
			card->setOnPress(logger("Disabled card pressed"));
			card->setDisabled(true);

			entities::Button::Builder buttonBuilder(registry, *row);
			auto toggle = buttonBuilder.makeButton(
				row, "Toggle",
				[target = card.get()]() {
					target->setDisabled(!target->isDisabled());
					logger(target->isDisabled() ? "Card disabled: on"
												: "Card disabled: off")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false);
			endRow(row, "Disabled", { card, toggle });
		}

		endPageWithBack("Containers", [this]() {
			goToScene<gallery::ContainersPage>();
		});
	}

}	 // namespace app::scenes::widgets

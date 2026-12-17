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
 * @brief The Dialog example page: the four variants, the builder options and
 * the actions.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/dialog.hpp>

#include <utility/graphic/pose.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::logger;

	void DialogExamplePage::onEnter(void)
	{
		using Button   = entities::Button;
		using Dialog   = entities::Dialog;
		auto &registry = getComponentRegistry();

		beginPage("Dialog");

		// Alert: makeDialog() takes the variant, title and message, and
		// addAction() appends a labelled button with a handler.
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Cancel", logger("Dialog action: Cancel"))
					.addAction("Discard", logger("Dialog action: Discard"))
					.makeDialog(row, Dialog::Variant::Alert, "Discard draft?",
								"This cannot be undone.");
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "Alert",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "Alert", { open });
		}

		// Simple: the with...() chain and addAction() with handlers, built
		// by registerEntity().
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withVariant(Dialog::Variant::Simple)
					.withTitle("Save changes?")
					.withMessage("Your draft is kept on this device.")
					.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Cancel", logger("Dialog action: Cancel"))
					.addAction("Save", logger("Dialog action: Save"))
					.registerEntity(row);
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "Simple",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "Simple", { open });
		}

		// Confirmation: shows the "info" icon unless withIcon() sets
		// another glyph.
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withVariant(Dialog::Variant::Confirmation)
					.withIcon("delete")
					.withTitle("Delete 3 items?")
					.withMessage("This cannot be undone.")
					.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Cancel", logger("Dialog action: Cancel"))
					.addAction("Delete", logger("Dialog action: Delete"))
					.registerEntity(row);
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "Confirmation",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "Confirmation", { open });
		}

		// FullScreen: the full-height panel without a backdrop. The pose is
		// kept because systems::Dialog never writes it.
		{
			auto row = beginRow();
			Dialog::Builder builder(registry, *row);
			auto dialog =
				builder.withVariant(Dialog::Variant::FullScreen)
					.withTitle("New message")
					.withMessage("A full screen dialog has no backdrop.")
					.withPose(utility::graphic::PoseF())
					.withOnDismiss(logger("Dialog dismissed"))
					.addAction("Close", logger("Dialog action: Close"))
					.registerEntity(row);
			auto *dialogPointer = dialog.get();

			Button::Builder buttonBuilder(registry, *row);
			auto open = buttonBuilder.makeButton(
				row, "FullScreen",
				[dialogPointer]() {
					dialogPointer->show();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			endRow(row, "FullScreen", { open });
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}

}	 // namespace app::scenes::widgets

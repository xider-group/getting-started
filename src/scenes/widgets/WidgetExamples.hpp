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

#pragma once

#include <cstddef>
#include <memory>
#include <string>

#include <guillaume/entities/divider.hpp>
#include <guillaume/entities/list.hpp>

#include "scenes/gallery/GalleryPages.hpp"

/**
 * @file
 * @brief One example page per guillaume widget.
 *
 * A page is a gallery::Page with a Back button to the family page the widget
 * belongs to. Its slug is both the name of its documentation page under
 * docs/getting-started/ and the value of GETTING_STARTED_WIDGET:
 *
 * app-bar, badge, button, card, checkbox, chip, dialog, divider,
 * extended-floating-action-button, floating-action-button,
 * floating-action-button-menu, icon, icon-button, image, list,
 * loading-indicator, menu, mesh, navigation-bar, navigation-drawer,
 * progress-indicator, radio-button, radio-group, search, segmented-button,
 * snackbar, surface, switch, text, text-field, tooltip, view.
 *
 * Each widget adds its *ExamplePage class here, its case in
 * WidgetExamples.cpp and its class to app::Application in
 * src/Application.hpp, in the order of docs/getting-started/README.md.
 */

namespace guillaume::entities
{
	class Surface;
}

namespace app::scenes::widgets
{
	/**
	 * @brief The Card example page: the three variants, a card with every
	 * section, the builder options and the disabled state.
	 *
	 * Opened by the Card page button of the Containers page, or at start-up
	 * with GETTING_STARTED_WIDGET=card. Its Back button returns to the
	 * Containers page.
	 */
	class CardExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the cards and the navigation row.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The View example page: a column, a row and their layout.
	 *
	 * A filled column and a transparent row, both with a fixed size, plus
	 * buttons that change the column's axis, spacing, padding, border radius
	 * and color. Each click prints a `[gallery]` line.
	 */
	class ViewExamplePage: public gallery::Page
	{
		public:
		using Page::Page;

		/**
		 * @brief Build the examples and their controls.
		 */
		void onEnter(void) override;

		/**
		 * @brief Remove the examples and their controls.
		 */
		void onExit(void) override;

		private:
		std::shared_ptr<guillaume::entities::View>
			_column;				  ///< Filled column example
		bool _isVertical  = true;	  ///< Axis of the column
		bool _isSpaced	  = false;	  ///< Whether the spacing is wide
		bool _isPadded	  = false;	  ///< Whether the padding is wide
		bool _isRounded	  = true;	  ///< Whether the corners are rounded
		bool _isSecondary = true;	  ///< Whether the fill is secondary
	};

	/**
	 * @brief The Button example page: one button per color style, a
	 * disabled button, an icon-and-label button and a toggle.
	 */
	class ButtonExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the buttons.
		 */
		void onEnter(void) override;

		/**
		 * @brief Remove the buttons and the reference to the toggle.
		 */
		void onExit(void) override;

		private:
		/// The toggle button, read by its own click handler.
		std::shared_ptr<guillaume::entities::Button> _toggle;
	};

	/// Example page for IconButton: variants, sizes and options.
	class IconButtonExamplePage: public gallery::Page
	{
		public:
		using Page::Page;
		void onEnter(void) override;
	};

	/// Example page for FloatingActionButton: variants, sizes and options.
	class FloatingActionButtonExamplePage: public gallery::Page
	{
		public:
		using Page::Page;
		void onEnter(void) override;
	};

	/// Example page for ExtendedFloatingActionButton: the collapsed and
	/// extended states, variants, sizes and options.
	class ExtendedFloatingActionButtonExamplePage: public gallery::Page
	{
		public:
		using Page::Page;
		void onEnter(void) override;
	};

	/**
	 * @brief Example page for FloatingActionButtonMenu: a speed dial with a
	 * trigger and three actions.
	 */
	class FloatingActionButtonMenuExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the menus.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The SegmentedButton example page: single and multiple
	 * selection, a disabled segment and the builder options.
	 */
	class SegmentedButtonExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the segmented buttons.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The Checkbox example page: the three states, the Error and
	 * Disabled variants, and the builder options.
	 */
	class CheckboxExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the checkboxes.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The RadioButton example page: the three variants, two radios
	 * that select independently, and the builder options.
	 */
	class RadioButtonExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the radio buttons.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The RadioGroup example page: one group with a value-change
	 * handler, a value set from code, and the builder options.
	 */
	class RadioGroupExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the radio groups.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The Switch example: the three variants and the disabled state.
	 *
	 * Opened by the Switch button of the Selection page, or at start-up with
	 * GETTING_STARTED_WIDGET=switch. Its Back button returns to the Selection
	 * page.
	 */
	class SwitchExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the switches and the navigation row.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The Chip example page: the four variants, selected and not, the
	 * two modes and the builder options.
	 *
	 * Opened by the Chip page button of the Selection page, or at start-up
	 * with GETTING_STARTED_WIDGET=chip. Its Back button returns to the
	 * Selection page.
	 */
	class ChipExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the chips and the navigation row.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The Text example page: the type roles, the colour roles, an
	 * explicit font size, the builder options and a text changed at run
	 * time.
	 */
	class TextExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the texts.
		 */
		void onEnter(void) override;

		/**
		 * @brief Release the text changed at run time.
		 */
		void onExit(void) override;

		private:
		/// The text the Update button rewrites.
		std::shared_ptr<guillaume::entities::Text> _runtime;
		/// Number of presses of the Update button.
		int _updates { 0 };
	};

	/// Icon: a glyph of the Material Symbols font, chosen by name.
	class IconExamplePage: public gallery::Page
	{
		public:
		using Page::Page;
		void onEnter(void) override;
	};

	/// Image: a texture drawn stretched over its bounds.
	class ImageExamplePage: public gallery::Page
	{
		public:
		using Page::Page;
		void onEnter(void) override;
	};

	/**
	 * @brief The Divider example page: the three variants, the hairline and
	 * bold thicknesses, and a divider changed after creation.
	 *
	 * Opened by the Divider page button of the Lists page, or at start-up
	 * with GETTING_STARTED_WIDGET=divider. Its Back button returns to the
	 * Lists page.
	 */
	class DividerExamplePage: public gallery::Page
	{
		public:
		using Page::Page;

		/**
		 * @brief Build the dividers and their controls.
		 */
		void onEnter(void) override;

		/**
		 * @brief Release the divider changed after creation.
		 */
		void onExit(void) override;

		private:
		/// The divider the controls change.
		std::shared_ptr<guillaume::entities::Divider> _sample;
		/// Variant of the divider.
		guillaume::entities::Divider::Variant _variant {
			guillaume::entities::Divider::Variant::FullWidth
		};	  ///< Current variant of the divider
		bool _isBold	  = false;	  ///< Whether the divider is bold
		bool _isWideInset = false;	  ///< Whether the inset is 32 dp
		bool _isPrimary	  = false;	  ///< Whether the color is Primary
	};

	/// Search: a search field with a leading icon, a clear button and the
	/// two Paper variants.
	class SearchExamplePage: public gallery::Page
	{
		public:
		using Page::Page;
		void onEnter(void) override;
	};

	/**
	 * @brief The Badge example page: the three variants, the label rule, the
	 * setters and the SurfaceBase pitfalls.
	 *
	 * Opened by the Badge page button of the Lists page, or at start-up with
	 * GETTING_STARTED_WIDGET=badge. Its Back button returns to the Lists
	 * page.
	 */
	class BadgeExamplePage: public gallery::Page
	{
		public:
		using Page::Page;

		/**
		 * @brief Build the badges, their buttons and the navigation row.
		 */
		void onEnter(void) override;
	};

	/**
	 * @brief The List example page: the three variants, a subheader, a
	 * divider, an accordion and the setters.
	 *
	 * Opened by the List page button of the Lists page, or at start-up with
	 * GETTING_STARTED_WIDGET=list. Its Back button returns to the Lists
	 * page.
	 */
	class ListExamplePage: public gallery::Page
	{
		public:
		using Page::Page;

		/**
		 * @brief Build the lists and their controls.
		 */
		void onEnter(void) override;

		/**
		 * @brief Release the list the controls change.
		 */
		void onExit(void) override;

		private:
		/// The TwoLine list the controls change.
		std::shared_ptr<guillaume::entities::List> _list;
		/// Whether the first row of that list is disabled.
		bool _disabled { false };
		/// Whether the replaced items are shown.
		bool _itemsReplaced { false };
	};

	/**
	 * @brief Open the example page for a widget slug.
	 *
	 * An unknown slug does nothing, so a page can be added without changing
	 * the callers.
	 * @param home The home scene, used for the scene transition.
	 * @param slug The widget slug, as in GETTING_STARTED_WIDGET.
	 */
	void openWidgetExample(HomeScene &home, const std::string &slug);

	/// TextField: an editable box with a label, icons and an error state.
	class TextFieldExamplePage: public gallery::Page
	{
		public:
		using Page::Page;
		void onEnter(void) override;
	};

	/**
	 * @brief The Surface example page: the elevation levels, the two modes
	 * and the setters that restyle a surface at run time.
	 *
	 * Opened by the Surface page button of the Containers page, or at
	 * start-up with GETTING_STARTED_WIDGET=surface. Its Back button returns
	 * to the Containers page. Each click prints a `[gallery]` line.
	 */
	class SurfaceExamplePage: public gallery::Page
	{
		public:
		using Page::Page;

		/**
		 * @brief Build the surfaces and their controls.
		 */
		void onEnter(void) override;

		/**
		 * @brief Release the surface the controls change.
		 */
		void onExit(void) override;

		private:
		/// The surface the Elevation and Mode buttons restyle.
		std::shared_ptr<guillaume::entities::Surface> _interactive;
		std::size_t _level { 3 };	  ///< Index of the elevation level
		bool _isElevated { true };	  ///< Whether it casts a shadow
	};

}	 // namespace app::scenes::widgets

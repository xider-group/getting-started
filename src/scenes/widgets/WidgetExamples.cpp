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
 * @brief The slug selector of the widget example pages.
 */

#include "scenes/widgets/WidgetExamples.hpp"

namespace app::scenes::widgets
{
	void openWidgetExample(HomeScene &home, const std::string &slug)
	{
		// One case per widget; a slug without a page yet does nothing.
		if (slug == "text-field") {
			home.goToScene<TextFieldExamplePage>();
		}
		if (slug == "view") {
			home.goToScene<ViewExamplePage>();
		}
		if (slug == "badge") {
			home.goToScene<BadgeExamplePage>();
		}
		if (slug == "button") {
			home.goToScene<ButtonExamplePage>();
		}
		if (slug == "icon-button") {
			home.goToScene<IconButtonExamplePage>();
		}
		if (slug == "floating-action-button") {
			home.goToScene<FloatingActionButtonExamplePage>();
		}
		if (slug == "extended-floating-action-button") {
			home.goToScene<ExtendedFloatingActionButtonExamplePage>();
		}
		if (slug == "floating-action-button-menu") {
			home.goToScene<FloatingActionButtonMenuExamplePage>();
		}
		if (slug == "segmented-button") {
			home.goToScene<SegmentedButtonExamplePage>();
		}
		if (slug == "checkbox") {
			home.goToScene<CheckboxExamplePage>();
		}
		if (slug == "radio-button") {
			home.goToScene<RadioButtonExamplePage>();
		}
		if (slug == "radio-group") {
			home.goToScene<RadioGroupExamplePage>();
		}
		if (slug == "switch") {
			home.goToScene<SwitchExamplePage>();
		}
		if (slug == "chip") {
			home.goToScene<ChipExamplePage>();
		}
		if (slug == "text") {
			home.goToScene<TextExamplePage>();
		}
		if (slug == "icon") {
			home.goToScene<IconExamplePage>();
		}
		if (slug == "image") {
			home.goToScene<ImageExamplePage>();
		}
		if (slug == "divider") {
			home.goToScene<DividerExamplePage>();
		}
		if (slug == "search") {
			home.goToScene<SearchExamplePage>();
		}
		if (slug == "surface") {
			home.goToScene<SurfaceExamplePage>();
		}
		if (slug == "card") {
			home.goToScene<CardExamplePage>();
		}
		if (slug == "progress-indicator") {
			home.goToScene<ProgressIndicatorExamplePage>();
		}
	}

}	 // namespace app::scenes::widgets

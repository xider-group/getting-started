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
 * @brief The AppBar example page: the five variants, each with a title, a
 * navigation icon and two actions.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <guillaume/entities/app_bar.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::logger;

	void AppBarExamplePage::onEnter(void)
	{
		using AppBar   = entities::AppBar;
		auto &registry = getComponentRegistry();

		beginPage("AppBar");

		// Small: 64 dp high, the default variant.
		{
			auto row = beginRow();
			AppBar::Builder builder(registry, *row);
			auto appBar =
				builder.withTitle("Gallery")
					.withNavigationIcon("menu")
					.withOnNavigation(logger("App bar navigation"), "Menu")
					.addAction("search", logger("App bar: search"), "Search")
					.addAction("more_vert", logger("App bar: more"), "More")
					.withFixedWidth(480.0f)
					.makeAppBar(row, AppBar::Variant::Small);
			endRow(row, "Small", { appBar });
		}

		// CenterAligned: 64 dp high; it centers a lone title and spreads the
		// children when there are icons.
		{
			auto row = beginRow();
			AppBar::Builder builder(registry, *row);
			auto appBar =
				builder.withTitle("Gallery")
					.withNavigationIcon("menu")
					.withOnNavigation(logger("App bar navigation"), "Menu")
					.addAction("search", logger("App bar: search"), "Search")
					.addAction("more_vert", logger("App bar: more"), "More")
					.withFixedWidth(480.0f)
					.makeAppBar(row, AppBar::Variant::CenterAligned);
			endRow(row, "CenterAligned", { appBar });
		}

		// Medium: 112 dp high. withElevated() adds the level-2 shadow and the
		// tinted surface color.
		{
			auto row = beginRow();
			AppBar::Builder builder(registry, *row);
			auto appBar =
				builder.withTitle("Gallery")
					.withNavigationIcon("menu")
					.withOnNavigation(logger("App bar navigation"), "Menu")
					.addAction("search", logger("App bar: search"), "Search")
					.addAction("more_vert", logger("App bar: more"), "More")
					.withElevated(true)
					.withFixedWidth(480.0f)
					.makeAppBar(row, AppBar::Variant::Medium);
			endRow(row, "Medium", { appBar });
		}

		// Large: 152 dp high.
		{
			auto row = beginRow();
			AppBar::Builder builder(registry, *row);
			auto appBar =
				builder.withTitle("Gallery")
					.withNavigationIcon("menu")
					.withOnNavigation(logger("App bar navigation"), "Menu")
					.addAction("search", logger("App bar: search"), "Search")
					.addAction("more_vert", logger("App bar: more"), "More")
					.withFixedWidth(480.0f)
					.makeAppBar(row, AppBar::Variant::Large);
			endRow(row, "Large", { appBar });
		}

		// Bottom: 80 dp high, always drawn with the elevated surface color.
		{
			auto row = beginRow();
			AppBar::Builder builder(registry, *row);
			auto appBar =
				builder.withTitle("Gallery")
					.withNavigationIcon("menu")
					.withOnNavigation(logger("App bar navigation"), "Menu")
					.addAction("search", logger("App bar: search"), "Search")
					.addAction("more_vert", logger("App bar: more"), "More")
					.withFixedWidth(480.0f)
					.makeAppBar(row, AppBar::Variant::Bottom);
			endRow(row, "Bottom", { appBar });
		}

		endPageWithBack("Navigation", [this]() {
			goToScene<gallery::NavigationPage>();
		});
	}

}	 // namespace app::scenes::widgets
